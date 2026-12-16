# Path tracing: removal. Lives in <game folder>\path-tracing.
# Removes the mod's program, logs and shortcuts. The mod's save is kept unless you say otherwise. The game, its
# own save and its settings are not touched.
#   uninstall-mod.ps1 [-RemoveSave | -KeepSave] [-Quiet]      (-Quiet alone keeps the save)
param([switch]$RemoveSave,[switch]$KeepSave,[switch]$Quiet)
$ErrorActionPreference='Stop'
$mod=$PSScriptRoot.TrimEnd('\')
$game=Split-Path $mod -Parent
if ((Split-Path $mod -Leaf) -ne 'path-tracing' -or !(Test-Path -LiteralPath (Join-Path $mod 'mod-install.json'))) { Write-Host "'$mod' is not an installed mod."; exit 1 }
if (@(Get-Process -Name xcx -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq (Join-Path $mod 'xcx.exe') }).Count) { Write-Host 'Close the game before removing the mod.'; exit 1 }
$save=Join-Path $mod 'profile'
if ((Test-Path -LiteralPath $save) -and !$RemoveSave -and !$KeepSave -and !$Quiet) {
    Add-Type -AssemblyName System.Windows.Forms
    $answer=[System.Windows.Forms.MessageBox]::Show("Also delete the mod's save?`n`nNo keeps it in $save.",'Remove the mod',
        [System.Windows.Forms.MessageBoxButtons]::YesNoCancel,[System.Windows.Forms.MessageBoxIcon]::Question,[System.Windows.Forms.MessageBoxDefaultButton]::Button2)
    if ($answer -eq [System.Windows.Forms.DialogResult]::Cancel) { Write-Host 'Nothing removed.'; exit 1 }
    if ($answer -eq [System.Windows.Forms.DialogResult]::Yes) { $RemoveSave=$true }
}
Set-Location -LiteralPath $game
Get-ChildItem -LiteralPath $mod -Force | Where-Object { $_.Name -ne 'profile' } | Remove-Item -Recurse -Force -Confirm:$false
if ($RemoveSave -and (Test-Path -LiteralPath $save)) { Remove-Item -LiteralPath $save -Recurse -Force -Confirm:$false }
foreach ($shortcut in 'Play Path Tracing Quality.cmd','Play Path Tracing Quality FG 2x.cmd','Play Path Tracing Performance.cmd','Play Path Tracing Performance FG 2x.cmd','Uninstall Path Tracing Mod.cmd') {
    $path=Join-Path $game $shortcut
    if (Test-Path -LiteralPath $path) { Remove-Item -LiteralPath $path -Force -Confirm:$false }
}
if (Test-Path -LiteralPath $save) { Write-Host "Removed. The mod's save is kept in $save" }
else { Remove-Item -LiteralPath $mod -Force -Confirm:$false; Write-Host 'Removed.' }
