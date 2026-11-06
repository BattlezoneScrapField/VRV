<# T-679: the LOD maker (MeshLodTests.cpp) in debug and the release flags: a
   written mesh is the engine's own layout, and when the game and packs are
   installed every mesh they hold reads or is refused, and every model big
   enough gets two coarser meshes that read back and stay inside it.
   -Out <folder> -Models a,b writes those models' levels (<model>_vl0/1/2.msh)
   there instead of the sweep, to look at in the game. #>
[CmdletBinding()]
param(
    [string]$Game=$(if($env:BZCC_DIR){$env:BZCC_DIR}else{'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R'}),
    [string]$Workshop='',
    [string]$Out='',
    [string]$Models=''
)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-mesh-lod-'+[guid]::NewGuid().ToString('N'))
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
    $third="$repo/third_party/meshoptimizer"
    foreach($flags in '/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG'){
        $exe=Join-Path $work 'mesh_lod.exe';$runner=Join-Path $work 'build.cmd'
        # meshoptimizer as its authors build it; VRV's own code at /W4 /WX.
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`n"+
            "cl /nologo /c /EHsc /W3 /std:c++17 $flags /Fo:`"$work/`" `"$third/simplifier.cpp`" `"$third/allocator.cpp`" || exit /b 1`r`n"+
            "cl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/`" `"$PSScriptRoot/tests/MeshLodTests.cpp`" `"$repo/src/shared/MeshLod.cpp`" `"$work/simplifier.obj`" `"$work/allocator.obj`" || exit /b 1`r`n")
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'MeshLod fixture compile failed'}
        $release=$flags -like '/O2*'
        if($Out -and $Models -and $release){
            New-Item -ItemType Directory -Force -Path $Out | Out-Null
            $env:VRV_LOD_OUT=$Out;$env:VRV_LOD_MODELS=$Models
        }
        # The sweep once, on the release build: it reads every mesh there is.
        try{if($roots.Count -and $release){& $exe ($roots -join ';')}else{& $exe}}
        finally{Remove-Item Env:VRV_LOD_OUT,Env:VRV_LOD_MODELS -ErrorAction SilentlyContinue}
        if($LASTEXITCODE){throw 'MeshLod fixture failed'}
    }
    if(-not $roots.Count){Write-Output 'NOT RUN: installed meshes (game absent)'}
}finally{
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-mesh-lod-*'){throw 'Unexpected MeshLod fixture cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
