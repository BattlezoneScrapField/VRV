<#
.SYNOPSIS
Audit XI P0-08: true reference-versus-current defense differential harness.
.DESCRIPTION
Builds the previous production UnitDefense implementation from git HEAD beside
the current one, runs the same deterministic 1508-check fixture against both
with the ordered native-command trace enabled, and requires every TRACE line to
match exactly (handle, order and exact IEEE float coordinates). The current
implementation is also run with the Audit XI planning cache enabled; the
reference run uses the legacy header and therefore compiles the Audit XI-only
memo checks out.
#>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$script=Join-Path $PSScriptRoot 'Test-Defense.ps1'
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-defense-diff-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $legacyCpp=Join-Path $work 'UnitDefense.legacy.cpp'
    $legacyH=Join-Path $work 'UnitDefense.legacy.h'
    $legacyLines=& git -C $repo show 'HEAD:src/shared/UnitDefense.cpp'
    if($LASTEXITCODE -ne 0) { throw 'git show HEAD:src/shared/UnitDefense.cpp failed.' }
    [IO.File]::WriteAllLines($legacyCpp,$legacyLines,[Text.Encoding]::UTF8)
    $legacyHeaderLines=& git -C $repo show 'HEAD:src/shared/UnitDefense.h'
    if($LASTEXITCODE -ne 0) { throw 'git show HEAD:src/shared/UnitDefense.h failed.' }
    [IO.File]::WriteAllLines($legacyH,$legacyHeaderLines,[Text.Encoding]::UTF8)

    $legacyTrace=Join-Path $work 'legacy.trace.txt'
    $currentTrace=Join-Path $work 'current.trace.txt'
    & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $script -DefenseSource $legacyCpp -DefenseHeader $legacyH -Trace -TraceOut $legacyTrace
    if($LASTEXITCODE) { throw 'Reference (git HEAD) fixture run failed.' }
    & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $script -Trace -TraceOut $currentTrace
    if($LASTEXITCODE) { throw 'Current fixture run failed.' }

    $legacy=@(Get-Content -LiteralPath $legacyTrace | Where-Object { $_ -match '^TRACE ' })
    $current=@(Get-Content -LiteralPath $currentTrace | Where-Object { $_ -match '^TRACE ' })
    if($legacy.Count -eq 0 -or $current.Count -eq 0) { throw 'Trace captured no commands.' }
    if($legacy.Count -ne $current.Count) {
        throw "Command count differs: reference $($legacy.Count), current $($current.Count)."
    }
    for($i=0; $i -lt $legacy.Count; ++$i) {
        if($legacy[$i] -cne $current[$i]) {
            throw "First ordered command delta at line $($i+1):`n reference: $($legacy[$i])`n current:   $($current[$i])"
        }
    }
    Write-Host "PASS Test-DefenseDiff: $($legacy.Count) ordered native commands identical between git HEAD and the current UnitDefense (exact handles, order and IEEE float coordinates)."
} finally {
    Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue
}
