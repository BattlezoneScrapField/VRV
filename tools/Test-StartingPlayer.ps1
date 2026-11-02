<# Execute the actual IA starting-player ODF selection for Commander maps. #>
[CmdletBinding()]
param([string]$MissionSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
if(-not $MissionSource) {$MissionSource=Join-Path $repo 'src/instant/InstantMission.cpp'}
$text=[IO.File]::ReadAllText($MissionSource)
$start=$text.IndexOf('char NewPlayerODF[64];')
$end=$text.IndexOf('VrvLog("Human ship',$start)
if($start -lt 0 -or $end -le $start) {throw 'Production starting-player selection not found.'}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-starting-player-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    [IO.File]::WriteAllText((Join-Path $work 'starting_player_impl.inc'),$text.Substring($start,$end-$start),[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture=Join-Path $PSScriptRoot 'tests/StartingPlayerTests.cpp'
    $exe=Join-Path $work 'starting.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /Fe:`"$exe`" /Fo:`"$work/start.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Starting-player fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw 'Starting-player fixture failed.'}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-starting-player-*') {throw 'Unexpected starting-player cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
