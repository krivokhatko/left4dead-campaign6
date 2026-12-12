#requires -Version 5.1
# Run via .\eng\Dedicated.ps1 -Action Smoke, with a real, separate Steam client.
param(
    [Parameter(Mandatory)][string]$ServerRoot,
    [Parameter(Mandatory)][string[]]$Flags,
    [Parameter(Mandatory)][int]$Port,
    [ValidateSet(5,6)][int]$Players = 6
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
. (Join-Path $PSScriptRoot '..\..\eng\Common.ps1')
. (Join-Path $PSScriptRoot 'host-profile.ps1')
if (!(Get-Process -Name steam -ErrorAction SilentlyContinue)) { throw 'Start Steam before testing.' }
if (Get-Process -Name left4dead -ErrorAction SilentlyContinue) { throw 'Close Left 4 Dead before testing.' }
$clientRoot = Find-Campaign6Game
Confirm-Campaign6Plugin -GameRoot $clientRoot -Action Check
$clientMod = Join-Path $clientRoot 'left4dead'
$serverLog = Join-Path $ServerRoot 'left4dead\console.log'
$clientLog = Join-Path $clientMod 'console.log'
$backup = Join-Path $PSScriptRoot ('..\..\build\dedicated-test-' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $backup | Out-Null
$settings = @('cfg\config.cfg','cfg\video.txt','cfg\videodefaults.txt','serverconfig.vdf')
foreach ($name in $settings) {
    $file = Join-Path $clientMod $name
    if (Test-Path -LiteralPath $file) { Copy-Item -LiteralPath $file -Destination $backup }
}

function Test-Campaign6Sequence([string]$Path, [string[]]$Expected) {
    $step = 0
    foreach ($line in Get-Content -LiteralPath $Path) {
        if ($line -match $Expected[$step]) { $step++ }
        if ($step -eq $Expected.Count) { return }
    }
    throw "Missing in $Path : $($Expected[$step])"
}

$server = $null
$client = $null
$oldClient = Join-Path $backup 'previous-client.log'
$oldServer = Join-Path $backup 'previous-server.log'
$probe = Join-Path $ServerRoot ('left4dead\cfg\c6check_' + [Guid]::NewGuid().ToString('N') + '.cfg')
try {
    New-Campaign6ProfileProbe $probe
    if (Test-Path -LiteralPath $serverLog) { Move-Item -LiteralPath $serverLog -Destination $oldServer }
    if (Test-Path -LiteralPath $clientLog) { Move-Item -LiteralPath $clientLog -Destination $oldClient }
    Write-Host "Starting loopback SRCDS and client ($Players players). The game may show its windows."
    # sv_shutdown waits for the last client to leave. The long final wait
    # is a fallback for a client that never connects.
    $query = @('+exec',(Split-Path -Leaf $probe))
    $serverFlags = @('-condebug') + $Flags + @('+wait','720','+status') + $query +
        @('+changelevel','l4d_hospital05_rooftop','+wait','480','+status') + $query + @(
        '+sv_shutdown','+wait','2700','+quit')
    $server = Start-Process -FilePath "$ServerRoot\srcds.exe" -WorkingDirectory $ServerRoot -WindowStyle Hidden -ArgumentList $serverFlags -PassThru
    $deadline = (Get-Date).AddSeconds(45)
    while (!(Test-Path -LiteralPath $serverLog) -or
           !(Select-String -LiteralPath $serverLog -Pattern '\[Campaign6\] coop:' -Quiet)) {
        if ($server.HasExited -or (Get-Date) -gt $deadline) { throw 'Dedicated server did not activate.' }
        Start-Sleep -Milliseconds 200
    }
    $clientFlags = @('-windowed','-w','800','-h','600','-nosound','-nojoy','-condebug') +
        (Get-Campaign6LocalClient -Port $Port) + @('+wait','5100','+status','+quit')
    $client = Start-Process -FilePath "$clientRoot\left4dead.exe" -WorkingDirectory $clientRoot -WindowStyle Hidden -ArgumentList $clientFlags -PassThru
    if (!$client.WaitForExit(150000)) { throw 'Client timed out. Close the test game.' }
    if ($client.ExitCode -ne 0) { throw "Client exit $($client.ExitCode)" }
    if (!$server.WaitForExit(160000)) { throw 'Server did not stop after disconnect.' }
    Assert-Campaign6HostProfile $serverLog

    $expected = "coop: humans=$Players gameSlots=$Players .*survivor_limit=$Players visible=$Players lobbyOnly=0"
    $filled = "1 humans, $Players survivors \($($Players-1) bots, $Players alive\)"
    Test-Campaign6Sequence $serverLog @('Loaded for SRCDS',"Network: IP 127\.0\.0\.2, .*dedicated Yes, ports $Port SV",
        'Level: l4d_hospital02_subway',$expected,$filled,'Stock settings restored',
        'Level: l4d_hospital05_rooftop',$expected,$filled,'Stock settings restored')
    if (!(Select-String -LiteralPath $serverLog -Pattern "Rescue positions: $Players" -Quiet)) {
        throw 'Wrong number of rescue positions.'
    }
    $hud = if ($Players -eq 5) { '4 teammates, 2 columns' } else { '5 teammates, 3 columns' }
    $last = if ($Players -eq 5) { '0' } else { '[1-9]\d*' }
    $binding = "HUD 800x600: $hud, stock=[1-9]\d*(,[1-9]\d*){3} extra=$last"
    Test-Campaign6Sequence $clientLog @('Guest HUD only', "127\.0\.0\.2:$Port", 'Map: l4d_hospital02_subway',
        $binding,'Map: l4d_hospital05_rooftop',$binding)
    Write-Host "SRCDS: $Players survivors, guest HUD, map change and rescue checks passed."
    if ($server.ExitCode -ne 0) { throw "SRCDS exited with $($server.ExitCode) after gameplay checks." }
    Write-Host 'Dedicated smoke test passed, both processes stopped cleanly.'
} finally {
    if (Test-Path -LiteralPath $probe) { Remove-Item -LiteralPath $probe }
    if (!$client -or $client.HasExited) {
        if ($client -and (Test-Path -LiteralPath $clientLog)) { Move-Item -LiteralPath $clientLog -Destination "$backup\client.log" }
        if (Test-Path -LiteralPath $oldClient) { Move-Item -LiteralPath $oldClient -Destination $clientLog }
        foreach ($name in $settings) {
            $original = Join-Path $backup (Split-Path -Leaf $name)
            if (Test-Path -LiteralPath $original) { Copy-Item -LiteralPath $original -Destination (Join-Path $clientMod $name) -Force }
        }
    }
    if (!$server -or $server.HasExited) {
        if ($server -and (Test-Path -LiteralPath $serverLog)) { Move-Item -LiteralPath $serverLog -Destination "$backup\server.log" }
        if (Test-Path -LiteralPath $oldServer) { Move-Item -LiteralPath $oldServer -Destination $serverLog }
    }
    Write-Host "Logs and settings backup: $backup"
}
