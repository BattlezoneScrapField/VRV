<# Execute the production x86 physics field against a relocated synthetic PE. #>
[CmdletBinding()]
param([string]$SourceRoot, [string]$OrdersSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-engine-physics-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $source=[IO.File]::ReadAllText($(if($OrdersSource) {(Resolve-Path -LiteralPath $OrdersSource).Path} else {Join-Path $repo 'src/shared/UnitOrders.cpp'}))
    $jetCraft=[regex]::Match($source,'(?s)static bool JetCraft\(.*?\n\}').Value
    if(-not $jetCraft) {throw 'Production Jet eligibility method missing.'}
    $nativeInput=$jetCraft+"`n"+([regex]::Match($source,'(?s)static bool NativeJetName\(.*?\n\}').Value)+"`n"+
        ([regex]::Match($source,'(?s)static bool JetControl\(.*?\n\}').Value.Replace('static bool JetControl','[[maybe_unused]] static bool JetControl'))+"`n"+
        ([regex]::Match($source,'(?s)static void NativeJetInputForImage\(.*?\n\}').Value)+"`n"+([regex]::Match($source,'(?s)static void NativeJetPhysicsForImage\(.*?\n\}').Value)+"`n"+([regex]::Match($source,'(?s)static void NativeJetCopy\(.*?\n\}').Value)
    [IO.File]::WriteAllText((Join-Path $work 'native_input.inc'),$nativeInput,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe=Join-Path $work 'messages.exe'; $runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared'; $fixture=Join-Path $PSScriptRoot 'tests/EnginePhysicsTests.cpp'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\messages.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Engine physics field fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Engine physics field fixture failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-engine-physics-*') {throw 'Unexpected engine filter fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
