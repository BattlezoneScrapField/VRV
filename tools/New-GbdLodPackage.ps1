<# T-684: the LOD package for GBD (an official patch, 206 and later): notes,
   the maker's source, MeshLodTool.exe built here with the release flags and
   run once on the stock game as a check, and the High-detail comparison shots.
   Writes dist\gbd\VRV-LOD\ and dist\gbd\VRV-LOD.zip (both replaced). #>
[CmdletBinding()]
param(
    [string]$Game=$(if($env:BZCC_DIR){$env:BZCC_DIR}else{'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R'}),
    [string]$Shots=''
)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
if(-not $Shots){$Shots=Join-Path (Split-Path $repo -Parent) '.saipen\evidence\T-676\shots-h'}
$dist=Join-Path $repo 'dist\gbd'
$folder=Join-Path $dist 'VRV-LOD'
$zip=Join-Path $dist 'VRV-LOD.zip'
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-gbd-lod-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $stage=Join-Path $work 'VRV-LOD'
    $files=[ordered]@{
        'README.md'='tools\gbd-lod\README.md'
        'LOD.md'='docs\LOD.md'
        'src\shared\MeshLod.h'='src\shared\MeshLod.h'
        'src\shared\MeshLod.cpp'='src\shared\MeshLod.cpp'
        'src\shared\RuntimeAi.h'='src\shared\RuntimeAi.h'
        'src\shared\RuntimeData.h'='src\shared\RuntimeData.h'
        'src\shared\HudTuner.h'='src\shared\HudTuner.h'
        'src\shared\EngineLodGate.h'='src\shared\EngineLodGate.h'
        'tools\MeshLodTool.cpp'='tools\MeshLodTool.cpp'
        'tools\tests\MeshLodTests.cpp'='tools\tests\MeshLodTests.cpp'
        'third_party\meshoptimizer\meshoptimizer.h'='third_party\meshoptimizer\meshoptimizer.h'
        'third_party\meshoptimizer\simplifier.cpp'='third_party\meshoptimizer\simplifier.cpp'
        'third_party\meshoptimizer\allocator.cpp'='third_party\meshoptimizer\allocator.cpp'
        'third_party\meshoptimizer\LICENSE.md'='third_party\meshoptimizer\LICENSE.md'
    }
    foreach($to in $files.Keys){
        $target=Join-Path $stage $to
        New-Item -ItemType Directory -Force -Path (Split-Path $target -Parent) | Out-Null
        Copy-Item -LiteralPath (Join-Path $repo $files[$to]) -Destination $target
    }
    # The package builds itself the same way this script builds the tool.
    $build="@echo off`r`nrem Builds bin\MeshLodTool.exe and bin\MeshLodTests.exe with MSVC (x86). Run from a VS 2022 x86 prompt, or set VCVARS to vcvars32.bat.`r`n"+
        "setlocal`r`nif defined VCVARS call `"%VCVARS%`" >nul || exit /b 1`r`nset P=%~dp0`r`nif not exist `"%P%bin`" mkdir `"%P%bin`"`r`nif not exist `"%P%obj`" mkdir `"%P%obj`"`r`n"+
        "cl /nologo /c /EHsc /W3 /std:c++17 /O2 /MT /D NDEBUG /Fo:`"%P%obj\\`" `"%P%third_party\meshoptimizer\simplifier.cpp`" `"%P%third_party\meshoptimizer\allocator.cpp`" || exit /b 1`r`n"+
        "cl /nologo /EHsc /W4 /WX /std:c++17 /O2 /MT /D NDEBUG /I`"%P%src\shared`" /Fe:`"%P%bin\MeshLodTool.exe`" /Fo:`"%P%obj\\`" `"%P%tools\MeshLodTool.cpp`" `"%P%src\shared\MeshLod.cpp`" `"%P%obj\simplifier.obj`" `"%P%obj\allocator.obj`" || exit /b 1`r`n"+
        "cl /nologo /EHsc /W4 /WX /std:c++17 /O2 /MT /D NDEBUG /I`"%P%src\shared`" /Fe:`"%P%bin\MeshLodTests.exe`" /Fo:`"%P%obj\\`" `"%P%tools\tests\MeshLodTests.cpp`" `"%P%src\shared\MeshLod.cpp`" `"%P%obj\simplifier.obj`" `"%P%obj\allocator.obj`" || exit /b 1`r`n"+
        "`"%P%bin\MeshLodTests.exe`" || exit /b 1`r`n"
    [IO.File]::WriteAllText((Join-Path $stage 'build.cmd'),$build)
    $vcvars=$env:VCVARS
    if(-not $vcvars){$vcvars='S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat'}
    $runner=Join-Path $work 'run.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`nset VCVARS=$vcvars`r`ncall `"$stage\build.cmd`" || exit /b 1`r`n")
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE){throw 'the package does not build'}
    Remove-Item -LiteralPath (Join-Path $stage 'obj') -Recurse -Force
    Remove-Item -LiteralPath (Join-Path $stage 'bin\MeshLodTests.exe') -Force
    # The tool on the stock game: every class with a big enough model gets its lines.
    $stock=Join-Path $Game 'bz2r_res'
    if(Test-Path -LiteralPath $stock){
        $out=Join-Path $work 'stock'
        $report=& (Join-Path $stage 'bin\MeshLodTool.exe') $out $stock
        if($LASTEXITCODE){throw 'MeshLodTool failed on the stock game'}
        $report | ForEach-Object {Write-Output "stock: $_"}
        $odf=Join-Path $out 'odf\ivtank.odf'
        if(-not (Test-Path -LiteralPath $odf) -or -not (Select-String -LiteralPath $odf -Pattern '^geometryname = "ivtank00_vl2\.xsi"' -Quiet)){throw 'ivtank.odf did not get its LOD lines'}
        foreach($mesh in 'ivtank00_vl1.msh','ivtank00_vl2.msh'){if(-not (Test-Path -LiteralPath (Join-Path $out "msh\$mesh"))){throw "$mesh was not made"}}
    }else{Write-Output "NOT RUN: the tool on the stock game ($stock absent)"}
    $shotNames='h1-lod.png','h1-full.png','h5-sat.png','h5-satfull.png','sheet-h.png'
    if(Test-Path -LiteralPath $Shots){
        New-Item -ItemType Directory -Path (Join-Path $stage 'shots') | Out-Null
        foreach($n in $shotNames){Copy-Item -LiteralPath (Join-Path $Shots $n) -Destination (Join-Path $stage "shots\$n")}
    }else{throw "shots not found: $Shots"}
    New-Item -ItemType Directory -Force -Path $dist | Out-Null
    $newZip=Join-Path $work 'VRV-LOD.zip'
    Compress-Archive -Path $stage -DestinationPath $newZip
    if(Test-Path -LiteralPath $folder){Remove-Item -LiteralPath $folder -Recurse -Force}
    Move-Item -LiteralPath $stage -Destination $folder
    Move-Item -LiteralPath $newZip -Destination $zip -Force
    $size=(Get-Item -LiteralPath $zip).Length
    Write-Output ("GBD LOD package: {0} ({1:N1} MB, {2} files)" -f $zip,($size/1MB),@(Get-ChildItem -LiteralPath $folder -Recurse -File).Count)
}finally{
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-gbd-lod-*'){throw 'Unexpected cleanup path.'}
    if(Test-Path -LiteralPath $resolved){Remove-Item -LiteralPath $resolved -Recurse -Force}
}
