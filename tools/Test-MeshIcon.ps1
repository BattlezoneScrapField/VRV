<# T-647: the baked mesh reader and the picture drawn from it (MeshIconTests.cpp),
   in debug and the release flags; when the game and packs are installed, every
   mesh they hold must read or be refused and every building without an icon of
   its own must make a picture. #>
[CmdletBinding()]
param(
    [string]$Game=$(if(Test-Path -LiteralPath 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R'){'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R'}elseif($env:BZCC_DIR){$env:BZCC_DIR}else{'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R'}),
    [string]$Workshop=$(if(Test-Path -LiteralPath 'V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970'){'V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970'}else{''}),
    # A folder for the buildings' pictures, to look at.
    [string]$Sheet=''
)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-mesh-icon-'+[guid]::NewGuid().ToString('N'))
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
    # The meshes of the 90 reachable kinds with no icon in the registry, a unitIcon or a pack's
    # icon_<baseName> (T-647 scout, .saipen/evidence/T-647/resolve_all.py).
    $buildings='cbagen00,cbarmo00,cbcom00,cbfact03,cbgtow01,cbjam01,cbpgen00,cbrecy02,cbsbay00a,cbtcen00,ebarmo00,ebcbun00,ebfact00,ebfact02,ebfact03,ebgt2g00,ebgt4g00,ebpgen00,ebrecy00,ebsbay00,ebtcen00,ebtrain00,fbantm00,fbdowe00,fbforg00,fbjamm00,fbkiln00,fblung00,fbover00,fbrecy00,fbstro00,fvrbombvsr00,ibarmo00,ibbomb00,ibcbun00,ibfact00,ibpgen00,ibrecy00,ibsbay00,ibtcen00,ibtrain00,ivrbombvsr00'
    foreach($flags in '/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG'){
        $exe=Join-Path $work 'mesh_icon.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/mesh_icon.obj`" `"$PSScriptRoot/tests/MeshIconTests.cpp`" || exit /b 1`r`n")
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'MeshIcon fixture compile failed'}
        if($Sheet){$env:VRV_MESH_SHEET=$Sheet}
        # The sweep once, on the release build: it reads every mesh there is.
        if($roots.Count -and $flags -like '/O2*'){& $exe ($roots -join ';') $buildings}else{& $exe}
        Remove-Item Env:VRV_MESH_SHEET -ErrorAction SilentlyContinue
        if($LASTEXITCODE){throw 'MeshIcon fixture failed'}
    }
    if(-not $roots.Count){Write-Output 'NOT RUN: installed meshes (game absent)'}
}finally{
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-mesh-icon-*'){throw 'Unexpected MeshIcon fixture cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
