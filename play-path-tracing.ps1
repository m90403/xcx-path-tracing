# Starts the path tracing mod (XCX Recomp 0.1.23). Lives in <game folder>\path-tracing\. The original game, its
# settings and its save are not touched: the mod has its own program, settings, caches and save.
#   play-path-tracing.ps1 -Preset quality|performance [-FrameGeneration]
#   Test only: -TestProfile <copied save folder> -InputScript <file> -Set key=value,... -Seconds N
param([ValidateSet('quality','performance')][string]$Preset='quality',[switch]$FrameGeneration,
      [string]$TestProfile='',[string]$InputScript='',[string[]]$Set=@(),[int]$Seconds=0)
$ErrorActionPreference='Stop'
$mod=$PSScriptRoot.TrimEnd('\'); $game=Split-Path $mod -Parent; $exe=Join-Path $mod 'xcx.exe'
$variant=$Preset+$(if ($FrameGeneration) {'-fg2x'} else {'-base'})
$hashes=(Get-Content -LiteralPath (Join-Path $mod 'mod-install.json') -Raw | ConvertFrom-Json).files
foreach ($file in $hashes.PSObject.Properties) {
    $path=Join-Path $mod $file.Name
    if (!(Test-Path -LiteralPath $path)) { throw "Missing file: $path" }
    if ((Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash -ne $file.Value) { throw "Changed file, not loaded: $path" }
}
if ($FrameGeneration -and !$hashes.'sl.interposer.dll') { throw 'Frame Generation is not installed. Run the installer again to add it.' }
if (@(Get-Process | Where-Object { $_.ProcessName -like 'xcx*' -and $_.ProcessName -ne 'xcx_xlate' }).Count) { throw 'Close the running game first.' }
Add-Type @'
using System; using System.Runtime.InteropServices;
public static class PtScreen {
    [StructLayout(LayoutKind.Sequential)] public struct P { public int x,y; }
    [StructLayout(LayoutKind.Sequential)] public struct R { public int l,t,r,b; }
    [StructLayout(LayoutKind.Sequential)] public struct M { public int size; public R screen,work; public int flags; }
    [DllImport("user32.dll")] static extern IntPtr SetThreadDpiAwarenessContext(IntPtr c);
    [DllImport("user32.dll")] static extern bool GetCursorPos(out P p);
    [DllImport("user32.dll")] static extern IntPtr MonitorFromPoint(P p,int f);
    [DllImport("user32.dll")] static extern bool GetMonitorInfoW(IntPtr m,ref M i);
    public static int[] Get() {
        IntPtr old=SetThreadDpiAwarenessContext(new IntPtr(-4));
        try { P p; if (!GetCursorPos(out p)) p=new P(); M i=new M(); i.size=Marshal.SizeOf(typeof(M));
              if (!GetMonitorInfoW(MonitorFromPoint(p,1),ref i)) throw new Exception("No monitor information.");
              return new[]{i.screen.l,i.screen.t,i.screen.r-i.screen.l,i.screen.b-i.screen.t}; }
        finally { SetThreadDpiAwarenessContext(old); }
    }
}
'@
$screen=[PtScreen]::Get()
$settings=Join-Path $mod "settings\$variant.ini"; $ini=Join-Path $mod 'xcx.ini'
$text=[IO.File]::ReadAllText($settings)
function Set-Key([string]$t,[string]$k,[string]$v) {
    $pattern="(?im)^[ \t]*$([regex]::Escape($k))[ \t]*=[^\r\n]*"
    if ([regex]::IsMatch($t,$pattern)) { return [regex]::Replace($t,$pattern,"$k = $v") }
    return $t.TrimEnd()+"`n$k = $v`n"
}
# Never below DLSS Performance.
$scale=[regex]::Match($text,'(?im)^[ \t]*render_scale[ \t]*=[ \t]*(\d+)'); $n=if ($scale.Success) {[int]$scale.Groups[1].Value} else {0}
if ($n -lt 50) { $text=Set-Key $text 'render_scale' $(if ($Preset -eq 'quality') {'67'} else {'50'}) }
$text=Set-Key $text 'upscaler' 'dlss'
# Absolute places, rewritten at every start so that the game folder can be moved.
$text=Set-Key $text 'shader_cache' ((Join-Path $mod 'caches\shader-cache') -replace '\\','/')
$text=Set-Key $text 'pipeline_cache' ((Join-Path $mod 'caches\pipeline-cache.bin') -replace '\\','/')
$text=Set-Key $text 'rt_prop_cache' ((Join-Path $mod 'assets\scenery.bin') -replace '\\','/')
foreach ($item in $Set) { $k,$v=$item -split '=',2; $text=Set-Key $text $k $v }
[IO.File]::WriteAllText($ini,$text)
$logs=Join-Path $mod 'logs'; $tmp=Join-Path $mod 'tmp'
New-Item -ItemType Directory -Force -Path $logs,$tmp | Out-Null
$tag=(Get-Date -Format 'yyyyMMdd-HHmmss')+"-$variant"
Get-ChildItem -LiteralPath $logs -Filter '*.log' | Sort-Object LastWriteTime -Descending | Select-Object -Skip 20 | Remove-Item -Confirm:$false
Get-ChildItem Env: | Where-Object { $_.Name -like 'XCX_*' } | ForEach-Object { Remove-Item "Env:$($_.Name)" }
$environment=[ordered]@{
    XCX_RT_SHADER_COPIES='1'; XCX_RT_FUSE_COMPACT='1'; XCX_RT_BATCH_BLAS='1'; XCX_RT_AS_FAST_TRACE='0'
    XCX_RT_FRAME_GENERATION='0'; XCX_PT_UI='1'; XCX_DESC_TEMPLATE='0'; XCX_RT_TILE_BUDGET_MIB='1536'
    XCX_RT_RELEASED_TEXTURES='768'; XCX_RT_SHARED_SCRATCH='1'; XCX_RT_CAPTURE_USED_BINDINGS='2'
    XCX_RT_FUSED_NATIVE_COLOUR='1'; XCX_RT_RETAIN_CAPTURE_INPUTS='0'; XCX_RT_NATIVE_VERTEX_CACHE_SLOTS='65536'
    XCX_RT_ASYNC_TILE_BOUNDS='1'; XCX_RT_OMM='1'; XCX_STEP_MIN_FPS='30'; XCX_RT_REUSE_TILE_COMMANDS='1'
    XCX_RT_UNIFIED_COLOUR_BANK='1'; XCX_RT_UNIFIED_TRAVERSAL_BANK='1'; XCX_RT_GPU_CHAIN='1'
    XCX_RT_MAX_PENDING_PARTS='64'; XCX_RT_MARKERS='0'; XCX_RT_GPU_TIMINGS='0'; XCX_RT_STAGE_TIMINGS='0'
    XCX_RT_GPU_PROGRESS='0'; XCX_TRACE='present,perf'; XCX_RT_COHERENT_COLOUR_QUEUE='1'
    XCX_DLSS_PRESET='K'; XCX_DLSS_MASK='0'
    XCX_PT_DESKTOP="$($screen[2])x$($screen[3])"; XCX_PT_SCREEN_ORIGIN="$($screen[0]),$($screen[1])"
    XCX_RT_FAULT_DUMP=(Join-Path $logs "$tag-gpu-fault.bin")
    VK_LOADER_LAYERS_DISABLE='~implicit~'; TEMP=$tmp; TMP=$tmp; TMPDIR=$tmp
}
if ($hashes.'sl.interposer.dll') { $environment.XCX_SL_DIR=$mod }
if ($InputScript) { $environment.XCX_INPUT_SCRIPT=$InputScript }
foreach ($entry in $environment.GetEnumerator()) { Set-Item "Env:$($entry.Key)" $entry.Value }
$profile_=if ($TestProfile) { $TestProfile } else { Join-Path $mod 'profile' }
$log=Join-Path $logs "$tag.log"
Write-Host "Path tracing | DLSS $Preset | $(if ($FrameGeneration) {'Frame Generation 2x'} else {'no Frame Generation'}) | F1: settings"
Write-Host "Log $log"
$start=New-Object Diagnostics.ProcessStartInfo
$start.FileName="$env:SystemRoot\System32\cmd.exe"; $start.UseShellExecute=$false; $start.WorkingDirectory=$mod
$start.Arguments="/d /s /c `"`"$exe`" --profile `"$profile_`" --exefs `"$game\exefs`" --romfs `"$game\romfs`" $(if ($Seconds) {"--seconds $Seconds"}) > `"$log`" 2>&1`""
$process=[Diagnostics.Process]::Start($start); $process.WaitForExit()
# Settings changed in the game stay with this launcher's preset.
$after=[IO.File]::ReadAllText($ini)
if (!$TestProfile -and $after.Contains('=')) { [IO.File]::WriteAllText("$settings.new",$after); Move-Item -LiteralPath "$settings.new" -Destination $settings -Force }
if ($process.ExitCode) { Write-Host "The game closed with an error ($($process.ExitCode)). See $log" }
exit $process.ExitCode
