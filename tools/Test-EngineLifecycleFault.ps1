<# Execute EngineEvents EventHook and VideoEditing Gate against synthetic x86
   sites with refused VirtualProtect/FlushInstructionCache calls (VRV-804).
   -Preimage requires both older headers and passes only if that implementation
   FAILS both ways (it frees its trampolines and forgets a refused debt). #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$EventsPreimage,[string]$VideoPreimage,[string[]]$FixtureDefine)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-lifecycle-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared'
    $includes="/I`"$shared`"";$define=''
    if($EventsPreimage -or $VideoPreimage) {
        if(-not($EventsPreimage -and $VideoPreimage)) {throw 'Preimage needs both -EventsPreimage and -VideoPreimage.'}
        $pre=Join-Path $work 'pre'
        New-Item -ItemType Directory -Path $pre | Out-Null
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $EventsPreimage).Path -Destination (Join-Path $pre 'EngineEvents.h')
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $VideoPreimage).Path -Destination (Join-Path $pre 'EngineVideoEditing.h')
        $includes="/I`"$pre`" /I`"$shared`"";$define='/D VRV_LIFECYCLE_PREIMAGE'
    }
    foreach($name in $FixtureDefine) {if($name -notmatch '^[A-Z0-9_]+$') {throw "Unexpected define: $name"};$define+=" /D $name"}
    $fixture=Join-Path $PSScriptRoot 'tests/EngineLifecycleFaultTests.cpp'
    $exe=Join-Path $work 'lifecycle.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "Engine lifecycle: $flags"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $define $includes /Fe:`"$exe`" /Fo:`"$work/lifecycle.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Engine lifecycle fixture did not compile.'}
        & $exe
        if($EventsPreimage) {
            if(-not $LASTEXITCODE) {throw "The lifecycle oracle passed the preimage headers ($flags): it no longer detects the freed trampoline/debt defects."}
            Write-Output "PASS: the lifecycle oracle rejects the preimage headers ($flags)."
            continue
        }
        if($LASTEXITCODE) {throw "Engine lifecycle fixture failed ($flags)."}
    }
    if($EventsPreimage) {$global:LASTEXITCODE=0}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-lifecycle-*') {throw 'Unexpected lifecycle fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
