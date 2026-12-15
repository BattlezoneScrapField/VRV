<# Execute the production x86 text/trigger filters against a relocated synthetic PE.
   T-1108: the fixture also injects refused page unlocks, flushes and protection
   returns on the PAGE_EXECUTE_READ site page, at install and at removal.
   -Preimage <header> builds it against an older EngineMessages.h and passes only
   if that header FAILS both ways (the T-1107 header takes RWX for the original
   protection after a refused restore, forgets the site and frees the
   trampoline). #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$WorldSource,[string]$Preimage,[string[]]$FixtureDefine)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-engine-messages-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared'
    $worldPath=if($WorldSource) {(Resolve-Path -LiteralPath $WorldSource).Path} else {Join-Path $shared 'WorldRules.cpp'}
    $world=[IO.File]::ReadAllText($worldPath)
    $comms=[regex]::Match($world,'(?s)void WorldRules::UpdateComms\(.*?\n\}').Value
    if(-not $comms) {throw 'Production satellite audio method missing.'}
    [IO.File]::WriteAllText((Join-Path $work 'world_betty_impl.inc'),$comms,[Text.UTF8Encoding]::new($false))
    $fixture=Join-Path $PSScriptRoot 'tests/EngineMessagesTests.cpp'
    $includes="/I`"$shared`" /I`"$work`"";$define=''
    if($Preimage) {
        # The fixture includes "EngineMessages.h" from its own folder first, so
        # both are copied next to each other.
        $pre=Join-Path $work 'pre'
        New-Item -ItemType Directory -Path $pre | Out-Null
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $Preimage).Path -Destination (Join-Path $pre 'EngineMessages.h')
        Copy-Item -LiteralPath $fixture -Destination (Join-Path $pre 'EngineMessagesTests.cpp')
        $fixture=Join-Path $pre 'EngineMessagesTests.cpp'
        $includes="/I`"$pre`" /I`"$shared`" /I`"$work`"";$define='/D VRV_MESSAGES_PREIMAGE'
    }
    foreach($name in $FixtureDefine) {if($name -notmatch '^[A-Z0-9_]+$') {throw "Unexpected define: $name"};$define+=" /D $name"}
    $exe=Join-Path $work 'messages.exe'; $runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $define $includes /Fe:`"$exe`" /Fo:`"$work\messages.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Engine text filter fixture did not compile.'}
        & $exe
        if($Preimage) {
            if(-not $LASTEXITCODE) {throw "The fault oracle passed the preimage header ($flags): it no longer detects that header's transaction defects."}
            Write-Output "PASS: the fault oracle rejects the preimage header ($flags)."
            continue
        }
        if($LASTEXITCODE) {throw "Engine text filter fixture failed ($flags)."}
    }
    if($Preimage) {$global:LASTEXITCODE=0}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-engine-messages-*') {throw 'Unexpected engine filter fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
