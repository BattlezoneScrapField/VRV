<#
.SYNOPSIS
P1-05 (Recursive Audit V): Verifies VRV build outputs, Workshop package,
installed Workshop/addon locations, and optional runtime VRV.log provenance.

.DESCRIPTION
Inspects all six expected VRV DLLs (Strategy02.dll, Instant.dll,
deathmatch01.dll, mpinstant.dll, StratCTF.dll, VrvPrepare.dll) across build
outputs, dist\workshop\VRV, Steam Workshop item 3820486276, and optional
addon/profile paths without modifying or deleting any files.

Exit codes:
  0 = All required checks passed
  1 = BUILD_FAIL (missing/malformed/duplicate/incomplete manifest or build DLL mismatch)
  2 = RUNTIME_UNVERIFIED (explicit -RuntimeLog missing or inaccessible)
  3 = RUNTIME_PROVENANCE_FAIL (loaded build mismatch, mixed build, or missing siblings in log)
  4 = DEPLOY_FAIL (required package or workshop deployment target missing/stale/mixed)
#>
[CmdletBinding()]
param(
    [string]$BuildDir,
    [string]$PackageDir,
    [string]$WorkshopDir,
    [string]$RuntimeLog,
    [string[]]$ExtraScanDirs,
    [switch]$SkipPackage,
    [switch]$OptionalWorkshop
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $BuildDir) { $BuildDir = Join-Path $repo 'build\native' }
if (-not $PackageDir) { $PackageDir = Join-Path $repo 'dist\workshop\VRV\VRV\Missions' }
if (-not $WorkshopDir) { $WorkshopDir = 'V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970\3820486276\VRV\Missions' }

$expectedDllNames = @('deathmatch01.dll', 'instant.dll', 'mpinstant.dll', 'stratctf.dll', 'strategy02.dll', 'vrvprepare.dll')

function Parse-StrictManifestJson([string]$RawText) {
    # Strict recursive-descent JSON parser rejecting duplicate keys (top-level or
    # inside "modules"), trailing tokens, malformed syntax, and non-64-hex hashes.
    if ($null -eq $RawText) { return @{ Ok = $false; Error = 'empty_manifest' } }
    if ($RawText.Length -ge 1 -and [int]$RawText[0] -eq 0xFEFF) {
        $RawText = $RawText.Substring(1)
    }
    $state = @{ Text = $RawText; Pos = 0; Len = $RawText.Length }

    function Skip-Ws($st) {
        while ($st.Pos -lt $st.Len) {
            $ch = $st.Text[$st.Pos]
            if ($ch -eq ' ' -or $ch -eq "`t" -or $ch -eq "`r" -or $ch -eq "`n") { $st.Pos++ } else { break }
        }
    }
    function Read-JsonStr($st) {
        Skip-Ws $st
        if ($st.Pos -ge $st.Len -or $st.Text[$st.Pos] -ne '"') { return $null }
        $st.Pos++
        $sb = New-Object System.Text.StringBuilder
        while ($st.Pos -lt $st.Len) {
            $ch = $st.Text[$st.Pos]
            $st.Pos++
            if ($ch -eq '"') { return $sb.ToString() }
            if ([int]$ch -lt 0x20) { return $null }
            if ($ch -eq '\') {
                if ($st.Pos -ge $st.Len) { return $null }
                $esc = $st.Text[$st.Pos]
                $st.Pos++
                switch ($esc) {
                    '"'  { [void]$sb.Append('"') }
                    '\'  { [void]$sb.Append('\') }
                    '/'  { [void]$sb.Append('/') }
                    'b'  { [void]$sb.Append("`b") }
                    'f'  { [void]$sb.Append("`f") }
                    'n'  { [void]$sb.Append("`n") }
                    'r'  { [void]$sb.Append("`r") }
                    't'  { [void]$sb.Append("`t") }
                    default { return $null }
                }
            } else {
                [void]$sb.Append($ch)
            }
        }
        return $null
    }
    function Read-JsonInt($st) {
        Skip-Ws $st
        $start = $st.Pos
        if ($st.Pos -lt $st.Len -and $st.Text[$st.Pos] -eq '-') { $st.Pos++ }
        $digits = 0
        while ($st.Pos -lt $st.Len -and $st.Text[$st.Pos] -ge '0' -and $st.Text[$st.Pos] -le '9') {
            $st.Pos++; $digits++
        }
        if ($digits -eq 0) { return $null }
        return [int]$st.Text.Substring($start, $st.Pos - $start)
    }
    function Consume-Char($st, [char]$c) {
        Skip-Ws $st
        if ($st.Pos -ge $st.Len -or $st.Text[$st.Pos] -ne $c) { return $false }
        $st.Pos++
        return $true
    }

    if (-not (Consume-Char $state '{')) { return @{ Ok = $false; Error = 'malformed_json_open' } }
    $top = [ordered]@{}
    $modules = [ordered]@{}
    $seenTop = New-Object 'System.Collections.Generic.HashSet[string]' ([System.StringComparer]::Ordinal)
    Skip-Ws $state
    if ($state.Pos -lt $state.Len -and $state.Text[$state.Pos] -ne '}') {
        while ($true) {
            $key = Read-JsonStr $state
            if ($null -eq $key -or $key.Length -eq 0) { return @{ Ok = $false; Error = 'malformed_key' } }
            if (-not $seenTop.Add($key)) { return @{ Ok = $false; Error = "duplicate_field:$key" } }
            if (-not (Consume-Char $state ':')) { return @{ Ok = $false; Error = "missing_colon:$key" } }
            if ($key -eq 'schema') {
                $val = Read-JsonInt $state
                if ($null -eq $val -or $val -ne 1) { return @{ Ok = $false; Error = 'invalid_schema' } }
                $top['schema'] = $val
            } elseif ($key -eq 'modules') {
                if (-not (Consume-Char $state '{')) { return @{ Ok = $false; Error = 'malformed_modules_open' } }
                $seenMod = New-Object 'System.Collections.Generic.HashSet[string]' ([System.StringComparer]::OrdinalIgnoreCase)
                Skip-Ws $state
                if ($state.Pos -lt $state.Len -and $state.Text[$state.Pos] -ne '}') {
                    while ($true) {
                        $mKey = Read-JsonStr $state
                        if ($null -eq $mKey -or $mKey.Length -eq 0) { return @{ Ok = $false; Error = 'malformed_module_key' } }
                        $mLow = $mKey.ToLowerInvariant()
                        if (-not $seenMod.Add($mLow)) { return @{ Ok = $false; Error = "duplicate_module:$mLow" } }
                        if (-not (Consume-Char $state ':')) { return @{ Ok = $false; Error = "missing_module_colon:$mLow" } }
                        $mVal = Read-JsonStr $state
                        if ($null -eq $mVal -or $mVal -notmatch '^[0-9a-fA-F]{64}$') {
                            return @{ Ok = $false; Error = "invalid_module_sha256:$mLow" }
                        }
                        $modules[$mLow] = $mVal.ToLowerInvariant()
                        if (Consume-Char $state ',') { continue }
                        break
                    }
                }
                if (-not (Consume-Char $state '}')) { return @{ Ok = $false; Error = 'malformed_modules_close' } }
                $top['modules'] = $modules
            } elseif ($key -in @('version', 'buildId', 'gitRev', 'config', 'arch', 'timestamp')) {
                $val = Read-JsonStr $state
                if ($null -eq $val) { return @{ Ok = $false; Error = "invalid_string:$key" } }
                $top[$key] = $val
            } else {
                return @{ Ok = $false; Error = "unknown_field:$key" }
            }
            if (Consume-Char $state ',') { continue }
            break
        }
    }
    if (-not (Consume-Char $state '}')) { return @{ Ok = $false; Error = 'malformed_json_close' } }
    Skip-Ws $state
    if ($state.Pos -ne $state.Len) { return @{ Ok = $false; Error = 'trailing_garbage' } }
    if (-not $top.Contains('version') -or -not $top['version'] -or -not $top.Contains('buildId') -or -not $top['buildId'] -or -not $top.Contains('modules')) {
        return @{ Ok = $false; Error = 'missing_required_fields' }
    }
    return @{ Ok = $true; Manifest = $top }
}

function Get-DirDllHashes([string]$Dir) {
    $map = [ordered]@{}
    if (-not $Dir -or -not (Test-Path -LiteralPath $Dir -PathType Container)) { return $map }
    foreach ($name in $expectedDllNames) {
        $p = Join-Path $Dir $name
        if (Test-Path -LiteralPath $p -PathType Leaf) {
            $map[$name] = (Get-FileHash -LiteralPath $p -Algorithm SHA256).Hash.ToLowerInvariant()
        }
    }
    return $map
}

# Pure machine-readable deployment check: returns ONLY a structured object, never writes text to stdout.
function Test-DeployTarget([string]$Label, [string]$Dir, $ExpectedMap, [string]$BuildId, [string]$ExpectedManifestSha) {
    if (-not $Dir -or -not (Test-Path -LiteralPath $Dir -PathType Container)) {
        return [PSCustomObject]@{
            Label    = $Label
            Dir      = $Dir
            State    = 'MISSING'
            Matched  = 0
            Expected = $ExpectedMap.Count
            Missing  = @($ExpectedMap.Keys)
            Stale    = @()
            Message  = "DEPLOY_MISSING [$Label]: $Dir"
        }
    }
    $hashes = Get-DirDllHashes $Dir
    if ($hashes.Count -eq 0) {
        return [PSCustomObject]@{
            Label    = $Label
            Dir      = $Dir
            State    = 'MISSING'
            Matched  = 0
            Expected = $ExpectedMap.Count
            Missing  = @($ExpectedMap.Keys)
            Stale    = @()
            Message  = "DEPLOY_MISSING [$Label]: no VRV DLLs in $Dir"
        }
    }
    $matched = 0
    $missing = @()
    $stale = @()
    foreach ($k in $ExpectedMap.Keys) {
        if (-not $hashes.Contains($k)) { $missing += $k }
        elseif ($hashes[$k] -eq $ExpectedMap[$k]) { $matched++ }
        else { $stale += "$k($($hashes[$k].Substring(0,12)))" }
    }
    if ($missing.Count -eq 0 -and $stale.Count -eq 0) {
        $depManifest = Join-Path $Dir 'vrv-build-manifest.json'
        if (-not (Test-Path -LiteralPath $depManifest -PathType Leaf)) {
            return [PSCustomObject]@{
                Label    = $Label
                Dir      = $Dir
                State    = 'MANIFEST_MISSING'
                Matched  = $matched
                Expected = $ExpectedMap.Count
                Missing  = @('vrv-build-manifest.json')
                Stale    = @()
                Message  = "DEPLOY_MANIFEST_MISSING [$Label]: 6 DLLs match buildId=$BuildId but vrv-build-manifest.json is missing ($Dir)"
            }
        }
        $depManSha = (Get-FileHash -LiteralPath $depManifest -Algorithm SHA256).Hash.ToLowerInvariant()
        if ($ExpectedManifestSha -and $depManSha -ne $ExpectedManifestSha) {
            return [PSCustomObject]@{
                Label    = $Label
                Dir      = $Dir
                State    = 'MANIFEST_STALE'
                Matched  = $matched
                Expected = $ExpectedMap.Count
                Missing  = @()
                Stale    = @("vrv-build-manifest.json($($depManSha.Substring(0,12)))")
                Message  = "DEPLOY_MANIFEST_MISMATCH [$Label]: 6 DLLs match buildId=$BuildId but deployed vrv-build-manifest.json differs ($Dir)"
            }
        }
        return [PSCustomObject]@{
            Label    = $Label
            Dir      = $Dir
            State    = 'PASS'
            Matched  = $matched
            Expected = $ExpectedMap.Count
            Missing  = $missing
            Stale    = $stale
            Message  = "DEPLOY_PASS [$Label]: all $($ExpectedMap.Count) DLLs + manifest match buildId=$BuildId ($Dir)"
        }
    }
    if ($stale.Count -gt 0 -and $matched -gt 0) {
        return [PSCustomObject]@{
            Label    = $Label
            Dir      = $Dir
            State    = 'MIXED'
            Matched  = $matched
            Expected = $ExpectedMap.Count
            Missing  = $missing
            Stale    = $stale
            Message  = "MIXED_BUILD_DETECTED [$Label]: matched=$matched/$($ExpectedMap.Count) stale=$($stale -join ',') missing=$($missing -join ',') ($Dir)"
        }
    }
    if ($missing.Count -gt 0 -and $stale.Count -eq 0) {
        return [PSCustomObject]@{
            Label    = $Label
            Dir      = $Dir
            State    = 'INCOMPLETE'
            Matched  = $matched
            Expected = $ExpectedMap.Count
            Missing  = $missing
            Stale    = $stale
            Message  = "DEPLOY_INCOMPLETE [$Label]: matched=$matched/$($ExpectedMap.Count) missing=$($missing -join ',') ($Dir)"
        }
    }
    return [PSCustomObject]@{
        Label    = $Label
        Dir      = $Dir
        State    = 'STALE'
        Matched  = $matched
        Expected = $ExpectedMap.Count
        Missing  = $missing
        Stale    = $stale
        Message  = "DEPLOY_STALE [$Label]: matched=$matched/$($ExpectedMap.Count) stale=$($stale -join ',') missing=$($missing -join ',') ($Dir)"
    }
}

# 1. Verify build directory & strict 6-module manifest
$manifestPath = Join-Path $BuildDir 'vrv-build-manifest.json'
if (-not (Test-Path -LiteralPath $manifestPath -PathType Leaf)) {
    Write-Output "BUILD_FAIL: manifest missing at $manifestPath"
    exit 1
}
$rawManifest = [IO.File]::ReadAllText($manifestPath)
$parsed = Parse-StrictManifestJson $rawManifest
if (-not $parsed.Ok) {
    Write-Output "BUILD_FAIL: manifest invalid ($($parsed.Error)) at $manifestPath"
    exit 1
}
$manifest = $parsed.Manifest
$expected = $manifest['modules']

$missingExpected = @($expectedDllNames | Where-Object { -not $expected.Contains($_) })
$unexpectedMods  = @($expected.Keys | Where-Object { $expectedDllNames -notcontains $_ })
if ($missingExpected.Count -gt 0 -or $unexpectedMods.Count -gt 0) {
    Write-Output "BUILD_FAIL: manifest module set incomplete/unexpected missing=$($missingExpected -join ',') unexpected=$($unexpectedMods -join ',')"
    exit 1
}

$buildHashes = Get-DirDllHashes $BuildDir
$buildMismatches = @()
foreach ($k in $expected.Keys) {
    if (-not $buildHashes.Contains($k)) { $buildMismatches += "$k(missing)" }
    elseif ($buildHashes[$k] -ne $expected[$k]) { $buildMismatches += "$k(hash_mismatch)" }
}
if ($buildMismatches.Count -gt 0) {
    Write-Output "BUILD_FAIL: buildId=$($manifest['buildId']) issues=$($buildMismatches -join ',')"
    exit 1
}
Write-Output "BUILD_PASS: version=$($manifest['version']) buildId=$($manifest['buildId']) rev=$($manifest['gitRev']) modules=$($expected.Count)"
$manifestSha = (Get-FileHash -LiteralPath $manifestPath -Algorithm SHA256).Hash.ToLowerInvariant()

# 2. Verify packaged / deployed directories (structured results drive exit code)
$deployFailed = $false
if (-not $SkipPackage) {
    $pkgResult = Test-DeployTarget 'dist-package' $PackageDir $expected $manifest['buildId'] $manifestSha
    Write-Output $pkgResult.Message
    if ($pkgResult.State -ne 'PASS') { $deployFailed = $true }
}

$wsResult = Test-DeployTarget 'steam-workshop' $WorkshopDir $expected $manifest['buildId'] $manifestSha
Write-Output $wsResult.Message
if (-not $OptionalWorkshop -and $wsResult.State -ne 'PASS') { $deployFailed = $true }

if ($ExtraScanDirs) {
    foreach ($extra in $ExtraScanDirs) {
        if (Test-Path -LiteralPath $extra -PathType Container) {
            $found = Get-ChildItem -LiteralPath $extra -Recurse -File -ErrorAction SilentlyContinue |
                Where-Object { $expectedDllNames -contains $_.Name.ToLowerInvariant() }
            foreach ($f in $found) {
                $h = (Get-FileHash -LiteralPath $f.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
                $k = $f.Name.ToLowerInvariant()
                $tag = if ($expected.Contains($k) -and $expected[$k] -eq $h) { 'MATCH' } else { 'STALE_OR_OTHER_MOD' }
                Write-Output "SCAN [$tag]: $($f.FullName) sha256=$($h.Substring(0,16))"
            }
        }
    }
}

# 3. Optional runtime log verification
$runtimeExit = 0
if ($PSBoundParameters.ContainsKey('RuntimeLog') -and $RuntimeLog) {
    if (-not (Test-Path -LiteralPath $RuntimeLog -PathType Leaf)) {
        Write-Output "RUNTIME_UNVERIFIED: log missing at $RuntimeLog"
        exit 2
    }
    try {
        $lines = Get-Content -LiteralPath $RuntimeLog -ErrorAction Stop
    } catch {
        Write-Output "RUNTIME_UNVERIFIED: log unreadable at $RuntimeLog ($($_.Exception.Message))"
        exit 2
    }
    $provLines = @($lines | Where-Object { $_ -match 'VRV provenance:' })
    if ($provLines.Count -eq 0) {
        Write-Output "LOADED_BUILD_MISMATCH: runtime log has no 'VRV provenance:' banner (older build < 0.4.9b)"
        $runtimeExit = 3
    } else {
        $allMatch = $true
        foreach ($pl in $provLines) {
            $bid  = if ($pl -match 'build=([^\s]+)') { $Matches[1] } else { '' }
            $sha  = if ($pl -match 'sha256=([0-9a-fA-F]{64})') { $Matches[1].ToLowerInvariant() } else { '' }
            $st   = if ($pl -match 'status=([A-Z0-9_]+)') { $Matches[1] } else { 'UNKNOWN' }
            $mod  = if ($pl -match 'module=(.+?)\s+sha256=') { $Matches[1] } else { '' }
            $leaf = if ($mod) { [IO.Path]::GetFileName($mod).ToLowerInvariant() } else { '' }
            if ($st -eq 'MIXED_BUILD_DETECTED') {
                Write-Output "MIXED_BUILD_DETECTED: $pl"
                $allMatch = $false
            } elseif ($st -eq 'LOADED_MODULE_MATCH_MISSING_SIBLINGS') {
                Write-Output "LOADED_MODULE_MATCH_MISSING_SIBLINGS: $pl"
                $allMatch = $false
            } elseif ($bid -eq $manifest['buildId'] -and $expected.Contains($leaf) -and $sha -eq $expected[$leaf] -and $st -eq 'LOADED_BUILD_MATCH') {
                Write-Output "LOADED_BUILD_MATCH: module=$leaf buildId=$bid sha256=$($sha.Substring(0,16))"
            } else {
                Write-Output "LOADED_BUILD_MISMATCH: expected buildId=$($manifest['buildId']) got build=$bid status=$st module=$leaf"
                $allMatch = $false
            }
        }
        if (-not $allMatch) { $runtimeExit = 3 }
    }
} else {
    Write-Output "RUNTIME_UNVERIFIED: no -RuntimeLog supplied"
}

if ($runtimeExit -ne 0) { exit $runtimeExit }
if ($deployFailed) { exit 4 }
exit 0
