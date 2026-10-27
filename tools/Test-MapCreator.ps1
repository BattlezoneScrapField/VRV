<# Execute Map Creator's new map (src/shared/MapCreator.h) without the game,
in the debug and the release build: the names, the map's string records, the
terrain settings and the menu's opening of the map. Every map it makes (one
per craft) must read back through tools/bzn_compat.py as one 2.0.185 craft.
With the game installed, every world the page offers must be a .trn the game
has. #>
[CmdletBinding()]
param([string]$Game = 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R')
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-map-creator-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared'
    $blank=Join-Path $repo 'mod/Data/Templates/vrv_new_blank.bzn'
    $blankTer=[IO.Path]::ChangeExtension($blank,'.ter'); $blankSky=[IO.Path]::ChangeExtension($blank,'.sky')
    $res=Join-Path $Game 'bz2r_res'
    $world=Join-Path $work 'world.trn'
    $stock=if(Test-Path -LiteralPath $res) { Get-ChildItem -LiteralPath $res -Recurse -Filter 'bane.trn' | Select-Object -First 1 }
    if($stock) { Copy-Item -LiteralPath $stock.FullName -Destination $world }
    else { [IO.File]::WriteAllText($world,"[Size]`r`nMetersPerGrid = 8.0`r`nWidth = 4096.0`r`nTile = 1`r`n`r`n[Texture]`r`nTileTexture1 = `"bane.tga`"`r`n",[Text.Encoding]::ASCII) }
    # The page's worlds, the game's own files, for the 16 tile slots (T-451).
    $worlds=Join-Path $work 'worlds'; New-Item -ItemType Directory -Path $worlds | Out-Null
    $worldArgs=@()
    if(Test-Path -LiteralPath $res) {
        $header=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/MapCreator.h'))
        foreach($m in [regex]::Matches([regex]::Match($header,'kWORLDS\[\] = \{(.*?)\};','Singleline').Groups[1].Value,'"([a-z0-9_.-]+\.trn)"')) {
            $own=Get-ChildItem -LiteralPath $res -Recurse -Filter $m.Groups[1].Value | Select-Object -First 1
            if($own) { Copy-Item -LiteralPath $own.FullName -Destination (Join-Path $worlds $m.Groups[1].Value) }
        }
        $worldArgs=@($worlds)
    }
    $fixture=Join-Path $PSScriptRoot 'tests/MapCreatorTests.cpp'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'mapcreator.exe';$runner=Join-Path $work 'build.cmd';$maps=Join-Path $work 'maps'
        if(Test-Path -LiteralPath $maps) {Remove-Item -LiteralPath $maps -Recurse -Force}
        New-Item -ItemType Directory -Path $maps | Out-Null
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/mapcreator.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if($LASTEXITCODE) {throw 'Map Creator fixture did not compile.'}
        & $exe $blank $world $maps $blankTer $blankSky @worldArgs 2>&1 | Out-Host
        if($LASTEXITCODE) {throw 'Map Creator fixture failed.'}
    }
    # The maps as the game's 2.0.185 loader takes them: one craft each.
    $made=@(Get-ChildItem -LiteralPath (Join-Path $work 'maps') -Filter '*.bzn')
    if($made.Count -ne 5) {throw "Expected one map per craft, found $($made.Count)."}
    foreach($map in $made) {
        $shape=(& python -I (Join-Path $PSScriptRoot 'bzn_compat.py') inspect $map.FullName) | ConvertFrom-Json
        if($LASTEXITCODE -or $shape.version -ne 1196 -or $shape.objects -ne 1 -or $shape.crafts -ne 1 -or $shape.schema -ne '185') {throw "$($map.Name) does not read back as one 2.0.185 craft."}
    }
    Write-Host "PASS: $($made.Count) new maps read back as one 2.0.185 craft each."
    if(Test-Path -LiteralPath $res) {
        $header=[IO.File]::ReadAllText((Join-Path $shared 'MapCreator.h'))
        $sources=@([regex]::Matches([regex]::Match($header,'kWORLDS\[\] = \{(.*?)\};','Singleline').Groups[1].Value,'"([a-z0-9_.-]+\.trn)"') | ForEach-Object { $_.Groups[1].Value })
        $installed=@{}; Get-ChildItem -LiteralPath $res -Recurse -Filter '*.trn' | ForEach-Object { $installed[$_.Name.ToLowerInvariant()]=$true }
        $missing=@($sources | Where-Object { -not $installed.ContainsKey($_) })
        if($missing.Count -or $sources.Count -ne 8) {throw "Worlds the game lacks: $($missing -join ', ')"}
        Write-Host "PASS: the $($sources.Count) worlds are the game's own .trn files."
        # Every fill texture (T-451) is one of the game's own world textures.
        $fills=@([regex]::Matches([regex]::Match($header,'kWORLDS\[\] = \{(.*?)\};','Singleline').Groups[1].Value,'\.trn", "([a-z0-9_ ]+)"') | ForEach-Object { $_.Groups[1].Value -split ' ' })
        $textures=@{}; Get-ChildItem -LiteralPath (Join-Path $res 'baked\Worlds') -Recurse -Filter '*.dds' | ForEach-Object { $textures[$_.BaseName.ToLowerInvariant()]=$true }
        $absent=@($fills | Where-Object { -not $textures.ContainsKey($_) })
        if($absent.Count -or $fills.Count -lt 60) {throw "Fill textures the game lacks: $($absent -join ', ') ($($fills.Count) read)"}
        Write-Host "PASS: the $($fills.Count) fill textures are the game's own."
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-map-creator-*') {throw 'Unexpected fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
