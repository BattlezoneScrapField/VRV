<# Shipbits bounce (src/shared/EngineChunkBounce.h, T-858): the engine's real
Chunk contact block runs with real x86 register/FP state, before, with and
after the hook; then the wiring in DllBase.cpp.
T-1107: the fixture also injects refused page unlocks, flushes and protection
returns on the PAGE_EXECUTE_READ entry page, at install and at removal.
-Preimage <header> builds it against an older EngineChunkBounce.h and passes
only if that header FAILS both ways (the T-1106 header takes RWX for the
original protection after a refused restore and forgets the site). #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$Preimage)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-engine-chunk-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=if(Test-Path -LiteralPath $vswhere) {& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath}
        $vcvars=if($vs) {Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'} else {'S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat'}
    }
    $fixture=Join-Path $PSScriptRoot 'tests/EngineChunkBounceTests.cpp';$shared=Join-Path $repo 'src/shared'
    $includes="/I`"$shared`"";$define=''
    if($Preimage) {
        # The fixture and ChunkBounceProfile.h include "EngineChunkBounce.h"
        # from their own folder first, so all three are copied together.
        $pre=Join-Path $work 'pre'
        New-Item -ItemType Directory -Path $pre | Out-Null
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $Preimage).Path -Destination (Join-Path $pre 'EngineChunkBounce.h')
        Copy-Item -LiteralPath $fixture -Destination (Join-Path $pre 'EngineChunkBounceTests.cpp')
        Copy-Item -LiteralPath (Join-Path $shared 'ChunkBounceProfile.h') -Destination (Join-Path $pre 'ChunkBounceProfile.h')
        $fixture=Join-Path $pre 'EngineChunkBounceTests.cpp'
        $includes="/I`"$pre`" /I`"$shared`"";$define='/D VRV_CHUNK_PREIMAGE'
    }
    $output=Join-Path $work 'profile'
    New-Item -ItemType Directory -Path $output | Out-Null
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'chunk.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $define $includes /Fe:`"$exe`" /Fo:`"$work\chunk.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Native chunk bounce fixture did not compile.'}
        & $exe $output
        if($Preimage) {
            if(-not $LASTEXITCODE) {throw "The fault oracle passed the preimage header ($flags): it no longer detects that header's transaction defects."}
            Write-Output "PASS: the fault oracle rejects the preimage header ($flags)."
            continue
        }
        if($LASTEXITCODE) {throw "Native chunk bounce fixture failed ($flags)."}
    }
    if($Preimage) {
        # The preimage failing is this run's success; the wiring is not its subject.
        $global:LASTEXITCODE=0
        return
    }
    # The mission installs it at both starts (new and loaded) and removes it at its end.
    $base=([IO.File]::ReadAllLines((Join-Path $repo 'src/shared/DllBase.cpp')) | ForEach-Object { ($_ -split '//',2)[0] }) -join "`n"
    if($base -notmatch '#include "EngineChunkBounce\.h"') {throw 'DllBase.cpp does not include EngineChunkBounce.h.'}
    if($base -notmatch '#include "ChunkBounceProfile\.h"') {throw 'DllBase.cpp does not include ChunkBounceProfile.h.'}
    if($base -notmatch 'nativeChunkBounce\.StartMission\(GetModuleHandleW\(nullptr\),vrv::physics::BounceChunk,settings\)') {throw 'PrepareChunkBounce must refresh the bounce rule and counts with the profile settings at each mission boundary.'}
    if($base -notmatch 'IsNetworkOn\(\)\?vrv::physics::Settings\{\}:vrv::physics::ReadProfile\(\)') {throw 'A networked game must keep the fixed bounce; the player''s settings come from VRV-prefs.txt.'}
    if(([regex]::Matches($base,'PrepareClassicWreckCrash\(\);\s*PrepareChunkBounce\(\);')).Count -ne 2) {throw 'InitialSetup and Load must both install the chunk bounce.'}
    if($base -notmatch 'nativeChunkBounce\.Remove\(\)') {throw 'PostRun must remove the chunk bounce.'}
    # T-859: the page's lines (GamePrefs.h) and the profile reader agree.
    $prefs=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/GamePrefs.h'))
    if($prefs -notmatch '\{ "Debris bounce %", "chunk\.bounce", kNUMBER, kLIVE, 10,' -or
       $prefs -notmatch '\{ "Debris bounces", "chunk\.bounces", kNUMBER, kLIVE, 10,') {throw 'GamePrefs.h must carry both debris bounce lines on the Bulletholes page.'}
    $reader=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/ChunkBounceProfile.h'))
    if($reader -notmatch 'LineOf\("chunk\.bounce"\)' -or $reader -notmatch 'LineOf\("chunk\.bounces"\)' -or
       $reader -notmatch 'L"VRV-prefs\.txt"') {throw 'ChunkBounceProfile.h must read chunk.bounce and chunk.bounces from VRV-prefs.txt.'}
    $prefsHost=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/GamePrefsHost.cpp'))
    if($prefsHost -notmatch 'strncmp\(l\.key,"chunk\.",6\)') {throw 'The panel must say when the debris bounce takes effect.'}
    Write-Host 'PASS: native chunk bounce fixture and wiring.'
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-engine-chunk-*') {throw 'Unsafe chunk bounce fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
