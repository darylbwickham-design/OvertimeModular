[CmdletBinding()]
param([switch]$Full, [switch]$CheckOnly, [switch]$LoadStart)
$ErrorActionPreference = 'Stop'
$phase = if ($Full) { 'full' } else { 'tiers' }
$version = if ($Full) { '0.4.5' } else { '0.4.4' }
$root = Join-Path $PSScriptRoot $phase
$game = Join-Path $root 'game'
$user = Join-Path $root 'play'
$mods = Join-Path $game 'FactoryGame\Mods'
$exe = Join-Path $game 'Engine\Binaries\Win64\FactoryGameSteam-Win64-Shipping.exe'
$receipt = Join-Path $root 'installed.json'
$expected = [ordered]@{
    Highwater = '8.7.13'
    FactoryParts = '0.4.1'
    FactoryOutpost = '0.11.4'
    FactoryIndustry = $version
    FactorySounds = '0.4.1'
    FactoryAnomalies = '0.4.1'
    SML = '3.12.1'
    LivestreamIntegration = '2.0.4'
}
if (!(Test-Path -LiteralPath $receipt -PathType Leaf)) { throw "Industry $version is not installed yet." }
if (!(Test-Path -LiteralPath $exe -PathType Leaf)) { throw 'Isolated game executable missing.' }
if (!(Test-Path -LiteralPath $user -PathType Container)) { throw 'Isolated player folder missing.' }
foreach ($dir in Get-ChildItem -LiteralPath $mods -Directory) {
    if (!$expected.Contains($dir.Name)) { throw "Unexpected mod $($dir.Name)" }
}
foreach ($id in $expected.Keys) {
    $manifest = Get-Content -Raw -LiteralPath (Join-Path $mods "$id\$id.uplugin") | ConvertFrom-Json
    if ($manifest.SemVersion -ne $expected[$id]) { throw "Expected $id $($expected[$id]), found $($manifest.SemVersion)" }
}
$installed = Get-Content -Raw -LiteralPath $receipt | ConvertFrom-Json
if ($installed.campaign -ne 'Highwater-8.7.13-dev-Steam.zip') { throw 'Unexpected campaign receipt.' }
if ($installed.industry -ne "FactoryIndustry-$version-dev-Steam.zip") { throw 'Unexpected Industry receipt.' }
$sha = [System.Security.Cryptography.SHA256]::Create()
try {
    foreach ($file in $installed.payload.PSObject.Properties) {
        $stream = [System.IO.File]::OpenRead((Join-Path $mods $file.Name))
        try { $hash = [System.BitConverter]::ToString($sha.ComputeHash($stream)).Replace('-', '') }
        finally { $stream.Dispose() }
        if ($hash -ne $file.Value) { throw "Unexpected file version for $($file.Name)" }
    }
}
finally { $sha.Dispose() }
Write-Output "Verified Overtime 8.7.13 with Factory Industry $version and Livestream Integration."
if ($CheckOnly) { return }
if (Get-Process -Name 'FactoryGameSteam-Win64-Shipping' -ErrorAction SilentlyContinue) {
    throw 'Close Satisfactory before starting this playtest.'
}
# Only on first launch. Copy a recent save under a new name so autosave
# slots remain independent even if the player returns to an older build.
if (!(Test-Path -LiteralPath (Join-Path $root 'play.log'))) {
    $sources = @(Join-Path $PSScriptRoot '..\HWPlayQA\Extended\SwapQA\play\Saved\SaveGames')
    if ($Full) { $sources += Join-Path $PSScriptRoot 'tiers\play\Saved\SaveGames' }
    $latest = $sources | ForEach-Object {
        if (Test-Path -LiteralPath $_) {
            Get-ChildItem -LiteralPath $_ -Recurse -File -Filter '*.sav' |
                Where-Object { $_.Directory.Parent.Name -eq 'SaveGames' -and $_.Directory.Name -ne 'blueprints' }
        }
    } | Sort-Object LastWriteTimeUtc -Descending | Select-Object -First 1
    if ($latest) {
        $dest = Join-Path (Join-Path $user 'Saved\SaveGames') $latest.Directory.Name
        $copy = Join-Path $dest ("Industry-{0}-start.sav" -f $version)
        if ((Test-Path -LiteralPath $dest) -and !(Test-Path -LiteralPath $copy)) {
            [System.IO.File]::Copy($latest.FullName, $copy, $false)
            Write-Output "Copied $($latest.Name) to Industry-$version-start.sav"
        }
    }
}
$launchArguments = @(
    'FactoryGame'
    '-FactoryCampaign=Highwater'
    '-SavesUseProjectSavedDir'
    ('-userdir="{0}"' -f $user)
    ('-abslog="{0}"' -f (Join-Path $root 'play.log'))
)
if ($LoadStart) {
    $start = "Industry-$version-start"
    $match = @(Get-ChildItem -LiteralPath (Join-Path $user 'Saved\SaveGames') -File -Recurse -Filter "$start.sav")
    if ($match.Count -ne 1) { throw "Missing or ambiguous starting save $start." }
    $launchArguments += ('-ExecCmds="open /Game/FactoryGame/Map/GameLevel01/Persistent_Level?loadgame={0}"' -f $start)
}
Start-Process -FilePath $exe -WorkingDirectory $game -ArgumentList $launchArguments
