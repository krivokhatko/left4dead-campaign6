# Run via .\eng\Campaign6.ps1. Only the SplitScreen test adds a second local player.
param(
    [Parameter(Mandatory)][string]$GameRoot,
    [Parameter(Mandatory)][string[]]$Flags,
    [ValidateSet(5,6)][int]$Players = 6,
    [switch]$Checkpoint,
    [switch]$SplitScreen
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'host-profile.ps1')
$game = Join-Path $GameRoot 'left4dead'
$console = Join-Path $game 'console.log'
$backup = Join-Path $PSScriptRoot ('..\..\build\smoke-' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $backup | Out-Null
$settings = @('cfg\config.cfg','cfg\video.txt','cfg\videodefaults.txt','serverconfig.vdf')
foreach ($name in $settings) {
    $item = Join-Path $game $name
    if (Test-Path -LiteralPath $item) { Copy-Item -LiteralPath $item -Destination $backup }
}
if (Test-Path -LiteralPath $console) {
    Move-Item -LiteralPath $console -Destination (Join-Path $backup 'console.log')
}
$scoreName = 'c6score_' + [Guid]::NewGuid().ToString('N')
$scoreFile = Join-Path $game "cfg\$scoreName.cfg"
try {
    $Flags += @('-ip','127.0.0.1','-windowed','-w','800','-h','600','-nosound','-nojoy','-condebug',
                '+sv_lan','1')
    if ($Checkpoint) {
        Write-Host 'Testing the Subway safe room on loopback with local test commands ...'
        # Cross the starting boundary first. Warping straight from one
        # checkpoint to the other skips the Director's start-area event.
        @'
sv_cheats 1
sv_logfile 0
sv_logecho 1
log on
director_no_mobs 1
director_no_specials 1
director_no_bosses 1
nb_delete_all infected
sb_stop 1
ent_fire player sethealth 77
give pain_pills
ent_fire checkpoint_exit unlock
ent_fire checkpoint_exit open
setpos 3190 2930 40
alias c6close "ent_fire checkpoint_entrance unlock; ent_fire checkpoint_entrance close; ent_fire prop_door_rotating_checkpoint close"
'@ | Set-Content -LiteralPath $scoreFile -Encoding Ascii
        $Flags += @('+map','l4d_hospital02_subway','coop','+wait','1500','+exec',$scoreName,
                    '+wait','55','+warp_all_survivors_here','+wait','130','+warp_all_survivors_to_checkpoint',
                    '+wait','130','+c6close','+wait','200','+status',
                    '+wait','2500','+status','+wait','2400','+quit')
    } else {
        # Execute the real Tab binding through a uniquely named config.
        New-Campaign6ProfileProbe $scoreFile
        Add-Content -LiteralPath $scoreFile -Value '+showscores' -Encoding Ascii
        Write-Host 'Testing the listen server, HUD and chapter change on 127.0.0.1 ...'
        $Flags += @('+map','l4d_hospital01_apartment','coop','+wait','1800')
        if ($SplitScreen) {
            Write-Host 'SplitScreen test: a second local player will join, take over a bot and leave.'
            $Flags += @('+ss_connect','+wait','1800','+status','+ss_disconnect','1','+wait','1800')
        }
        $Flags += @('+changelevel','l4d_hospital02_subway','+wait','1800',
                '+exec',$scoreName,'+wait','175','+status','+quit')
    }
    $p = Start-Process -FilePath (Join-Path $GameRoot 'left4dead.exe') -ArgumentList $Flags -WorkingDirectory $GameRoot -WindowStyle Hidden -PassThru
    $timeout = if ($Checkpoint) { 480000 } else { 180000 }
    if (!$p.WaitForExit($timeout)) {
        throw "Game still running. Close the test game before restoring the files in $backup."
    }
    if ($p.ExitCode -ne 0) { throw "Test exited with code $($p.ExitCode)." }
    $log = Get-Content -LiteralPath $console
    if (!$Checkpoint) { Assert-Campaign6HostProfile $console -Samples 1 }
    $log | Select-String '\[Campaign6\]|MaxPlayers\s+:|players : ' | ForEach-Object { Write-Host $_.Line }
    $limits = "coop: humans=$Players gameSlots=$Players .*survivor_limit=$Players visible=$Players lobbyOnly=0"
    $alone = "1 humans, $Players survivors \($($Players-1) bots, $Players alive\)"
    $guest = "2 humans, $Players survivors \($($Players-2) bots, $Players alive\)"
    if ($log -match "(?:^|\s)$($Players+1) survivors \(") { throw 'Unexpected extra survivor' }
    if ($Checkpoint) {
        $next = Select-String -LiteralPath $console -Pattern 'Level: l4d_hospital03_sewers' | Select-Object -First 1
        if (!$next) { throw 'The safe room did not advance to Sewer.' }
        $chapterLog = $log[$next.LineNumber..($log.Count-1)]
        if ($chapterLog -match '\[Campaign6\] sb_add' -or
            @($chapterLog -match 'Survivor bot restored after map transition').Count -ne ($Players-1)) {
            throw 'Expected every bot to be restored, not a fresh replacement.'
        }
        # The one human is restored before the bots. Require the test item
        # in that window, not a later pickup from the new chapter.
        $checks = @('Network: IP 127\.0\.0\.1', $limits, $alone, 'Preparing player entities for changelevel',
                    "Transition: $Players ranks and survivor panels",
                    'Level: l4d_hospital03_sewers', $limits, 'Restoring player .+ after changelevel',
                    'picked up item weapon_pain_pills at', "Preparing to restore $($Players-1) survivor bots",
                    $alone, 'Stock settings restored')
    } else {
        $checks = @('Network: IP 127\.0\.0\.1', $limits, $alone)
        if ($SplitScreen) {
            $checks += @('Split HUD 800x600:', $guest, $alone)
        } elseif ($log -match '\[Campaign6\] (Split HUD|2 humans,)') {
            throw 'Unexpected local guest in a single-screen smoke test.'
        }
        $checks += @('Stock settings restored', 'Level: l4d_hospital02_subway',
                    $limits, $alone, "Scoreboard: $Players survivors", 'Stock settings restored')
    }
    $step = 0
    foreach ($line in $log) {
        if ($line -match $checks[$step]) { $step++ }
        if ($step -eq $checks.Count) { break }
    }
    if ($step -ne $checks.Count) { throw "Missing test step: $($checks[$step])" }
    # Check both chapters. The sixth survivor needs a distinct fifth HUD
    # binding, including after the local guest hands their bot back.
    $hud = if ($Players -eq 6) { '5 teammates, 3 columns' } else { '4 teammates, 2 columns' }
    $verified = 0
    $chapter = 0
    foreach ($line in $log) {
        if ($line -match '\[Campaign6\] Level: ') { $chapter++; continue }
        if ($line -notmatch "HUD 800x600: $hud, stock=(\d+,\d+,\d+,\d+) extra=(\d+)") { continue }
        $ids = @($Matches[1].Split(',') | Where-Object { $_ -ne '0' })
        if ($Matches[2] -ne '0') { $ids += $Matches[2] }
        if (@($ids | Sort-Object -Unique).Count -eq ($Players-1) -and $verified -eq ($chapter-1)) {
            $verified++
        }
    }
    if ($verified -lt 2) { throw "Incomplete teammate HUD in chapter $($verified+1)" }
    Write-Host 'Campaign6 in-game smoke test passed.'
} finally {
    if (Test-Path -LiteralPath $scoreFile) { Remove-Item -LiteralPath $scoreFile }
    if (!(Get-Process -Name left4dead -ErrorAction SilentlyContinue)) {
        if (Test-Path -LiteralPath $console) {
            Move-Item -LiteralPath $console -Destination (Join-Path $backup 'test.log')
        }
        foreach ($name in ($settings + 'console.log')) {
            $original = Join-Path $backup (Split-Path -Leaf $name)
            if (Test-Path -LiteralPath $original) {
                Copy-Item -LiteralPath $original -Destination (Join-Path $game $name) -Force
            }
        }
    }
    Write-Host "Local backup and test log: $backup"
}
