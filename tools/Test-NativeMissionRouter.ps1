<# Execute the production router and StartKit reader against typed save records. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-native-router-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
function Method([string]$text,[int]$start) {
    $open=$text.IndexOf('{',$start);$depth=1;$end=$open+1
    while($end -lt $text.Length -and $depth) {if($text[$end] -eq '{'){$depth++};if($text[$end] -eq '}'){$depth--};$end++}
    if($depth) {throw 'Unclosed production method.'}
    return $text.Substring($start,$end-$start)
}
try {
    $shared=Join-Path $repo 'src/shared'
    Copy-Item -LiteralPath (Join-Path $shared 'NativeMissionRouter.h') -Destination $work
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'tests/RouterEngineShim.h') -Destination $work
    $base=[IO.File]::ReadAllText((Join-Path $shared 'DllBase.h')).Replace('#include <ScriptUtils.h>','#include "RouterEngineShim.h"')
    [IO.File]::WriteAllText((Join-Path $work 'DllBase.h'),$base,[Text.UTF8Encoding]::new($false))
    $code=[IO.File]::ReadAllText((Join-Path $shared 'DllBase.cpp'));$methods=''
    foreach($match in [regex]::Matches($code,'(?m)^(?:void|bool|EjectKillRetCodes|PreSnipeReturnCodes|PreGetInReturnCodes|PrePickupPowerupReturnCodes|const char \*)\s*DLLBase::[^\r\n]+')) {
        $methods+=(Method $code $match.Index)+"`r`n"
    }
    if(-not $methods.Contains('DLLBase::ChatMessageSent')) {throw 'Base callback extraction incomplete.'}
    [IO.File]::WriteAllText((Join-Path $work 'dll_base_impl.inc'),$methods,[Text.UTF8Encoding]::new($false))
    $exports=''
    foreach($match in [regex]::Matches($code,'(?m)^(?:void|PreSnipeReturnCodes|PreGetInReturnCodes|PrePickupPowerupReturnCodes) DLLAPI DLLBase\w+Callback\(')) {
        $exports+=(Method $code $match.Index).Replace('DLLAPI ','')+"`r`n"
    }
    $subscribe=$code.IndexOf('void SubscribeMissionCallbacks()')
    if($subscribe -lt 0) {throw 'Actual mission callback subscription helper missing.'}
    $exports+=(Method $code $subscribe)+"`r`n"
    foreach($signature in @('bool DLLAPI Load(bool misnSave)', 'EjectKillRetCodes DLLAPI ObjectKilled(int DeadObjectHandle,int KillersHandle)')) {
        $start=$code.IndexOf($signature)
        if($start -lt 0) {throw "Actual exported callback missing: $signature"}
        $exports+=(Method $code $start).Replace('DLLAPI ','')+"`r`n"
    }
    [IO.File]::WriteAllText((Join-Path $work 'dll_exports.inc'),$exports,[Text.UTF8Encoding]::new($false))
    $kit=[IO.File]::ReadAllText((Join-Path $shared 'StartKit.cpp'))
    $start=$kit.IndexOf('void Load(bool MissionSave, const int *PrefetchedCount)')
    if($start -lt 0) {throw 'Actual prefetched StartKit reader missing.'}
    [IO.File]::WriteAllText((Join-Path $work 'start_kit_load.inc'),(Method $kit $start),[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe=Join-Path $work 'router.exe';$runner=Join-Path $work 'build.cmd';$fixture=Join-Path $PSScriptRoot 'tests/NativeMissionRouterTests.cpp'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\router.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Native router fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Native router fixture failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-native-router-*') {throw 'Unexpected native router cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
