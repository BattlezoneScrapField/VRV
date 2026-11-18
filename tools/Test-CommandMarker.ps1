<# Execute pixel geometry and the production x86 terrain-marker bridge. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$MarkerSource,[string]$CombatBatchSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-command-marker-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe=Join-Path $work 'marker.exe';$runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/CommandMarkerTests.cpp'
    if($MarkerSource){Copy-Item -LiteralPath $MarkerSource -Destination (Join-Path $work 'EngineCommandMarker.h')}
    if($CombatBatchSource){Copy-Item -LiteralPath $CombatBatchSource -Destination (Join-Path $work 'CombatBatch.h')}
    $overlay=[IO.File]::ReadAllText((Join-Path $shared 'SatelliteRtsHost.cpp'))
    $append=[regex]::Match($overlay,'(?ms)^void AppendTerrainQuad\(.*?^\}').Value
    if(-not $append){throw 'Production terrain overlay batching body missing.'}
    [IO.File]::WriteAllText((Join-Path $work 'TerrainQuadImpl.inc'),$append,[Text.UTF8Encoding]::new($false))
    foreach($optimization in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "Native command marker: $optimization"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $optimization /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\marker.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Command marker fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw "Command marker fixture failed ($optimization)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-command-marker-*') {throw 'Unexpected command marker cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
