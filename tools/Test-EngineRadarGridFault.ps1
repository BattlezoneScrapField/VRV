<# Execute the production radar-grid adapter against a synthetic digest-verified
   public185 grid, then inject refused page unlocks, flushes and protection
   returns on its PAGE_EXECUTE_READ call-site page at install and at removal.
   The fixture also proves a failed removal keeps the private render copies the
   patched call still reaches. -Preimage <header> builds against an older
   EngineRadarGrid.h and passes only if that header FAILS both ways (the T-1107
   header takes RWX for the original protection after a refused restore). #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$Preimage,[string[]]$FixtureDefine)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-radar-fault-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars -or -not(Test-Path -LiteralPath $vcvars)) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=if(Test-Path -LiteralPath $vswhere) {& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath}
        $vcvars=if($vs) {Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'} elseif(Test-Path -LiteralPath 'S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat') {'S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat'} else {''}
    }
    if(-not $vcvars -or -not(Test-Path -LiteralPath $vcvars)) {throw 'MSVC Build Tools are required (set VCVARS or install the x86 tools).'}
    $fixture=Join-Path $PSScriptRoot 'tests/EngineRadarGridFaultTests.cpp'
    $shared=Join-Path $repo 'src/shared'
    $includes="/I`"$shared`"";$define=''
    if($Preimage) {
        # The fixture includes "EngineRadarGrid.h" from its own folder first.
        $pre=Join-Path $work 'pre'
        New-Item -ItemType Directory -Path $pre | Out-Null
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $Preimage).Path -Destination (Join-Path $pre 'EngineRadarGrid.h')
        Copy-Item -LiteralPath $fixture -Destination (Join-Path $pre 'EngineRadarGridFaultTests.cpp')
        $fixture=Join-Path $pre 'EngineRadarGridFaultTests.cpp'
        $includes="/I`"$pre`" /I`"$shared`"";$define='/D VRV_RADARGRID_PREIMAGE'
    }
    foreach($name in $FixtureDefine) {if($name -notmatch '^[A-Z0-9_]+$') {throw "Unexpected define: $name"};$define+=" /D $name"}
    $exe=Join-Path $work 'radar-fault.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "Radar grid fault: $flags"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $define $includes /Fe:`"$exe`" /Fo:`"$work/radar-fault.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Radar grid fault fixture did not compile.'}
        & $exe
        if($Preimage) {
            if(-not $LASTEXITCODE) {throw "The fault oracle passed the preimage header ($flags): it no longer detects that header's transaction defects."}
            Write-Output "PASS: the fault oracle rejects the preimage header ($flags)."
            continue
        }
        if($LASTEXITCODE) {throw "Radar grid fault fixture failed ($flags)."}
    }
    if($Preimage) {$global:LASTEXITCODE=0}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-radar-fault-*') {throw 'Unexpected radar fault fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
