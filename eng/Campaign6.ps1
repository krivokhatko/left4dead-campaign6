#requires -Version 5.1
[CmdletBinding()]
param(
    [ValidateSet('Play','Menu','Check','Install','Uninstall','Smoke','SplitScreen','Checkpoint')]
    [string]$Action = 'Play',
    [ValidatePattern('^l4d_[a-z]+0[1-5]_[a-z]+$')]
    [string]$Map = 'l4d_hospital01_apartment',
    [ValidateRange(1024,65535)]
    [int]$Port = 27015,
    [ValidateSet(5,6)]
    [int]$Players = 6,
    [switch]$Internet,
    [switch]$Preview,
    [string]$GameRoot
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

. (Join-Path $PSScriptRoot 'Common.ps1')

if (!$GameRoot) { $GameRoot = Find-Campaign6Game }
$GameRoot = (Resolve-Path -LiteralPath $GameRoot).Path
$game = Join-Path $GameRoot 'left4dead'
$exe = Join-Path $GameRoot 'left4dead.exe'
if (!(Test-Path -LiteralPath $exe -PathType Leaf) -or
    !((Get-Content -LiteralPath (Join-Path $game 'steam.inf')) -match '^appID=500\s*$')) {
    throw 'This is not a Steam Left 4 Dead 1 installation.'
}
if ($Action -ne 'Check' -and (Get-Process -Name left4dead -ErrorAction SilentlyContinue)) {
    throw 'Exit Left 4 Dead before installing, removing, or starting Campaign6.'
}
Confirm-Campaign6Plugin -GameRoot $GameRoot -Action $Action
if ($Action -in 'Check','Install','Uninstall') { return }

if (!(Get-Process -Name steam -ErrorAction SilentlyContinue)) { throw 'Start Steam and sign in before playing.' }
if ($Action -eq 'Menu') {
    Write-Host 'LEFT 4 DEAD    /    CAMPAIGN 6' -ForegroundColor Cyan
    Write-Host 'Five or six survivors including the host. Direct connect, not a Steam lobby.'
    Write-Host 'This launch uses -insecure for the server plugin. Play only with trusted friends.'
    Write-Host ''
    $selection = Read-Campaign6Menu
    $Map = $selection.Map
    $Players = $selection.Players
    do { $network = Read-Host '1 LAN  /  2 Internet (password) [1]' } until (!$network -or $network -in '1','2')
    $Internet = $network -eq '2'
}
$maps = @((Join-Path $game "maps\$Map.bsp"), (Join-Path $GameRoot "left4dead_dlc3\maps\$Map.bsp"))
if (!($maps | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf })) { throw "Map not found: $Map" }

$flags = @('-steam','-insecure','-campaign6','-c6players',"$Players",'-novid','-nomaster','-port',"$Port",
           '+plugin_load','left4dead/addons/campaign6','+mp_gamemode','coop')
$flags += @(Get-Campaign6HostFlags)
if ($Action -in 'Smoke','SplitScreen','Checkpoint') {
    if ($Preview -or $Internet) { throw 'Game tests are local loopback only.' }
    & (Join-Path $PSScriptRoot '..\tests\integration\smoke.ps1') -GameRoot $GameRoot -Flags $flags -Players $Players `
        -Checkpoint:($Action -eq 'Checkpoint') -SplitScreen:($Action -eq 'SplitScreen')
    return
}
Write-Host ''
Write-Host "Hosting $Map on UDP $Port. Wait for all $Players survivors to appear."
Write-Host 'Friends: paste the invite into Campaign6.exe for the expanded HUD, or into the regular L4D1 console.'
if ($Internet) {
    # Disposable game-only password. No personal passwords, persistent config or port changes.
    $bytes = New-Object byte[] 8
    $rng = [Security.Cryptography.RandomNumberGenerator]::Create()
    try { $rng.GetBytes($bytes) } finally { $rng.Dispose() }
    $pass = [BitConverter]::ToString($bytes).Replace('-','').ToLowerInvariant()
    $flags += @('+sv_lan','0','+sv_password',$pass)
    Write-Host "Invite: password $pass; connect <reachable-host-IP>:$Port" -ForegroundColor Yellow
    Write-Host 'Use an address that your friends can already reach. No firewall/router settings changed.'
    Write-Campaign6Addresses -Port $Port -Prefix "password $pass; "
} else {
    $flags += @('+sv_lan','1')
    Write-Host 'Use the line for your shared LAN (normally Ethernet or Wi-Fi):'
    Write-Campaign6Addresses -Port $Port
}
$flags += @('+map',$Map,'coop')
if ($Preview) {
    Write-Host "Preview only: left4dead.exe $($flags -join ' ')"
    return
}
$process = Start-Process -FilePath $exe -WorkingDirectory $GameRoot -ArgumentList $flags -PassThru
if ($Action -eq 'Menu') {
    Write-Host ''
    Write-Host 'Leave this window open for the join information. Use status in game to check the port.'
    $process.WaitForExit()
    if ($process.ExitCode -ne 0) { throw "Left 4 Dead exited with code $($process.ExitCode)." }
}
