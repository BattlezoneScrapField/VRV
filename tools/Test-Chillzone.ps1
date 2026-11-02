<# Execute Chillzone (src/shared/Chillzone.h, T-493) without the game, in the
debug and the release build: the map's .inf, the craft of each race, the
teams' places, the recipe and the kinds it makes. With the game and VSR
installed, every kind of the recipe must be made from the installed files
as the startup makes them (stock, then VSR's asset pack, then VSR).
tools/chillzone_bzn.py runs on a stand-in map (tests/test_chillzone_bzn.py);
the owner's map, when present (vac34_maps\Chillzone), must take tools/chillzone_bzn.py:
every spawner renamed, VRV's mission DLL, one 2.0.185 map. #>
[CmdletBinding()]
param([string]$Game = 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R',
    [string]$Workshop = 'V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970')
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-chillzone-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared'
    $inf=Join-Path $repo 'chillzone/Chillzone_1.inf'
    $recipe=Join-Path $repo 'mod/Data/Chillzone/vrv_chillzone.txt'
    if(-not (Test-Path -LiteralPath $recipe)) {throw 'No recipe: run tools\New-Chillzone.ps1 first.'}
    # The installed ODFs by name, the later folder winning as VSR's mounts do.
    $listArgs=@()
    $folders=@((Join-Path $Game 'bz2r_res'),(Join-Path $Workshop '3532748119'),(Join-Path $Workshop '1325933293'))
    if(@($folders | Where-Object { -not (Test-Path -LiteralPath $_) }).Count -eq 0) {
        $installed=@{}
        foreach($folder in $folders) { Get-ChildItem -LiteralPath $folder -Recurse -Filter '*.odf' | ForEach-Object { $installed[$_.Name.ToLowerInvariant()]=$_.FullName } }
        $list=Join-Path $work 'installed.list'
        [IO.File]::WriteAllLines($list,[string[]]@($installed.Keys | Sort-Object | ForEach-Object { "$_|$($installed[$_])" }),[Text.Encoding]::UTF8)
        $listArgs=@($list)
    } else { Write-Host 'SKIP: the game or VSR is not installed; the kinds are checked on a fake set only.' }
    $fixture=Join-Path $PSScriptRoot 'tests/ChillzoneTests.cpp'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'chillzone.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/chillzone.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if($LASTEXITCODE) {throw 'Chillzone fixture did not compile.'}
        & $exe $inf $recipe @listArgs 2>&1 | Out-Host
        if($LASTEXITCODE) {throw 'Chillzone fixture failed.'}
    }
    & python -m unittest discover -s (Join-Path $PSScriptRoot 'tests') -p test_chillzone_bzn.py
    if($LASTEXITCODE) {throw 'Chillzone map tests failed.'}
    # The map itself, as the Workshop item takes it.
    $map=Join-Path (Split-Path $repo -Parent) 'vac34_maps/Chillzone/Chillzone_1.bzn'
    if(Test-Path -LiteralPath $map) {
        $out=Join-Path $work 'map'
        $summary=(& python -I (Join-Path $PSScriptRoot 'chillzone_bzn.py') $map --output-dir $out) | ConvertFrom-Json
        if($LASTEXITCODE) {throw 'chillzone_bzn.py failed.'}
        $shape=(& python -I (Join-Path $PSScriptRoot 'bzn_compat.py') inspect (Join-Path $out 'Chillzone_1.bzn')) | ConvertFrom-Json
        if($LASTEXITCODE -or $shape.schema -ne '185' -or $shape.objects -ne 877 -or $summary.spawners -ne 394) {throw 'Chillzone does not read back as the owner''s 2.0.185 map.'}
        $bytes=[IO.File]::ReadAllBytes((Join-Path $out 'Chillzone_1.bzn'))
        $text=[Text.Encoding]::GetEncoding(28591).GetString($bytes)
        if($text.Contains('Empty.dll') -or -not $text.Contains('strategy02.dll')) {throw 'Chillzone does not name VRV''s mission DLL.'}
        if([regex]::Matches($text,"\x02\x01\x00\x05\x02\x05\x00spawn").Count) {throw 'A spawner of the game''s kind is left.'}
        Write-Host "PASS: Chillzone's map: $($shape.objects) objects, $($summary.spawners) spawners of the owner's, schema $($shape.schema)."
    } else { Write-Host 'SKIP: vac34_maps\Chillzone is not here.' }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-chillzone-*') {throw 'Unexpected fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
