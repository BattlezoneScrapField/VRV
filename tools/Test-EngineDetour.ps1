<# Execute the production Satellite RTS detours against synthetic x86 pages.
   T-1108: the fixture also injects refused page unlocks, flushes and protection
   returns on the PAGE_EXECUTE_READ site pages, at install and at removal.
   -Preimage <header> builds it against an older implementation and passes only
   if that implementation FAILS both ways (the T-1107 code takes RWX for the
   original protection after a refused restore, forgets the site and frees the
   trampoline). #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$Preimage,[string[]]$FixtureDefine)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-engine-detour-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared'
    $fixture=Join-Path $PSScriptRoot 'tests/EngineDetourTests.cpp'
    $includes="/I`"$shared`"";$define=''
    if($Preimage) {
        # The fixture includes "EngineDetour.h" from its own folder first, so
        # both are copied next to each other.
        $pre=Join-Path $work 'pre'
        New-Item -ItemType Directory -Path $pre | Out-Null
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $Preimage).Path -Destination (Join-Path $pre 'EngineDetour.h')
        Copy-Item -LiteralPath $fixture -Destination (Join-Path $pre 'EngineDetourTests.cpp')
        $fixture=Join-Path $pre 'EngineDetourTests.cpp'
        $includes="/I`"$pre`" /I`"$shared`"";$define='/D VRV_DETOUR_PREIMAGE'
    }
    foreach($name in $FixtureDefine) {if($name -notmatch '^[A-Z0-9_]+$') {throw "Unexpected define: $name"};$define+=" /D $name"}
    $exe=Join-Path $work 'detour.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $define $includes /Fe:`"$exe`" /Fo:`"$work/detour.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Satellite detour fixture did not compile.'}
        & $exe
        if($Preimage) {
            if(-not $LASTEXITCODE) {throw "The fault oracle passed the preimage implementation ($flags): it no longer detects its transaction defects."}
            Write-Output "PASS: the fault oracle rejects the preimage implementation ($flags)."
            continue
        }
        if($LASTEXITCODE) {throw "Satellite detour fixture failed ($flags)."}
    }
    if($Preimage) {$global:LASTEXITCODE=0}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-engine-detour-*') {throw 'Unexpected detour fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
