<# Wave F (T-541, SRC-470): measured pilot FPS response.
   Executes the production EnginePilotSteer bridge and the captured public185
   yaw lane, then asserts the measured before/after angular response, turn
   rate, first-frame latency, mouse-cadence (frame-rate) independence and
   firing-alignment bounds in both Debug (/Od) and Release (/O2). #>
[CmdletBinding()]
param([switch]$Embedded)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-pilot-fps-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
function Value([string]$Text,[string]$Name) {
    $match=[regex]::Match($Text,"$([regex]::Escape($Name))=(?<v>[-+0-9.eE]+)")
    if(-not $match.Success) { throw "Missing measurement '$Name'." }
    return [double]$match.Groups['v'].Value
}
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $capture=Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
    if($Embedded -or -not (Test-Path -LiteralPath $capture)) {$capture='embedded'}
    if($capture -ne 'embedded') {
        $captureStream=[IO.File]::OpenRead($capture)
        $captureHasher=[Security.Cryptography.SHA256]::Create()
        try {$captureHash=[BitConverter]::ToString($captureHasher.ComputeHash($captureStream)).Replace('-','')}
        finally {$captureHasher.Dispose();$captureStream.Dispose()}
        if($captureHash -ne 'B3F07E6CA3D6A53F2DCDB2B2B2D9875D75CC3C30E25A36E921E78D23D06EE2C7') {
            throw 'Unexpected public185 capture identity.'
        }
    }
    $summary=@()
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'pilotfps.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/pilotfps.obj`" `"$PSScriptRoot/tests/EnginePilotSteerTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw "Pilot FPS fixture compile failed ($flags)."}
        $redOutput=& $exe $capture red 2>&1
        if($LASTEXITCODE -ne 1 -or ($redOutput -join "`n") -notmatch 'FAIL: fast flick passes original turn cap at unchanged gain'){
            throw "Native preimage must fail the unchanged flick oracle ($flags)."
        }
        Write-Host "Preimage control rejected by the same flick oracle ($flags)."
        $output=& $exe $capture measure 2>&1
        if($LASTEXITCODE){throw "Pilot FPS measurement run failed ($flags)."}
        $text=$output -join "`n"
        $output | Where-Object {$_ -like 'MEASURE:*'} | ForEach-Object {Write-Host $_}
        $before=Value $text 'angular_response_before_deg_s'
        $after=Value $text 'angular_response_after_deg_s'
        $gain=Value $text 'angular_response_gain'
        $latency=Value $text 'latency_frames'
        $jitter=Value $text 'jitter'
        $first=Value $text 'first_frame_gain'
        $sites=Value $text 'patched_sites'
        $bytes=Value $text 'patched_bytes'
        $unexpected=Value $text 'unexpected_bytes'
        $lattice=Value $text 'aim_lattice_error'
        $wire=Value $text 'aim_wire_error_units'
        $carry=Value $text 'aim_carry_residual'
        $spread=Value $text 'cadence_spread'
        if($gain -lt 7.9 -or $gain -gt 8.1) { throw "Angular response gain $gain is not the declared 8x headroom ($flags)." }
        if($after -le $before) { throw "Angular response did not improve ($before -> $after deg/s, $flags)." }
        if($latency -ne 0) { throw "Input-to-yaw latency is $latency frame(s), expected 0 ($flags)." }
        if($first -lt 0.999999 -or $first -gt 1.000001) { throw "First-frame gain $first shows added ramp/smoothing ($flags)." }
        if($jitter -gt 0.000001) { throw "Steady response jitter $jitter exceeds 1e-6 ($flags)." }
        # The four sites span 26 bytes, but a relocation byte can equal the
        # native byte it replaces depending on where the fixture landed. The
        # invariant is full site coverage (4 first bytes) with no byte changed
        # outside the four windows; the exact count only reports how many of
        # the 26 differed from the preimage on this allocation.
        if($sites -ne 4 -or $bytes -lt 20 -or $bytes -gt 26 -or $unexpected -ne 0) { throw "Adapter patched $sites site(s)/$bytes byte(s) with $unexpected unexpected byte(s); expected 4 sites within 26 bytes and 0 outside ($flags)." }
        if($lattice -gt 0.000001) { throw "Lattice aim error $lattice exceeds 1e-6 ($flags)." }
        if($wire -gt 1.01) { throw "Aim wire error $wire exceeds one carried wire unit ($flags)." }
        if($carry -gt 0.01) { throw "Aim carry residual $carry wire unit(s) exceeds 0.01 ($flags)." }
        if($spread -gt 0.005) { throw "Mouse-cadence spread $spread exceeds 0.5% ($flags)." }
        $summary+=("{0}: {1:N1} -> {2:N1} deg/s (x{3:N2}), latency {4}, cadence spread {5:P3}, aim wire error {6:N2}, carry {7:N6}" -f $flags,$before,$after,$gain,$latency,$spread,$wire,$carry)
    }
    foreach($line in $summary) {Write-Host "Measured: $line"}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-pilot-fps-*'){throw 'Unexpected pilot FPS fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
Write-Host 'PASS: Wave F pilot FPS response measured in Debug and Release (native capture, gameplay unverified).'
