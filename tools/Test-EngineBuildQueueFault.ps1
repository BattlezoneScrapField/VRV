<# Execute the native production-queue guard and inject refused page unlocks,
   flushes and protection returns on its PAGE_EXECUTE_READ site page, at
   install and at removal, transient and persistent.
   T-1108: -Preimage <header> builds the same fixture against an older
   EngineBuildQueue.h and passes only if that header FAILS both ways (the
   T-1107 header takes RWX for the original protection after a refused
   restore, forgets the sites after a failed removal and frees the bridges). #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$Preimage)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-build-queue-fault-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=if(Test-Path -LiteralPath $vswhere) {& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath}
        $vcvars=if($vs) {Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'} else {'S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat'}
    }
    $exe=Join-Path $work 'queue-fault.exe';$runner=Join-Path $work 'build.cmd'
    $fixture=Join-Path $PSScriptRoot 'tests/EngineBuildQueueFaultTests.cpp';$shared=Join-Path $repo 'src/shared'
    $includes="/I`"$shared`"";$define=''
    if($Preimage) {
        # The fixture includes "EngineBuildQueue.h" from its own folder first,
        # so the header under test is copied next to it.
        $pre=Join-Path $work 'pre'
        New-Item -ItemType Directory -Path $pre | Out-Null
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $Preimage).Path -Destination (Join-Path $pre 'EngineBuildQueue.h')
        Copy-Item -LiteralPath $fixture -Destination (Join-Path $pre 'EngineBuildQueueFaultTests.cpp')
        $fixture=Join-Path $pre 'EngineBuildQueueFaultTests.cpp'
        $includes="/I`"$pre`" /I`"$shared`"";$define='/D VRV_BUILDQUEUE_PREIMAGE'
    }
    foreach($optimization in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "Native production queue faults: $optimization"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $optimization $define $includes /Fe:`"$exe`" /Fo:`"$work\queue-fault.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Production queue fault fixture did not compile.'}
        & $exe
        if($Preimage) {
            if(-not $LASTEXITCODE) {throw "The fault oracle passed the preimage header ($optimization): it no longer detects that header's transaction defects."}
            Write-Output "PASS: the fault oracle rejects the preimage header ($optimization)."
            continue
        }
        if($LASTEXITCODE) {throw "Production queue fault fixture failed ($optimization)."}
    }
    # The preimage failing is this run's success.
    if($Preimage) {$global:LASTEXITCODE=0}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-build-queue-fault-*') {throw 'Unexpected production queue fault cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
