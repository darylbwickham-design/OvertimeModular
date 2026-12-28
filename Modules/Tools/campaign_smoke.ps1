param([ValidateSet('Landing','Skip','Reload','Vanilla','Desk')][string]$Scenario='Landing')
$ErrorActionPreference='Stop'
$root=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
$stage=Join-Path $root '.stage'
$game=Join-Path $stage 'game'
if($Scenario -eq 'Desk'){$game=Join-Path $stage 'HWPlay'}
$exe=Join-Path $game 'Engine/Binaries/Win64/FactoryGameSteam-Win64-Shipping.exe'
if(Get-Process -Name 'FactoryGame*' -ErrorAction SilentlyContinue){throw 'A game is running. Smoke test cancelled.'}
foreach($path in @($stage,$game,(Join-Path $game 'FactoryGame'),(Join-Path $game 'FactoryGame/Mods'))){
 if((Get-Item -LiteralPath $path).Attributes -band [IO.FileAttributes]::ReparsePoint){throw "Unexpected link at $path"}
}
$build=Get-Content -Raw -LiteralPath (Join-Path $game 'FactoryGame/Binaries/Win64/FactoryGameSteam-Win64-Shipping.modules') | ConvertFrom-Json
if($build.BuildId -ne '588266'){throw 'Wrong runtime'}
$run=New-Item -ItemType Directory -Path (Join-Path $stage ('smoke-'+$Scenario+'-'+[guid]::NewGuid().ToString('N')))
$profile=Join-Path $run.FullName 'Profile'
$config=New-Item -ItemType Directory -Path (Join-Path $profile 'Saved/Config/Windows') -Force
$log=Join-Path $run.FullName 'game.log'
'[SystemSettings]','t.MaxFPS=30','r.VSync=0','r.ScreenPercentage=50' | Set-Content -LiteralPath (Join-Path $config.FullName 'Engine.ini')
$map='/Game/FactoryGame/Map/GameLevel01/Persistent_Level'
$flags=@('FactoryGame','-SavesUseProjectSavedDir',"-userdir=`"$profile`"","-abslog=`"$log`"",
 '-NoSteam','-Offline','-NoSteamNetworking','-NoEOS','-NoMCP','-RenderOffscreen','-windowed','-ResX=640','-ResY=360',
 '-NoSound','-NoSplash','-NoStartupMovies','-unattended','-NoCrashDialog','-NoAnalytics','-NoP4','-HighwaterSmoke','-HighwaterCheck')
if($Scenario -eq 'Vanilla'){$flags+='-FactoryOutpostVanilla'}else{$flags+='-FactoryCampaign=Highwater'}
if($Scenario -eq 'Skip'){$map+='?skipOnboarding=1'; $flags+='-HighwaterSmokeSave'}
if($Scenario -eq 'Desk'){
 $map+='?skipOnboarding=1'
 $flags+=@('-RiftWalk','-RiftDeskCheck','-RiftGuidedCheck')
}
if($Scenario -eq 'Reload'){
 $prior=Get-ChildItem -LiteralPath $stage -Filter 'smoke-Skip-*' -Directory | Sort-Object CreationTime -Descending | Select-Object -First 1
 $save=@(Get-ChildItem -LiteralPath $prior.FullName -Filter 'OvertimeSmoke.sav' -Recurse -File)
 if($save.Count -ne 1){throw 'Expected exactly one disposable test save'}
 $copies=New-Item -ItemType Directory -Path (Join-Path $profile ('Saved/SaveGames/'+$save[0].Directory.Name)) -Force
 Copy-Item -LiteralPath $save[0].FullName -Destination $copies.FullName
 $map+='?loadgame=OvertimeSmoke'
}
$flags+="-ExecCmds=`"open $map`""
$env:SteamAppId='526870'
$env:SteamGameId='526870'
Write-Output $log
$qa=Start-Process -FilePath $exe -WorkingDirectory $game -ArgumentList $flags -WindowStyle Hidden -PassThru
if(!$qa.WaitForExit(180000)){
 # Only the child process started by this test is eligible for timeout cleanup.
 if(!$qa.HasExited -and $qa.Path -eq $exe){$qa.Kill()}
 throw 'Unattended smoke test timed out'
}
if($qa.ExitCode -ne 0){throw "Test process exited $($qa.ExitCode)"}
$journal=Get-Content -LiteralPath $log -Raw
if($Scenario -eq 'Desk'){
 Select-String -LiteralPath $log -Pattern 'LogHighwater: .*RiftDeskCheck|LogHighwater: Error' | ForEach-Object Line
 if($journal -notmatch 'RiftDeskCheck sphere units=\d+ wild=\d+ faults=0' -or $journal -match 'RiftDeskCheck sight mismatch|LogHighwater: Error'){throw 'Inspect terminal and sphere checks'}
 return
}
$expected=if($Scenario -eq 'Vanilla'){'HW smoke applied=1 ready=0 vanilla=1 outpostVanilla=1 discovery=0'}else{'HW smoke applied=1 ready=1 vanilla=0'}
if(!$journal.Contains($expected)){throw 'Missing expected campaign state'}
if($Scenario -ne 'Vanilla' -and $journal -notmatch 'books=1 discoveries=1 sites=1 kit=\d guide=\d+ bound=1'){throw 'Missing or duplicated world state'}
if($Scenario -eq 'Skip' -and $journal -notmatch 'HW smoke saved=1'){throw 'No save confirmation'}
if($Scenario -eq 'Skip' -and $journal -notmatch 'skip=1 books=1 discoveries=1 sites=1 kit=1'){throw 'No kit after skip'}
if($Scenario -eq 'Landing' -and $journal -notmatch 'skip=0 books=1'){throw 'Skipped landing'}
if($Scenario -eq 'Reload' -and $journal -notmatch 'sites=1 kit=1 guide=0 bound=1'){throw 'Kit or bound guide missing after reload'}
if($Scenario -ne 'Vanilla' -and ($journal -notmatch 'HighwaterCheck orders=5 errors=0' -or $journal -notmatch 'HighwaterCheck records=\d+ stale=0')){throw 'Order or recipe self-check failed'}
Select-String -LiteralPath $log -Pattern 'LogHighwater: .*HW smoke|LogHighwater: .*HighwaterCheck|LogHighwater: Error' | ForEach-Object Line
