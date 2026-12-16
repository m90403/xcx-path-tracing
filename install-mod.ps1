# Path Tracing for Xenoblade Chronicles X: Definitive Edition (XCX Recomp): installation.
#
# This package holds no game code, no game data, no built program and no NVIDIA library. The program is built here,
# from YOUR game files, with the tools of the XCX Recomp setup. Files that are missing are downloaded from their
# makers' own pages, only after you said yes, and only used when their checksum is the expected one:
#   XCX Recomp 0.1.23 setup      github.com/jmars125/xcx-recomp
#   NVIDIA DLSS                  github.com/NVIDIA/DLSS
#   NVIDIA Frame Generation      github.com/NVIDIA-RTX/Streamline
#
# Supported: XCX Recomp 0.1.23 with game update 2.0.0, Windows, an NVIDIA RTX graphics card.
#
# The game, its save and its settings are only read. Added to the game folder:
#   path-tracing\                    the program, its save (profile\), settings, caches, logs
#   Play Path Tracing ... .cmd, Uninstall Path Tracing Mod.cmd
#
#   install-mod.ps1 [-GameFolder <folder with xcx.exe, exefs, romfs>] [-SetupFolder <XCX Recomp setup folder>]
#                   [-FrameGeneration ask|yes|no] [-Save <profile folder> | -NewGame] [-Quiet] [-AcceptDownloads]
#
# Installing again rebuilds the program and keeps the mod's save and settings. -Quiet asks nothing; it downloads only
# together with -AcceptDownloads.
param([string]$GameFolder='',[string]$SetupFolder='',[ValidateSet('ask','yes','no')][string]$FrameGeneration='ask',
      [string]$Save='',[switch]$NewGame,[switch]$Quiet,[switch]$AcceptDownloads)
$ErrorActionPreference='Stop'
$ProgressPreference='SilentlyContinue'
try {
$package=$PSScriptRoot
$source=Join-Path $package 'source'
$supported='0.1.23'
$supportedMain='0a9dbf1f3816dd0fab0a08883d538c74d9b9fd7d939cb29aaf0947d71a201026'   # exefs\main of update 2.0.0
foreach ($need in 'VERSION.txt','settings.ini','play-path-tracing.ps1','uninstall-mod.ps1','source\tools\build_game.py','source\runtime\vk_streamline.cpp','source\deps\spirv-tools\SPIRV-Tools\LICENSE') {
    if (!(Test-Path -LiteralPath (Join-Path $package $need))) { throw "This package is incomplete ($need is missing). Unpack the whole zip first." }
}
$modVersion=(Get-Content -LiteralPath (Join-Path $package 'VERSION.txt') -TotalCount 1).Trim()

# ---- what can be downloaded: the maker's own address, the exact size and the SHA-256 of the file
$downloads=@{
    setup=@{name="XCX Recomp $supported setup";url='https://github.com/jmars125/xcx-recomp/releases/download/v0.1.23/XCX-Setup-0.1.23-windows.zip';
        size=146855514;sha='35a8ef6b6dae9f3138a258fa14b5ae8dfa38edbae3c933945482922779a1f272';licence='https://github.com/jmars125/xcx-recomp'}
    dlss=@{name='NVIDIA DLSS 310.9.1 (nvngx_dlss.dll)';url='https://raw.githubusercontent.com/NVIDIA/DLSS/v310.9.1/lib/Windows_x86_64/rel/nvngx_dlss.dll';
        size=58956912;sha='3975567b8943c53acce397f2b72380092f84f162d00b0d2c7d08a1025c563983';licence='https://github.com/NVIDIA/DLSS/blob/main/LICENSE.txt'}
    streamline=@{name='NVIDIA Streamline 2.14.16 (Frame Generation)';url='https://github.com/NVIDIA-RTX/Streamline/releases/download/v2.14.16/streamline-sdk-v2.14.16.zip';
        size=276016170;sha='32041e51db0cab709a271b72a352281b690c2abbd669a827809401a5dd23956b';licence='https://github.com/NVIDIA-RTX/Streamline/tree/v2.14.16'}
}
$frameFiles=[ordered]@{
    'nvngx_dlssg.dll'='8d59d49b36410dd6b62fef2503a5871d347415bd85d943fa0848563a95dd50c7'
    'sl.common.dll'='38eea3b4209afc455636ea372b5933d65fcc13becec6c84d101dcfc4d8648f75'
    'sl.dlss_g.dll'='3ed9538df724993bea8a050195a6a78b9c8c8a566d5b05ade477aab3c390e90f'
    'sl.interposer.dll'='b1d7395aebd7b9722841d64dcf7433680020b6a8e421f851c16d5ba0c2182edf'
    'sl.pcl.dll'='5698c38e722318681f215c9fe68e45b9bedd51378acc699d8eee26e961e57770'
    'sl.reflex.dll'='443577e869352436ff7ec8f4d9c90418d3e95368436ce219261e0f4f07a38122'
}

Add-Type -AssemblyName System.Windows.Forms,System.IO.Compression,System.IO.Compression.FileSystem
function Select-Folder([string]$text,[string]$start) {
    $dialog=New-Object System.Windows.Forms.FolderBrowserDialog
    $dialog.Description=$text; $dialog.ShowNewFolderButton=$false
    if ($start -and (Test-Path -LiteralPath $start)) { $dialog.SelectedPath=$start }
    if ($dialog.ShowDialog() -ne [System.Windows.Forms.DialogResult]::OK) { return '' }
    return $dialog.SelectedPath
}
function Read-YesNo([string]$title,[string]$text) {
    return [System.Windows.Forms.MessageBox]::Show($text,$title,[System.Windows.Forms.MessageBoxButtons]::YesNo,
        [System.Windows.Forms.MessageBoxIcon]::Question) -eq [System.Windows.Forms.DialogResult]::Yes
}
function Test-Hash([string]$path,[string]$sha) {
    return (Test-Path -LiteralPath $path -PathType Leaf) -and ((Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash -eq $sha)
}
function Test-Nvidia([string]$path) {
    $signature=Get-AuthenticodeSignature -LiteralPath $path
    return $signature.Status -eq 'Valid' -and $signature.SignerCertificate.Subject -match 'NVIDIA Corporation'
}
function Test-Save([string]$folder) { return $folder -and (Test-Path -LiteralPath (Join-Path $folder 'save') -PathType Container) }
function Test-Setup([string]$folder) {
    if (!$folder) { return $false }
    foreach ($need in 'VERSION','python\python.exe','llvm\bin\clang.exe','llvm\bin\clang++.exe','bin\ninja.exe','runtime\deps\include','runtime\deps\lib','recomp\patches-upd.txt','tools\data\expected-xcx-2.0.0.json','tools\data\cheats') {
        if (!(Test-Path -LiteralPath (Join-Path $folder $need))) { return $false }
    }
    return ((Get-Content -LiteralPath (Join-Path $folder 'VERSION') -Raw).Trim() -split '\+')[0] -eq $supported
}
function Get-Megabytes([long]$bytes) { return '{0:N0} MB' -f ($bytes/1MB) }
function Get-Download($item,[string]$target) {
    Write-Host "  downloading $($item.name), $(Get-Megabytes $item.size)"
    Write-Host "    from $($item.url)"
    $part="$target.part"
    if (Test-Path -LiteralPath $part) { Remove-Item -LiteralPath $part -Force -Confirm:$false }
    [Net.ServicePointManager]::SecurityProtocol=[Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12
    $request=[Net.WebRequest]::Create($item.url); $request.UserAgent='xcx-path-tracing-installer'; $request.Timeout=60000
    $response=$request.GetResponse()
    try {
        $from=$response.GetResponseStream(); $from.ReadTimeout=60000
        $to=[IO.File]::Create($part)
        try {
            $buffer=New-Object byte[] 1048576; $done=[long]0; $shown=-10
            while (($n=$from.Read($buffer,0,$buffer.Length)) -gt 0) {
                $to.Write($buffer,0,$n); $done+=$n
                if ($done -gt $item.size) { throw 'The file is larger than expected.' }
                $percent=[int][Math]::Floor(100.0*$done/$item.size)
                if ($percent -ge $shown+10) { $shown=$percent; Write-Host "    $percent %" }
            }
        } finally { $to.Dispose() }
    } finally { $response.Dispose() }
    if (!(Test-Hash $part $item.sha)) {
        Remove-Item -LiteralPath $part -Force -Confirm:$false
        throw "The download of $($item.name) is not the expected file (checksum differs). It was deleted."
    }
    Move-Item -LiteralPath $part -Destination $target -Force
    Write-Host '    checksum correct'
}

# ---- 1. the game folder and its version
if (!$GameFolder) {
    if ($Quiet) { throw 'With -Quiet the game folder must be given with -GameFolder.' }
    $GameFolder=Select-Folder 'Choose the folder of your PC version of Xenoblade Chronicles X (the one with xcx.exe, exefs and romfs).' ''
    if (!$GameFolder) { Write-Host 'Nothing installed.'; exit 1 }
}
$GameFolder=(Resolve-Path -LiteralPath $GameFolder).Path.TrimEnd('\')
foreach ($need in 'xcx.exe','exefs\main','romfs\index.json','romfs\romfs.bin') {
    if (!(Test-Path -LiteralPath (Join-Path $GameFolder $need))) { throw "'$GameFolder' is not the folder of the PC version: '$need' is missing." }
}
$mod=Join-Path $GameFolder 'path-tracing'
if (@(Get-Process -Name xcx -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq (Join-Path $mod 'xcx.exe') }).Count) { throw 'Close the modded game before installing.' }
if (!(Test-Hash (Join-Path $GameFolder 'exefs\main') $supportedMain)) {
    throw 'This game folder is not game update 2.0.0 (exefs\main differs). The mod supports only that version.'
}
$manifest=Join-Path $GameFolder 'xcx-install.json'
if (Test-Path -LiteralPath $manifest) {
    $release="$((Get-Content -LiteralPath $manifest -Raw | ConvertFrom-Json).release)"
    if ($release -and ($release -split '\+')[0] -ne $supported) { throw "This game folder was built by XCX Recomp $release. The mod supports $supported only." }
}
$libraries='SDL3.dll','libopus-0.dll','libc++.dll','libunwind.dll','libwinpthread-1.dll','xcx_xlate.exe','xcx_xlate.id'
foreach ($library in $libraries) {
    if (!(Test-Path -LiteralPath (Join-Path $GameFolder $library))) { throw "The game folder has no $library; run the XCX Recomp setup again first." }
}
$record=Join-Path $mod 'mod-install.json'
if ((Test-Path -LiteralPath $mod) -and !(Test-Path -LiteralPath $record) -and @(Get-ChildItem -LiteralPath $mod -Force | Where-Object { $_.Name -notin 'build-work','downloads','logs','profile','assets' }).Count) {
    throw "'$mod' exists and was not made by this installer. Move it away and try again."
}

# ---- 2. the graphics card
$cards=@(Get-CimInstance Win32_VideoController -ErrorAction SilentlyContinue | ForEach-Object { $_.Name })
$rtx=@($cards | Where-Object { $_ -match 'NVIDIA' -and $_ -match 'RTX' })
$fgCard=@($rtx | Where-Object { $_ -match 'RTX\s*(40|50|60)\d\d' }).Count -gt 0
if (!$rtx.Count) {
    $message="No NVIDIA RTX graphics card was found ($($cards -join ', ')).`n`nThis mod was only made for and tested on an NVIDIA RTX card and will most likely not run on yours."
    if ($Quiet) { Write-Host $message }
    elseif (!(Read-YesNo 'Graphics card' "$message`n`nInstall anyway?")) { Write-Host 'Nothing installed.'; exit 1 }
}

# ---- 3. what is there and what is missing
if ($SetupFolder -and !(Test-Setup $SetupFolder)) { throw "'$SetupFolder' is not a complete XCX Recomp $supported setup folder." }
if (!$SetupFolder) {
    $guesses=@()
    foreach ($near in (Split-Path $GameFolder -Parent),$GameFolder) {
        if ($near) { $guesses+=$near; $guesses+=@(Get-ChildItem -LiteralPath $near -Directory -Filter '*XCX-Setup*' -ErrorAction SilentlyContinue | ForEach-Object { $_.FullName }) }
    }
    $guesses+=Join-Path $env:LOCALAPPDATA 'XCX-Setup'
    $guesses+=Join-Path $mod 'downloads\XCX-Setup'
    foreach ($guess in $guesses) { if (Test-Setup $guess) { $SetupFolder=$guess; break } }
}
# An NVIDIA file counts as present when it is exactly the tested version, beside the game or from an earlier install.
function Find-File([string]$name,[string]$sha) {
    foreach ($folder in $GameFolder,$mod,(Join-Path $mod 'downloads')) { $path=Join-Path $folder $name; if (Test-Hash $path $sha) { return $path } }
    return ''
}
$found=@{}
$dlss=Find-File 'nvngx_dlss.dll' $downloads.dlss.sha
if ($dlss) { $found['nvngx_dlss.dll']=$dlss }
foreach ($name in $frameFiles.Keys) { $path=Find-File $name $frameFiles[$name]; if ($path) { $found[$name]=$path } }
$haveFrame=@($frameFiles.Keys | Where-Object { $found[$_] }).Count -eq $frameFiles.Count

Write-Host "Path Tracing $modVersion"
Write-Host "  game folder         $GameFolder"
Write-Host "  graphics card       $(if ($rtx.Count) {$rtx -join ', '} else {'no NVIDIA RTX card found'})"
Write-Host "  setup tools         $(if ($SetupFolder) {$SetupFolder} else {'MISSING (needed)'})"
Write-Host "  NVIDIA DLSS         $(if ($dlss) {'found'} else {'MISSING (needed)'})"
Write-Host "  Frame Generation    $(if ($haveFrame) {'found'} else {'missing (optional)'})"
Write-Host ''

if (!$SetupFolder -and !$Quiet) {
    if (Read-YesNo 'XCX Recomp setup' "The XCX Recomp $supported setup folder was not found. Its compiler is needed to build the mod.`n`nDo you still have that folder on this PC?`n`nYes: choose it.`nNo: the installer offers to download it.") {
        $SetupFolder=Select-Folder 'Choose the XCX Recomp setup folder (it contains XCX-Setup.exe and the folders python, llvm, bin, recomp and runtime).' ''
        if ($SetupFolder -and !(Test-Setup $SetupFolder)) { Write-Host "'$SetupFolder' is not a complete $supported setup folder."; $SetupFolder='' }
    }
}
$wantFrame=$haveFrame
if ($FrameGeneration -eq 'no') { $wantFrame=$false }
elseif (!$haveFrame) {
    if ($FrameGeneration -eq 'yes') { $wantFrame=$true }
    elseif (!$Quiet -and $fgCard) {
        $wantFrame=Read-YesNo 'Frame Generation (optional)' ("Your card supports NVIDIA Frame Generation, but its files are not in your game folder.`n`n"+
            "Download them from NVIDIA's page?`n`n$($downloads.streamline.url)`n$(Get-Megabytes $downloads.streamline.size), NVIDIA's licence: $($downloads.streamline.licence)`n`n"+
            'Only six files of it are kept. Without them the mod works, but has no Frame Generation.')
    }
}
$wanted=@()
if (!$SetupFolder) { $wanted+='setup' }
if (!$dlss) { $wanted+='dlss' }
$frameAsked=$wantFrame -and !$haveFrame
if ($wanted.Count) {
    $list=($wanted | ForEach-Object { $d=$downloads[$_]; "$($d.name), $(Get-Megabytes $d.size)`n$($d.url)`nLicence: $($d.licence)" }) -join "`n`n"
    if ($Quiet) { if (!$AcceptDownloads) { throw "Needed files are missing. Run without -Quiet, or add -AcceptDownloads to download:`n$list" } }
    elseif (!(Read-YesNo 'Needed files are missing' "These files are needed and were not found. Download them now from their makers' pages?`n`n$list")) {
        Write-Host 'Nothing installed: the needed files are missing.'; exit 1
    }
}
if ($frameAsked -and $Quiet -and !$AcceptDownloads) { throw 'Frame Generation needs a download. Add -AcceptDownloads, or use -FrameGeneration no.' }
if ((New-Object IO.DriveInfo ([IO.Path]::GetPathRoot($GameFolder))).AvailableFreeSpace -lt 12GB) { throw 'The installation needs about 12 GB of free space on the drive of the game folder (most of it is freed afterwards).' }

# ---- 4. the downloads
$fetch=Join-Path $mod 'downloads'
$logs=Join-Path $mod 'logs'
New-Item -ItemType Directory -Path $logs -Force | Out-Null
if ($wanted.Count -or $frameAsked) {
    New-Item -ItemType Directory -Path $fetch -Force | Out-Null
    if ('setup' -in $wanted) {
        $zip=Join-Path $fetch 'XCX-Setup.zip'; $unpack=Join-Path $fetch 'setup-unpack'
        Get-Download $downloads.setup $zip
        if (Test-Path -LiteralPath $unpack) { Remove-Item -LiteralPath $unpack -Recurse -Force -Confirm:$false }
        [IO.Compression.ZipFile]::ExtractToDirectory($zip,$unpack)
        $inner=@(@($unpack)+@(Get-ChildItem -LiteralPath $unpack -Directory | ForEach-Object { $_.FullName }) | Where-Object { Test-Setup $_ })
        if (!$inner.Count) { throw 'The downloaded setup does not have the expected folders.' }
        $SetupFolder=Join-Path $fetch 'XCX-Setup'
        if (Test-Path -LiteralPath $SetupFolder) { Remove-Item -LiteralPath $SetupFolder -Recurse -Force -Confirm:$false }
        Move-Item -LiteralPath $inner[0] -Destination $SetupFolder
        foreach ($old in $unpack,$zip) { if (Test-Path -LiteralPath $old) { Remove-Item -LiteralPath $old -Recurse -Force -Confirm:$false } }
    }
    if ('dlss' -in $wanted) {
        $target=Join-Path $fetch 'nvngx_dlss.dll'
        if (!(Test-Hash $target $downloads.dlss.sha)) { Get-Download $downloads.dlss $target }
        $found['nvngx_dlss.dll']=$target
    }
    if ($frameAsked) {
        $zip=Join-Path $fetch 'streamline.zip'
        if (!(Test-Hash $zip $downloads.streamline.sha)) { Get-Download $downloads.streamline $zip }
        $archive=[IO.Compression.ZipFile]::OpenRead($zip)
        try {
            foreach ($name in $frameFiles.Keys) {
                $entry=@($archive.Entries | Where-Object { ($_.FullName -replace '\\','/') -match "(^|/)bin/x64/$([regex]::Escape($name))$" })
                if ($entry.Count -ne 1) { throw "NVIDIA's archive has no $name in bin/x64." }
                $target=Join-Path $fetch $name
                [IO.Compression.ZipFileExtensions]::ExtractToFile($entry[0],$target,$true)
                if (!(Test-Hash $target $frameFiles[$name])) { throw "$name from NVIDIA's archive is not the expected file." }
                $found[$name]=$target
            }
        } finally { $archive.Dispose() }
        Remove-Item -LiteralPath $zip -Force -Confirm:$false
    }
}
$nvidia=@('nvngx_dlss.dll'); if ($wantFrame) { $nvidia+=@($frameFiles.Keys) }
foreach ($name in $nvidia) { if (!(Test-Nvidia $found[$name])) { throw "$($found[$name]) has no valid NVIDIA signature and is not used." } }
$SetupFolder=(Resolve-Path -LiteralPath $SetupFolder).Path.TrimEnd('\')
$setupVersion=(Get-Content -LiteralPath (Join-Path $SetupFolder 'VERSION') -Raw).Trim()

# ---- 5. the program and its two tables, made from the game's own files
$work=Join-Path $mod 'build-work'
$tree=Join-Path $work 'source'
if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force -Confirm:$false }
foreach ($folder in (Join-Path $work 'tmp'),(Join-Path $mod 'assets')) { New-Item -ItemType Directory -Path $folder -Force | Out-Null }
$buildLog=Join-Path $logs 'install-build.log'
"Path Tracing $modVersion, setup $setupVersion, $(Get-Date -Format o)" | Out-File -LiteralPath $buildLog -Encoding utf8
Write-Host 'Building the mod from your game files. This can take a while; nothing needs to be pressed.'
Copy-Item -LiteralPath $source -Destination $tree -Recurse
# the setup's own lists for this game version: patches, checksums, cheats (off), speed profile
Copy-Item -LiteralPath (Join-Path $SetupFolder 'tools\data') -Destination (Join-Path $tree 'tools\data') -Recurse
Copy-Item -LiteralPath (Join-Path $SetupFolder 'recomp\patches-upd.txt') -Destination (Join-Path $tree 'recomp')
$python=Join-Path $SetupFolder 'python\python.exe'
$ninja=Join-Path $SetupFolder 'bin\ninja.exe'
$llvm=Join-Path $SetupFolder 'llvm'
$exefs=Join-Path $GameFolder 'exefs'
$romfs=Join-Path $GameFolder 'romfs'
function Invoke-Step([string]$what,[string[]]$arguments) {
    Write-Host "  $what ..."
    "== $what" | Out-File -LiteralPath $buildLog -Append -Encoding utf8
    $watch=[Diagnostics.Stopwatch]::StartNew()
    $ErrorActionPreference='Continue'
    & $python -B @arguments 2>&1 | ForEach-Object { "$_" } | Out-File -LiteralPath $buildLog -Append -Encoding utf8
    $code=$LASTEXITCODE
    $ErrorActionPreference='Stop'
    if ($code) { throw "The step '$what' failed (exit code $code). See $buildLog" }
    Write-Host ('    done in {0:N0} s' -f $watch.Elapsed.TotalSeconds)
}
$variables=[ordered]@{TEMP=(Join-Path $work 'tmp');TMP=(Join-Path $work 'tmp');TMPDIR=(Join-Path $work 'tmp');PYTHONUTF8='1'
    XCX_BUILD_RT_NATIVE_EVAL='1';XCX_RT_MATERIAL_METADATA=(Join-Path $work 'programs.pkl')}
$saved=@{}; foreach ($name in $variables.Keys) { $saved[$name]=[Environment]::GetEnvironmentVariable($name); [Environment]::SetEnvironmentVariable($name,$variables[$name]) }
Push-Location -LiteralPath $tree
try {
    Invoke-Step 'reading scenery and shaders from the game' @('tools\rt_game_tables.py','--romfs',$romfs,'--scenery',(Join-Path $work 'scenery.bin'),'--programs',(Join-Path $work 'programs.pkl'))
    Invoke-Step 'translating the game program' @('recomp\gen.py','--exefs',$exefs,'--out','generated\mod','--patches','recomp\patches-upd.txt','--mod-menu-hook')
    Invoke-Step 'compiling the shader linker' @('tools\build_rt_linker.py','--out','build\linker','--toolchain',$llvm,'--ninja',$ninja)
    # processors without AVX2 get the older variant
    Add-Type -Namespace PathTracingMod -Name Cpu -MemberDefinition '[System.Runtime.InteropServices.DllImport("kernel32.dll")] public static extern bool IsProcessorFeaturePresent(uint feature);'
    $cpu=if ([PathTracingMod.Cpu]::IsProcessorFeaturePresent(40)) {'x86-64-v3'} else {'x86-64-v2'}
    $arguments=@('tools\build_game.py','--version','upd','--gen','generated\mod','--out','build\mod','--exefs',$exefs,'--romfs',$romfs,
        '--profile',(Join-Path $mod 'profile'),'--cpu',$cpu,'--toolchain',$llvm,'--deps',(Join-Path $SetupFolder 'runtime\deps'),'--ninja',$ninja,
        '--expected','tools\data\expected-xcx-2.0.0.json','--streamline','deps\streamline\include')
    if (Test-Path -LiteralPath 'tools\data\pgo\pgo-upd.profdata.xz') { $arguments+='--pgo','tools\data\pgo\pgo-upd.profdata.xz' }
    Invoke-Step 'compiling the game (the long step)' $arguments
} finally {
    Pop-Location
    foreach ($name in $saved.Keys) { [Environment]::SetEnvironmentVariable($name,$saved[$name]) }
}
$built=Join-Path $tree 'build\mod'
$parts=(Join-Path $built 'xcx.exe'),(Join-Path $built 'romfs-index.bin'),(Join-Path $tree 'build\linker\xcx_rt_link.dll')
foreach ($part in $parts) { if (!(Test-Path -LiteralPath $part)) { throw "The build finished without $(Split-Path $part -Leaf). See $buildLog" } }
Copy-Item -LiteralPath $parts -Destination $mod -Force
Copy-Item -LiteralPath (Join-Path $work 'scenery.bin') -Destination (Join-Path $mod 'assets\scenery.bin') -Force
foreach ($library in $libraries) { Copy-Item -LiteralPath (Join-Path $GameFolder $library) -Destination $mod -Force }
foreach ($name in $nvidia) { $target=Join-Path $mod $name; if ($found[$name] -ne $target) { Copy-Item -LiteralPath $found[$name] -Destination $target -Force } }
if (!$wantFrame) { foreach ($name in $frameFiles.Keys) { $old=Join-Path $mod $name; if (Test-Path -LiteralPath $old) { Remove-Item -LiteralPath $old -Force -Confirm:$false } } }
# from here on the uninstaller recognises the folder
$files=[ordered]@{}
foreach ($name in @('xcx.exe','xcx_rt_link.dll')+$libraries+$nvidia) { $files[$name]=(Get-FileHash -LiteralPath (Join-Path $mod $name) -Algorithm SHA256).Hash }
[ordered]@{mod_version=$modVersion;installed_utc=[DateTime]::UtcNow.ToString('o');recomp=$setupVersion;frame_generation=[bool]$wantFrame;files=$files} |
    ConvertTo-Json | Set-Content -LiteralPath $record -Encoding ascii
Write-Host '  checking the built program ...'
$ErrorActionPreference='Continue'
Push-Location -LiteralPath $mod
& (Join-Path $mod 'xcx.exe') --selftest 2>&1 | ForEach-Object { "$_" } | Out-File -LiteralPath $buildLog -Append -Encoding utf8
$selftest=$LASTEXITCODE
Pop-Location
$ErrorActionPreference='Stop'
if ($selftest) { throw "The built program did not pass its self-test (exit code $selftest). See $buildLog" }
Remove-Item -LiteralPath $work -Recurse -Force -Confirm:$false
# a downloaded setup is kept for the next installation, the rest is in place now
if (Test-Path -LiteralPath $fetch) {
    Get-ChildItem -LiteralPath $fetch -Force | Where-Object { $_.Name -ne 'XCX-Setup' } | Remove-Item -Recurse -Force -Confirm:$false
    if (!@(Get-ChildItem -LiteralPath $fetch -Force).Count) { Remove-Item -LiteralPath $fetch -Force -Confirm:$false }
}

# ---- 6. scripts, notices and settings; a settings file that exists is kept
foreach ($name in 'play-path-tracing.ps1','uninstall-mod.ps1') { Copy-Item -LiteralPath (Join-Path $package $name) -Destination $mod -Force }
New-Item -ItemType Directory -Path (Join-Path $mod 'licenses'),(Join-Path $mod 'settings') -Force | Out-Null
Copy-Item -Path (Join-Path $source 'licenses\*') -Destination (Join-Path $mod 'licenses') -Force
Copy-Item -LiteralPath (Join-Path $package 'LICENSE'),(Join-Path $package 'THIRD_PARTY_NOTICES.md') -Destination (Join-Path $mod 'licenses') -Force
$common=[IO.File]::ReadAllText((Join-Path $package 'settings.ini')).TrimEnd()
foreach ($variant in @(@('quality-base',67,16,0),@('performance-base',50,4,0),@('quality-fg2x',67,16,1),@('performance-fg2x',50,4,1))) {
    $path=Join-Path $mod "settings\$($variant[0]).ini"
    if (!(Test-Path -LiteralPath $path)) { [IO.File]::WriteAllText($path,"$common`nrender_scale = $($variant[1])`npt_far_start = $($variant[2])`nsl_frame_generation = $($variant[3])`n") }
}
$shortcuts=[ordered]@{'Play Path Tracing Quality.cmd'='-Preset quality';'Play Path Tracing Performance.cmd'='-Preset performance'
    'Play Path Tracing Quality FG 2x.cmd'='-Preset quality -FrameGeneration';'Play Path Tracing Performance FG 2x.cmd'='-Preset performance -FrameGeneration'}
foreach ($name in $shortcuts.Keys) {
    $path=Join-Path $GameFolder $name
    if ($name -like '*FG 2x*' -and !$wantFrame) { if (Test-Path -LiteralPath $path) { Remove-Item -LiteralPath $path -Force -Confirm:$false }; continue }
    "@echo off`r`npowershell.exe -NoProfile -ExecutionPolicy Bypass -File `"%~dp0path-tracing\play-path-tracing.ps1`" $($shortcuts[$name])`r`nif errorlevel 1 pause" | Set-Content -LiteralPath $path -Encoding ascii
}
@'
@echo off
rem Removes the mod from this game folder. It asks before removing the mod's save.
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0path-tracing\uninstall-mod.ps1" & pause & exit /b
'@ | Set-Content -LiteralPath (Join-Path $GameFolder 'Uninstall Path Tracing Mod.cmd') -Encoding ascii

# ---- 7. the mod's own save, made once
$profileFolder=Join-Path $mod 'profile'
if (Test-Path -LiteralPath $profileFolder) { Write-Host "The mod's save exists already and is kept." }
else {
    $own=Join-Path $GameFolder 'profile'
    if (!$NewGame -and !$Save) {
        if ($Quiet) { if (Test-Save $own) { $Save=$own } }
        elseif (Read-YesNo 'Save for the mod' "Start from a copy of a save you already have?`n`nYes: choose its profile folder. Your save is only copied, never changed.`nNo: start a new game.") {
            $Save=Select-Folder 'Choose the profile folder to copy (it contains a folder named save).' $own
            if (!$Save) { Write-Host 'No folder was chosen. The program is built, but the mod has no save yet: run the installer again to choose one.'; exit 1 }
        }
    }
    if ($Save) {
        if (!(Test-Save $Save)) { throw "'$Save' has no folder named 'save'. The program is built; run the installer again and choose the profile folder." }
        Copy-Item -LiteralPath $Save -Destination $profileFolder -Recurse
        Write-Host "The mod's save was copied from $Save"
    } else { New-Item -ItemType Directory -Path $profileFolder | Out-Null; Write-Host 'The mod starts with a new game.' }
}
Write-Host ''
Write-Host "Installed version $modVersion. Start one of the 'Play Path Tracing' files in $GameFolder"
Write-Host "To remove the mod: 'Uninstall Path Tracing Mod.cmd'."
} catch {
    Write-Host ''
    Write-Host "Not installed: $($_.Exception.Message)" -ForegroundColor Red
    exit 1
}
