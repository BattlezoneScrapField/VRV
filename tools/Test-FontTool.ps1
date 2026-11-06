[CmdletBinding()]
param([string]$Font,[string]$Metrics,[string]$Library,[string]$NativeImage)
$ErrorActionPreference='Stop'
if([bool]$Font -ne [bool]$Metrics){throw 'Supply both -Font and -Metrics'}
if($Library -and $Font){throw 'Choose either -Library or the explicit font pair'}
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-font-tool-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work|Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    if($Font){$Font=(Resolve-Path -LiteralPath $Font).Path;$Metrics=(Resolve-Path -LiteralPath $Metrics).Path}
    if($Library){$Library=(Resolve-Path -LiteralPath $Library).Path}
    if($NativeImage){$NativeImage=(Resolve-Path -LiteralPath $NativeImage).Path}
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')){
        $exe=Join-Path $work 'font.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/font.obj`" `"$PSScriptRoot/tests/BitmapFontTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Bitmap font fixture did not compile'}
        if($Library){& $exe --library $Library}elseif($Font){& $exe $Font $Metrics}else{& $exe}
        if($LASTEXITCODE){throw 'Bitmap font fixture failed'}
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/lookup.obj`" `"$PSScriptRoot/tests/FontLookupTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Native font lookup fixture did not compile'}
        if($NativeImage){& $exe $NativeImage}else{& $exe}
        if($LASTEXITCODE){throw 'Native font lookup fixture failed'}
        # The Font Tool's core (T-629): the shipped library and 2.0.185's interface file.
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/tool.obj`" `"$PSScriptRoot/tests/FontToolTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Font Tool fixture did not compile'}
        $toolArgs=@()
        $shipped=Join-Path $repo 'mod/Data/Fonts/vrv_fonts.list'
        if(Test-Path -LiteralPath $shipped){$toolArgs+=@('--library',$shipped)}
        $game=if($env:BZCC_DIR){$env:BZCC_DIR}else{'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R'}
        $init=Join-Path $repo '..\reference\BZCC-2.0.185\bz2r_res\config\game\bzgame_init.cfg'
        if(-not (Test-Path -LiteralPath $init)){$init=Join-Path $game 'bz2r_res\config\game\bzgame_init.cfg'}
        if(Test-Path -LiteralPath $init){$toolArgs+=@('--init',$init)}
        $stockFonts=Join-Path $game 'bz2r_res\interface'
        if(Test-Path -LiteralPath $stockFonts){$toolArgs+=@('--stock',$stockFonts)}
        & $exe @toolArgs
        if($LASTEXITCODE){throw 'Font Tool fixture failed'}
    }
    # T-691: the engine reopens font files when a mission finishes loading: the mission's stream must see them,
    # and Apply must rewrite the copies this process mounted, or Restart shows blocks or the old font.
    $bootstrap=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/WorkshopBootstrap.cpp'))
    $mount=$bootstrap.IndexOf('AddDirRecurse(\"@mydocsdir\\Runtime\\Colours\\Fonts\")')
    if($mount -lt 0 -or $mount -gt $bootstrap.IndexOf('AddStream(\"base\"); } SetActiveStream(\"vrv_runtime\")')){throw 'vrv_runtime does not list the fonts before base.'}
    # T-694: the names exist before that mount, or a font picked in this mission cannot load.
    $reserve=$bootstrap.IndexOf('vrv::fonts::ReserveNames(')
    if($reserve -lt 0 -or $reserve -gt $mount){throw 'The font names are not reserved before the mount.'}
    $host694=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/FontToolHost.cpp'))
    if(-not $host694.Contains('playnow::RefreshSessions(files);')){throw 'Apply does not rewrite the mounted copies.'}
    # T-694: the page's own decisions, which only the game runs: family on every role, in use by itself.
    foreach($line in @('if(s.every) SetFamily(s.draft, id);','if(s.pending && GetTickCount64() - s.changedAt >= kAPPLY_MS)','if(S().pending) Apply(false);','running ? LoadChanged() : std::string()')){
        if(-not $host694.Contains($line)){throw "The Font Tool page lost: $line"}
    }
    # T-629 follow-up: VRV's panels follow Tiny, and the legacy safe name follows it in flight.
    if(-not $host694.Contains('const char *OwnFont()') -or -not $host694.Contains('return "TINY";')){throw 'VRV''s panels do not use the Tiny role.'}
    if(-not $host694.Contains('fontswap::SafeHash') -or -not $host694.Contains('LoadSafe(image)')){throw 'The legacy safe font is not reloaded in flight.'}
} finally {
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-font-tool-*'){throw 'Unexpected font fixture cleanup path'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
