<# Execute the map editor's Mirror and Shape tabs (src/shared/TerrainFile.h,
TerrainShape.h, ObjectSymmetry.h, EditorTerrain.h) without the game, in the
debug and the release build: the .ter file, symmetry, Smooth, Rough, Relief,
the objects' copies and a press of the tabs' buttons. With the game or its Workshop items installed, every
version 5 .ter there must read and write back byte for byte. #>
[CmdletBinding()]
param([string[]]$Roots = @('V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R\bz2r_res', 'V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970'))
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-terrain-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared'
    $list=Join-Path $work 'ter.txt'
    $files=@(foreach($r in $Roots) { if(Test-Path -LiteralPath $r) { Get-ChildItem -LiteralPath $r -Recurse -File -Filter '*.ter' | ForEach-Object FullName } })
    [IO.File]::WriteAllLines($list,[string[]]$files)
    $fixture=Join-Path $PSScriptRoot 'tests/TerrainTests.cpp'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'terrain.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/terrain.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if($LASTEXITCODE) {throw 'Terrain fixture did not compile.'}
        if($files.Count -and $flags -like '/O2*') { & $exe $list 2>&1 | Out-Host } else { & $exe 2>&1 | Out-Host }
        if($LASTEXITCODE) {throw 'Terrain fixture failed.'}
    }
    if(-not $files.Count) { Write-Host 'SKIP: no game or Workshop .ter files to read back.' }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-terrain-*') {throw 'Unexpected fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
