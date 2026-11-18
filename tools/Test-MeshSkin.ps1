<# T-852: holes on animated skins (MeshSkinTests.cpp): skin weights, their
   binding to the drawn surface, the pose from the engine's bone matrices and
   the bone snapshot of a live object on fake memory, in debug and the release
   flags; when the game and packs are installed, every skinned mesh must bind
   and pose back at its bind pose, and the Constructor and Scion craft must. #>
[CmdletBinding()]
param(
    [string]$Game=$(if(Test-Path -LiteralPath 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R'){'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R'}elseif($env:BZCC_DIR){$env:BZCC_DIR}else{'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R'}),
    [string]$Workshop=$(if(Test-Path -LiteralPath 'V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970'){'V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970'}else{''})
)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-mesh-skin-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        if(Test-Path -LiteralPath $vswhere){$vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath;if($vs){$vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'}}
        if(-not $vcvars){$vcvars='S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat'}
    }
    if(-not $Workshop){$Workshop=Join-Path (Split-Path (Split-Path (Split-Path $Game -Parent) -Parent) -Parent) 'steamapps\workshop\content\624970'}
    # In the order the mod reads them: the first file of a name wins.
    $roots=@()
    foreach($item in '1325933293\VSR','3532748119','1329659846','2785557433','2785542655','2814914461','2049956570','3493379153','2467249743'){
        $folder=Join-Path $Workshop $item
        if(Test-Path -LiteralPath $folder){$roots+=$folder}
    }
    $resources=Join-Path $Game 'bz2r_res'
    if(Test-Path -LiteralPath $resources){$roots+=$resources}
    # The owner's reports: ISDF Constructor (SRC-733), Scion craft (SRC-734).
    $models='ivcons_skel,fvtank_skel,fvscout_skel,fvconst_skel'
    foreach($flags in '/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG'){
        $exe=Join-Path $work 'mesh_skin.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/mesh_skin.obj`" `"$PSScriptRoot/tests/MeshSkinTests.cpp`" || exit /b 1`r`n")
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'MeshSkin fixture compile failed'}
        if($roots.Count){& $exe ($roots -join ';') $models}else{& $exe}
        if($LASTEXITCODE){throw 'MeshSkin fixture failed'}
    }
    if(-not $roots.Count){Write-Output 'NOT RUN: installed meshes (game absent)'}
}finally{
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-mesh-skin-*'){throw 'Unexpected MeshSkin fixture cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
