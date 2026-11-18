<# The keyboard in the menus (T-680): src/shared/MenuKeys.cpp executed against a
control tree laid out as the engine's, in the debug and the exact release flags,
with the pump's AL and the frame's call as the engine makes them. Its code sites
against the recorded 2.0.185 image when that is here. Then the coverage: every
page file of VRV, the game and VSR, by class (tests/MenuKeysCoverage.py). #>
[CmdletBinding()]
param([string]$Game = $(if ($env:BZCC_DIR) { $env:BZCC_DIR } else { 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R' }),[string]$Implementation)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-menukeys-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $source = Join-Path $PSScriptRoot 'tests/MenuKeysTests.cpp'
    if($Implementation) {
        $sourceText=[IO.File]::ReadAllText($source)
        $sourceText=$sourceText.Replace('../../src/shared/MenuKeys.cpp',([IO.Path]::GetFullPath($Implementation).Replace('\','/'))).Replace('../../src/shared/OldMenuKeys.h',((Join-Path $repo 'src/shared/OldMenuKeys.h').Replace('\','/')))
        $source=Join-Path $work 'MenuKeysTests.cpp'
        [IO.File]::WriteAllText($source,$sourceText)
    }
    $capture = Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
    $haveCapture = Test-Path -LiteralPath $capture
    if (-not $haveCapture) { Write-Output 'NOT RUN: the code sites against the recorded image (capture absent)' }
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        if (Test-Path -LiteralPath $vswhere) {
            $vs = & $vswhere -latest -products * -property installationPath
            if ($vs) { $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat' }
        }
        if (-not $vcvars -or -not (Test-Path -LiteralPath $vcvars)) { $vcvars = 'S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat' }
    }
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'menukeys.exe'
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncd /d `"$work`"`r`ncall `"$vcvars`" >nul 2>nul`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo\src\shared`" `"$source`" /Fe:`"$exe`" >cl.log 2>&1 || (type cl.log & exit /b 1)`r`n")
        & $env:ComSpec /d /c $runner
        if ($LASTEXITCODE) { throw "The menu keys test did not compile with $flags." }
        if ($haveCapture) { & $exe $capture } else { & $exe }
        if ($LASTEXITCODE) { throw "The menu keys test failed with $flags." }
    }
    $roots = @((Join-Path $repo 'mod/Data/Config'))
    $stock = Join-Path $Game 'bz2r_res/config'
    if (Test-Path -LiteralPath $stock) { $roots += $stock } else { Write-Output 'NOT RUN: the coverage of the game''s pages (game absent)' }
    $vsr = Join-Path $Game '../../workshop/content/624970/1325933293'
    if (Test-Path -LiteralPath $vsr) { $roots += (Resolve-Path -LiteralPath $vsr).Path } else { Write-Output 'NOT RUN: the coverage of VSR''s pages (VSR absent)' }
    & python -I (Join-Path $PSScriptRoot 'tests/MenuKeysCoverage.py') (Join-Path $repo 'src/shared/MenuKeysRules.h') @roots
    if ($LASTEXITCODE) { throw 'The menu keys coverage failed.' }
    # What must stay out of the build: the module is the only keyboard in the menus.
    $bootstrap = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/WorkshopBootstrap.cpp'))
    if ($bootstrap.Contains('ShellKeys')) { throw 'WorkshopBootstrap.cpp still writes the old keys.' }
    $prepare = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/MapPreparation.cpp'))
    if (-not $prepare.Contains('vrv::menukeys::Install(') -or -not $prepare.Contains('RemoveOldMenuKeys();')) { throw 'MapPreparation.cpp does not start the keys.' }
    $build = [IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
    if ($build -notmatch 'SRC_VrvPrepare=[^\r\n]*shared\\MenuKeys\.cpp') { throw 'build.cmd does not build the keys into VrvPrepare.' }
    # T-691: pages an older VRV left in the profile are read before any DLL runs. The
    # variable their frames read must exist before the first page, or the game aborts.
    $main = [IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Shell/bzshell.cfg'))
    $variable = $main.IndexOf('CreateInteger("vrv.kb.focus"')
    if ($variable -lt 0 -or $variable -gt $main.IndexOf('Exec("')) { throw 'bzshell.cfg does not make vrv.kb.focus before the first page.' }
    if (-not $main.Contains('DefineColorGroup("VRVKBFOCUS")')) { throw 'bzshell.cfg does not keep the old frames unseen.' }
    foreach ($old in @('vrv_kb_go.cfg', 'vrv_kb_h_1.cfg', 'vrv_kb_h_4.cfg')) {
        if (-not (Test-Path -LiteralPath (Join-Path $repo "mod/Data/Config/Shell/$old"))) { throw "$old is missing: an older page in a profile would abort the game." }
        if (-not ([IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Get-PackageData.ps1')).Contains("Data/Config/Shell/$old"))) { throw "$old is not in the package: an older page in a profile would abort the game." }
    }
    Write-Output 'PASS: the menu keys'
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-menukeys-*') { throw 'Unexpected test folder.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
