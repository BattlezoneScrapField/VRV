<# Isolated failure handling for the EngineApi recycler can-select vtable slot
   (VRV-803): extracts LockVtableSlot, PatchRecyclerCanSelect and
   RestoreRecyclerCanSelect from the production EngineApi.cpp and compiles them
   with a VirtualProtect fault injector against a synthetic heap vtable. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$ApiSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-api-vtable-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $apiPath=if($ApiSource) {(Resolve-Path -LiteralPath $ApiSource).Path} else {Join-Path $repo 'src/shared/EngineApi.cpp'}
    $source=[IO.File]::ReadAllText($apiPath)
    $implementation=foreach($name in @('LockVtableSlot','PatchRecyclerCanSelect','RestoreRecyclerCanSelect')) {
        $match=[regex]::Match($source,'(?s)(?:static bool|void|bool) '+$name+'\([^\r\n]*?\)\s*\{.*?\n\}')
        if(-not $match.Success) {throw "Production recycler function missing: $name"}
        $match.Value
    }
    [IO.File]::WriteAllText((Join-Path $work 'vtable_impl.inc'),($implementation -join "`n"),[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/EngineApiVtableFaultTests.cpp'
    $exe=Join-Path $work 'vtable.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "EngineApi recycler vtable: $flags"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\vtable.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'EngineApi vtable fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw "EngineApi vtable fixture failed ($flags)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-api-vtable-*') {throw 'Unexpected vtable fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
