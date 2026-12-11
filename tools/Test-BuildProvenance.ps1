$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$src  = Join-Path $PSScriptRoot 'tests\BuildProvenanceTests.cpp'
$inc  = Join-Path $repo 'src\shared'
$verifyScript = Join-Path $PSScriptRoot 'Verify-VrvDeploy.ps1'

$vcvars = $env:VCVARS
if (-not $vcvars) {
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vswhere) {
        $inst = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if ($inst) { $vcvars = Join-Path $inst 'VC\Auxiliary\Build\vcvars32.bat' }
    }
}
if (-not $vcvars -or -not (Test-Path -LiteralPath $vcvars)) {
    throw "vcvars32 not found; set `$env:VCVARS."
}

$tmp = Join-Path ([IO.Path]::GetTempPath()) ("VRV-buildprov-" + [guid]::NewGuid().ToString('N').Substring(0,8))
New-Item -ItemType Directory -Force -Path $tmp | Out-Null
try {
    # 1. C++ BuildProvenanceTests in Debug & Release
    foreach ($mode in @('Debug', 'Release')) {
        $exe = Join-Path $tmp "BuildProvenanceTests-$mode.exe"
        $opt = if ($mode -eq 'Debug') { '/Od /MTd /D_DEBUG' } else { '/O2 /MT /DNDEBUG' }
        $cmd = "call `"$vcvars`" >nul && cl /nologo /EHsc /std:c++17 /W4 /WX $opt /I`"$inc`" `"$src`" /Fe:`"$exe`" /Fo:`"$tmp\\`" /Fd:`"$tmp\\`" && `"$exe`""
        & cmd.exe /c $cmd
        if ($LASTEXITCODE -ne 0) { throw "BuildProvenanceTests ($mode) failed with exit $LASTEXITCODE" }
    }

    # 2. P1-05 PowerShell regression suite for Verify-VrvDeploy.ps1 (12 scenarios)
    $dllNames = @('deathmatch01.dll', 'instant.dll', 'mpinstant.dll', 'stratctf.dll', 'strategy02.dll', 'vrvprepare.dll')
    $buildId = '0.4.9b+native.test1234.20261206T050000Z'

    function New-FakeSet([string]$Dir, [string]$Salt) {
        New-Item -ItemType Directory -Force -Path $Dir | Out-Null
        $map = [ordered]@{}
        foreach ($d in $dllNames) {
            $p = Join-Path $Dir $d
            [IO.File]::WriteAllText($p, "FAKE_DLL_${d}_${Salt}", [Text.Encoding]::ASCII)
            $map[$d] = (Get-FileHash -LiteralPath $p -Algorithm SHA256).Hash.ToLowerInvariant()
        }
        return $map
    }
    function Write-Manifest([string]$Dir, $Modules, [string]$Bid) {
        $m = [ordered]@{
            schema    = 1
            version   = '0.4.9b'
            buildId   = $Bid
            gitRev    = 'test1234'
            config    = 'native'
            arch      = 'x86'
            timestamp = '2026-12-06T05:00:00Z'
            modules   = $Modules
        }
        [IO.File]::WriteAllText((Join-Path $Dir 'vrv-build-manifest.json'), ($m | ConvertTo-Json -Depth 4) + "`r`n", [Text.Encoding]::ASCII)
    }
    function Invoke-Verify([string[]]$ArgList) {
        $out = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $verifyScript @ArgList 2>&1
        return [PSCustomObject]@{ ExitCode = $LASTEXITCODE; Output = ($out -join "`n") }
    }

    $psChecks = 0
    function Assert-Case([bool]$Cond, [string]$Name, [string]$Detail) {
        $script:psChecks++
        if (-not $Cond) { throw "FAIL Verify-VrvDeploy regression [$Name]: $Detail" }
    }

    $base = Join-Path $tmp 'deploy_cases'
    $bDir = Join-Path $base 'build'
    $pDir = Join-Path $base 'pkg'
    $wDir = Join-Path $base 'ws'
    $hashes = New-FakeSet $bDir 'v1'
    $null   = New-FakeSet $pDir 'v1'
    $null   = New-FakeSet $wDir 'v1'
    Write-Manifest $bDir $hashes $buildId
    Write-Manifest $pDir $hashes $buildId
    Write-Manifest $wDir $hashes $buildId
    $goodLog = Join-Path $base 'good.log'
    [IO.File]::WriteAllText($goodLog, "VRV provenance: version=0.4.9b build=$buildId rev=test1234 cfg=native arch=x86 module=$wDir\instant.dll sha256=$($hashes['instant.dll']) status=LOADED_BUILD_MATCH loaded=MATCH manifest=COMPLETE_6 deploy=COMPLETE_MATCH`r`n")

    # Case 1: Complete matching build + package + workshop + runtime log -> exit 0
    $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pDir, '-WorkshopDir', $wDir, '-RuntimeLog', $goodLog)
    Assert-Case ($r.ExitCode -eq 0 -and $r.Output -match 'BUILD_PASS' -and $r.Output -match 'DEPLOY_PASS \[dist-package\]' -and $r.Output -match 'DEPLOY_PASS \[steam-workshop\]' -and $r.Output -match 'LOADED_BUILD_MATCH') '1_complete_match' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 2: Missing DLL in build dir -> exit 1
    $bMiss = Join-Path $base 'build_missing_dll'
    $h2 = New-FakeSet $bMiss 'v1'
    Write-Manifest $bMiss $h2 $buildId
    Remove-Item -LiteralPath (Join-Path $bMiss 'stratctf.dll')
    $r = Invoke-Verify @('-BuildDir', $bMiss, '-PackageDir', $pDir, '-WorkshopDir', $wDir)
    Assert-Case ($r.ExitCode -eq 1 -and $r.Output -match 'BUILD_FAIL') '2_missing_build_dll' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 3: Missing manifest -> exit 1
    $bNoMan = Join-Path $base 'build_no_manifest'
    $null = New-FakeSet $bNoMan 'v1'
    $r = Invoke-Verify @('-BuildDir', $bNoMan, '-PackageDir', $pDir, '-WorkshopDir', $wDir)
    Assert-Case ($r.ExitCode -eq 1 -and $r.Output -match 'manifest missing') '3_missing_manifest' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 4: Stale package -> nonzero exit 4
    $pStale = Join-Path $base 'pkg_stale'
    $null = New-FakeSet $pStale 'OLD'
    $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pStale, '-WorkshopDir', $wDir)
    Assert-Case ($r.ExitCode -eq 4 -and $r.Output -match 'DEPLOY_STALE \[dist-package\]') '4_stale_package' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 5: Stale Workshop -> nonzero exit 4
    $wStale = Join-Path $base 'ws_stale'
    $null = New-FakeSet $wStale 'OLD'
    $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pDir, '-WorkshopDir', $wStale)
    Assert-Case ($r.ExitCode -eq 4 -and $r.Output -match 'DEPLOY_STALE \[steam-workshop\]') '5_stale_workshop' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 6: Mixed deployment -> nonzero exit 4
    $wMixed = Join-Path $base 'ws_mixed'
    $null = New-FakeSet $wMixed 'v1'
    [IO.File]::WriteAllText((Join-Path $wMixed 'strategy02.dll'), 'STALE_STRATEGY02', [Text.Encoding]::ASCII)
    $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pDir, '-WorkshopDir', $wMixed)
    Assert-Case ($r.ExitCode -eq 4 -and $r.Output -match 'MIXED_BUILD_DETECTED \[steam-workshop\]') '6_mixed_deployment' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 7: Missing sibling in package AND in runtime log -> nonzero exit 4 / exit 3
    $pMissSib = Join-Path $base 'pkg_missing_sib'
    $null = New-FakeSet $pMissSib 'v1'
    Remove-Item -LiteralPath (Join-Path $pMissSib 'vrvprepare.dll')
    $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pMissSib, '-WorkshopDir', $wDir)
    Assert-Case ($r.ExitCode -eq 4 -and $r.Output -match 'DEPLOY_INCOMPLETE \[dist-package\]') '7a_missing_sibling_deploy' "exit=$($r.ExitCode) out=$($r.Output)"
    $missSibLog = Join-Path $base 'miss_sib.log'
    [IO.File]::WriteAllText($missSibLog, "VRV provenance: version=0.4.9b build=$buildId rev=test1234 cfg=native arch=x86 module=$wDir\instant.dll sha256=$($hashes['instant.dll']) status=LOADED_MODULE_MATCH_MISSING_SIBLINGS missing=vrvprepare.dll`r`n")
    $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pDir, '-WorkshopDir', $wDir, '-RuntimeLog', $missSibLog)
    Assert-Case ($r.ExitCode -eq 3 -and $r.Output -match 'LOADED_MODULE_MATCH_MISSING_SIBLINGS') '7b_missing_sibling_log' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 8: Runtime log from another build -> exit 3
    $otherLog = Join-Path $base 'other.log'
    [IO.File]::WriteAllText($otherLog, "VRV provenance: version=0.4.9b build=0.4.9b+native.other999.20261206T010000Z rev=other999 cfg=native arch=x86 module=$wDir\instant.dll sha256=$($hashes['instant.dll']) status=LOADED_BUILD_MATCH`r`n")
    $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pDir, '-WorkshopDir', $wDir, '-RuntimeLog', $otherLog)
    Assert-Case ($r.ExitCode -eq 3 -and $r.Output -match 'LOADED_BUILD_MISMATCH') '8_runtime_log_other_build' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 9: Malformed manifest JSON -> exit 1
    $bMalformed = Join-Path $base 'build_malformed'
    $null = New-FakeSet $bMalformed 'v1'
    [IO.File]::WriteAllText((Join-Path $bMalformed 'vrv-build-manifest.json'), '{ "schema": 1, "version": "0.4.9b", broken }')
    $r = Invoke-Verify @('-BuildDir', $bMalformed, '-PackageDir', $pDir, '-WorkshopDir', $wDir)
    Assert-Case ($r.ExitCode -eq 1 -and $r.Output -match 'manifest invalid') '9_malformed_manifest' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 10: Duplicate manifest fields -> exit 1
    $bDup = Join-Path $base 'build_dup_fields'
    $null = New-FakeSet $bDup 'v1'
    $dupJson = "{ `"schema`": 1, `"version`": `"0.4.9b`", `"version`": `"0.4.9b`", `"buildId`": `"$buildId`", `"modules`": { `"instant.dll`": `"$($hashes['instant.dll'])`" } }"
    [IO.File]::WriteAllText((Join-Path $bDup 'vrv-build-manifest.json'), $dupJson)
    $r = Invoke-Verify @('-BuildDir', $bDup, '-PackageDir', $pDir, '-WorkshopDir', $wDir)
    Assert-Case ($r.ExitCode -eq 1 -and $r.Output -match 'duplicate_field') '10_duplicate_manifest_fields' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 11: Missing expected modules (<6 DLLs in manifest) -> exit 1
    $bIncomplete = Join-Path $base 'build_incomplete_manifest'
    $hInc = New-FakeSet $bIncomplete 'v1'
    $hInc.Remove('vrvprepare.dll')
    Write-Manifest $bIncomplete $hInc $buildId
    $r = Invoke-Verify @('-BuildDir', $bIncomplete, '-PackageDir', $pDir, '-WorkshopDir', $wDir)
    Assert-Case ($r.ExitCode -eq 1 -and $r.Output -match 'manifest module set incomplete') '11_missing_expected_modules' "exit=$($r.ExitCode) out=$($r.Output)"

    # Case 12: Missing AND locked/inaccessible required runtime log -> exit 2
    $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pDir, '-WorkshopDir', $wDir, '-RuntimeLog', (Join-Path $base 'does_not_exist.log'))
    Assert-Case ($r.ExitCode -eq 2 -and $r.Output -match 'RUNTIME_UNVERIFIED') '12a_missing_runtime_log' "exit=$($r.ExitCode) out=$($r.Output)"

    $lockedLog = Join-Path $base 'locked.log'
    [IO.File]::WriteAllText($lockedLog, 'locked')
    $fs = [IO.File]::Open($lockedLog, [IO.FileMode]::Open, [IO.FileAccess]::ReadWrite, [IO.FileShare]::None)
    try {
        $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pDir, '-WorkshopDir', $wDir, '-RuntimeLog', $lockedLog)
        Assert-Case ($r.ExitCode -eq 2 -and $r.Output -match 'RUNTIME_UNVERIFIED') '12b_inaccessible_runtime_log' "exit=$($r.ExitCode) out=$($r.Output)"
    } finally {
        $fs.Dispose()
    }

    # Case 13: Deployed target missing or stale vrv-build-manifest.json -> exit 4
    $pNoMan = Join-Path $base 'pkg_no_manifest'
    $null = New-FakeSet $pNoMan 'v1'
    $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pNoMan, '-WorkshopDir', $wDir)
    Assert-Case ($r.ExitCode -eq 4 -and $r.Output -match 'DEPLOY_MANIFEST_MISSING \[dist-package\]') '13a_deploy_missing_manifest' "exit=$($r.ExitCode) out=$($r.Output)"

    $pStaleMan = Join-Path $base 'pkg_stale_manifest'
    $null = New-FakeSet $pStaleMan 'v1'
    Write-Manifest $pStaleMan $hashes '0.4.9b+native.old00000.20261205T000000Z'
    $r = Invoke-Verify @('-BuildDir', $bDir, '-PackageDir', $pStaleMan, '-WorkshopDir', $wDir)
    Assert-Case ($r.ExitCode -eq 4 -and $r.Output -match 'DEPLOY_MANIFEST_MISMATCH \[dist-package\]') '13b_deploy_stale_manifest' "exit=$($r.ExitCode) out=$($r.Output)"

    Write-Host "PASS Verify-VrvDeploy PowerShell regression ($psChecks checks across 13 scenarios)"
} finally {
    Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
}
