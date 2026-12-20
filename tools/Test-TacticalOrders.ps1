<# Runs the production controller, UI/input, persistence and generated-config checks.
   T-651: each script runs in its own pwsh process, up to -Jobs at a time (default: the
   machine's logical processors), longest first by the last run's times. The MSVC
   environment is loaded once: VCVARS points the scripts to a shim that keeps it. The first
   FAIL stops the run (-NoFailFast runs everything); its output is printed last. Each
   script's time is in the summary. Scripts in one $kSERIAL group never run together (they
   write the same files).
   -Affected runs only the scripts a change since the last green run reaches
   (build/test-suite/stamp.json): a file the script or its fixtures name (through
   #include), a data file in a folder the script names, and always the scripts that read
   whole folders. -List prints that choice and exits; -Serial runs one script at a time,
   as before; -Only runs the named scripts. #>
[CmdletBinding()]
param(
    [int]$Jobs = 0,
    [switch]$Serial,
    [switch]$NoFailFast,
    [switch]$Affected,
    [switch]$List,
    [string[]]$Only
)
$ErrorActionPreference = 'Stop'
$pyDir = 'C:\ProgramData\SAI\SAIPEN\python\3.11.9-64'
if ((Test-Path $pyDir) -and -not (Get-Command python -ErrorAction SilentlyContinue)) {
    $env:PATH = "$pyDir;$env:PATH"
}
$repo = Split-Path $PSScriptRoot -Parent

# The suite, in its historical order (also the order of the printed results' ties).
$kSUITE = @(
    'Test-MapCompatibility.ps1', 'Test-WorkshopPreload.ps1', 'Test-EngineWreck.ps1', 'Test-EngineChunkBounce.ps1', 'Test-ClassicAudio.ps1',
    'Test-RuntimeSession.ps1', 'Test-MpiLab.ps1', 'Test-MpiLive.ps1', 'Test-RuntimeUi.ps1', 'Test-HudCursor.ps1',
    'Test-MortarBallistics.ps1', 'Test-MapPackNames.ps1',
    'Test-MotionTrace.ps1', 'Test-FrameGuard.ps1', 'Test-FrameWindow.ps1', 'Test-FrameAttribution.ps1', 'Test-BuildProvenance.ps1', 'Test-MeasureProvenance.ps1', 'Test-SummarizePerf.ps1', 'Test-RuntimeProjectionCache.ps1', 'Test-CompareLiveSessions.ps1', 'Test-VisualRouteScheduler.ps1', 'Test-DrapedRouteCache.ps1', 'Test-WorldObjectIndex.ps1', 'Test-PresentationPipeline.ps1', 'Test-LoggingPipeline.ps1', 'Test-EngineCommandInput.ps1', 'Test-CommandMarker.ps1', 'Test-NativeOrderStream.ps1',
    'Test-MpiDifficulty.ps1', 'Test-EngineEvents.ps1', 'Test-EnginePilotSteer.ps1', 'Test-PilotFpsResponse.ps1', 'Test-EngineParallelScrap.ps1', 'Test-EngineBuildFacing.ps1', 'Test-ThirdPersonView.ps1', 'Test-VideoEditing.ps1', 'Test-VideoFrameExport.ps1', 'Test-ObjectTrace.ps1', 'Test-ChecksumTrace.ps1',
    'Test-RecyclerDeploy.ps1', 'Test-EngineBuildQueue.ps1', 'Test-EngineBuildProgress.ps1', 'Test-BuildSite.ps1', 'Test-RigPanel.ps1', 'Test-BuildProgressUi.ps1', 'Test-EngineDyndataGuard.ps1', 'Test-EngineMeshBuildGuard.ps1', 'Test-RadarGrid.ps1', 'Test-CamPodWatch.ps1', 'Test-AutoBuildOpening.ps1',
    'Test-LocalSettings.ps1', 'Test-NewUserLauncher.ps1', 'Test-NativeMissionRouter.ps1', 'Test-StartingPlayer.ps1', 'Test-WorkshopOutputs.ps1',
    'Test-Announcer.ps1', 'Test-Killfeed.ps1', 'Test-MeshIcon.ps1', 'Test-MeshSurface.ps1', 'Test-MeshSkin.ps1', 'Test-MeshLod.ps1', 'Test-FontTool.ps1', 'Test-DamageDirection.ps1', 'Test-Avionics.ps1', 'Test-WeaponChoice.ps1', 'Test-IdleMines.ps1', 'Test-ExtractorRegen.ps1', 'Test-Bz2Classic.ps1',
    'Test-RuntimeData.ps1', 'Test-NativeJet.ps1', 'Test-AiJet.ps1', 'Test-Boarding.ps1', 'Test-EngineMessages.ps1', 'Test-EngineDetour.ps1', 'Test-EngineBuildQueueFault.ps1', 'Test-EngineWorldMotionFault.ps1', 'Test-EngineEditorBrushFault.ps1', 'Test-EngineRadarGridFault.ps1', 'Test-EngineGroupCapacityFault.ps1', 'Test-EngineCommandMarkerFault.ps1', 'Test-EngineApiVtableFault.ps1', 'Test-EngineLifecycleFault.ps1', 'Test-EngineLodGateDebt.ps1', 'Test-EngineMeshBuildGuardCapacity.ps1', 'Test-EngineMeshBuildGuardDegraded.ps1', 'Test-EngineMeshBuildGuardLookup.ps1', 'Test-EnginePhysics.ps1',
    'Test-PackageData.ps1 -Builder release', 'Test-PackageData.ps1 -Builder native', 'Test-HoverMotion.ps1', 'Test-ClassicWrecks.ps1', 'Test-ApcHover.ps1', 'Test-Defense.ps1', 'Test-DefenseDiff.ps1',
    'Test-HealAll.ps1', 'Test-Automation.ps1', 'Test-ManualAttack.ps1', 'Test-MpiRules.ps1', 'Test-DoubleStats.ps1', 'Test-Preferences.ps1',
    'Test-Hunt.ps1', 'Test-Scavenger.ps1', 'Test-GroupOrders.ps1', 'Test-StartGround.ps1','Test-SatelliteOrders.ps1', 'Test-EngineGroupCapacity.ps1', 'Test-MpiIntent.ps1',
    'Test-ObjectScan.ps1', 'Test-KeyBindings.ps1', 'Test-EscapeMenu.ps1', 'Test-Publishable.ps1',
    'Test-AiOverrides.ps1',    'Test-MpiPreset.ps1', 'Test-HostPolicy.ps1', 'Test-EngineHostCommands.ps1', 'Test-MpiProbe.ps1', 'Test-ParallelScrap.ps1',
    'Test-NativeCatalogue.ps1', 'Test-SaveCompatibility.ps1', 'Test-SaveShape.ps1', 'Test-SkirmishCapacity.ps1', 'Test-ServiceRefresh.ps1',
    'Test-SplashScreen.ps1', 'Test-MapCreator.ps1', 'Test-MenuKeys.ps1', 'Test-LoadBar.ps1', 'Test-EditorEnvironment.ps1', 'Test-EditorSave.ps1', 'Test-EngineCheats.ps1', 'Test-MapHeading.ps1', 'Test-MapFog.ps1', 'Test-ShellPages.ps1', 'Test-MyMaps.ps1', 'Test-InstantMemory.ps1', 'Test-SoundPoints.ps1',
    'Test-EditorObjects.ps1', 'Test-EditorPath.ps1', 'Test-Terrain.ps1', 'Test-Hitmarker.ps1', 'Test-CombatVisuals.ps1', 'Test-CombatDraw.ps1', 'Test-HudTuner.ps1', 'Test-GamePrefs.ps1',
    'Test-HudBoxes.ps1', 'Test-Crosshair.ps1', 'Test-EngineCrosshairSharp.ps1', 'Test-EngineRuntimeBoost.ps1', 'Test-Extras.ps1', 'Test-Tactics.ps1', 'Test-TargetHud.ps1',
    'Test-HopAim.ps1', 'Test-SatelliteRts.ps1', 'Test-SatelliteSettings.ps1 -InputHost', 'Test-SatelliteSettings.ps1', 'Test-ComBunker.ps1', 'Test-PilotFalling.ps1', 'Test-PilotLanding.ps1', 'Test-PilotRetreat.ps1', 'Test-RetreatBoost.ps1', 'Test-LaserRocket.ps1',
    'Test-WorkshopSetup.ps1', 'Test-Publishable.ps1 -SelfTest', 'Test-UiAssets.ps1', 'Test-HudColorize.ps1',
    'Test-ScrapAbsorb.ps1', 'Test-MdmDetonator.ps1', 'Test-SessionFixes.ps1'
)
# Scripts that write the same files under vrv/ (found by .saipen/evidence/T-651
# Baseline.ps1): one group runs one script at a time.
$kSERIAL = @(
    # none: a green run writes no file under vrv/ (Get-GamePrefs.py leaves an unchanged doc alone)
)

# Scripts that read whole folders (package, maps, catalogue): -Affected always runs them.
$kWIDE = @('Test-Extras.ps1', 'Test-KeyBindings.ps1', 'Test-MapCreator.ps1', 'Test-NativeCatalogue.ps1',
    'Test-PackageData.ps1', 'Test-Publishable.ps1', 'Test-ShellKeys.ps1', 'Test-SkirmishCapacity.ps1', 'Test-Terrain.ps1', 'Test-WorkshopSetup.ps1')

function Get-Entry([string]$spec) {
    $parts = $spec -split ' '
    [pscustomobject]@{ Id = $spec; Script = $parts[0]; Args = @($parts | Select-Object -Skip 1) }
}
$entries = @($kSUITE | ForEach-Object { Get-Entry $_ })
if ($Only) {
    # -File passes "a.ps1,b.ps1" as one string.
    $Only = @($Only | ForEach-Object { $_ -split ',' } | ForEach-Object { $_.Trim() } | Where-Object { $_ })
    $entries = @($entries | Where-Object { $Only -contains $_.Id -or $Only -contains $_.Script })
    if (-not $entries.Count) { throw "No suite script matches -Only $($Only -join ', ')." }
}

# ---- inputs of a script, for -Affected and the stamp ------------------------------------
$stateDir = Join-Path $repo 'build/test-suite'
$stampFile = Join-Path $stateDir 'stamp.json'
$timesFile = Join-Path $stateDir 'times.json'
$includeDirs = @((Join-Path $repo 'src/shared'), (Join-Path $repo 'src'), (Join-Path $PSScriptRoot 'tests'), $PSScriptRoot)
$fileCache = @{}
function Find-Named([string]$name) {
    if ($fileCache.ContainsKey($name)) { return $fileCache[$name] }
    $found = $null
    foreach ($dir in $includeDirs) {
        $candidate = Join-Path $dir $name
        if (Test-Path -LiteralPath $candidate -PathType Leaf) { $found = (Resolve-Path -LiteralPath $candidate).Path; break }
    }
    $fileCache[$name] = $found
    $found
}
$inputCache = @{}
$textCache = @{}
function Get-Inputs($entry) {
    if ($inputCache.ContainsKey($entry.Script)) { return $inputCache[$entry.Script] }
    $seen = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
    $texts = [Text.StringBuilder]::new()
    $queue = [Collections.Generic.Queue[string]]::new()
    $queue.Enqueue((Join-Path $PSScriptRoot $entry.Script))
    while ($queue.Count) {
        $file = $queue.Dequeue()
        if (-not $seen.Add($file)) { continue }
        $text = [IO.File]::ReadAllText($file)
        [void]$texts.AppendLine($text)
        # Every file name the script or a fixture names, and every #include "...".
        foreach ($m in [regex]::Matches($text, '[A-Za-z0-9_\-]+\.(?:cpp|h|hpp|inc|py|ps1|cfg|txt|json|odf|inf)\b')) {
            $path = Find-Named $m.Value
            if ($path -and -not $seen.Contains($path)) { $queue.Enqueue($path) }
        }
    }
    $inputCache[$entry.Script] = $seen
    $textCache[$entry.Script] = $texts.ToString()
    $seen
}
function Get-Stamp([string]$path) {
    $info = [IO.FileInfo]::new($path)
    '{0}:{1}' -f $info.Length, $info.LastWriteTimeUtc.Ticks
}
# Every file of the repository but build output, packages, references and Git.
function Get-TreeStamp {
    $map = @{}
    $root = $repo.TrimEnd('\') + '\'
    foreach ($f in [IO.Directory]::EnumerateFiles($repo)) { $map[$f.Substring($root.Length)] = Get-Stamp $f }
    foreach ($dir in [IO.Directory]::EnumerateDirectories($repo)) {
        if (@('build', 'dist', 'reference', '.git', '.vs') -contains [IO.Path]::GetFileName($dir)) { continue }
        foreach ($f in [IO.Directory]::EnumerateFiles($dir, '*', [IO.SearchOption]::AllDirectories)) { $map[$f.Substring($root.Length)] = Get-Stamp $f }
    }
    $map
}
$treeStamp = $null

# The tree as this run starts; a green run keeps it as the next run's base.
$treeStamp = Get-TreeStamp
if ($Affected -or $List) {
    $stamp = @{}
    if (Test-Path -LiteralPath $stampFile) {
        (Get-Content -LiteralPath $stampFile -Raw | ConvertFrom-Json).PSObject.Properties | ForEach-Object { $stamp[$_.Name] = $_.Value }
    }
    # Changed, new and removed files since then.
    $changed = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
    foreach ($k in $treeStamp.Keys) { if (-not $stamp.ContainsKey($k) -or $stamp[$k] -ne $treeStamp[$k]) { [void]$changed.Add($k) } }
    foreach ($k in $stamp.Keys) { if (-not $treeStamp.ContainsKey($k)) { [void]$changed.Add($k) } }
    # Data files (outside src\ and tools\) also reach the scripts that name their folder.
    $folders = @{}
    foreach ($k in $changed) {
        if ($k -match '^(src|tools)\\') { continue }
        $parent = Split-Path $k -Parent
        $leaf = if ($parent) { Split-Path $parent -Leaf } else { $k }
        if (-not $folders.ContainsKey($leaf)) { $folders[$leaf] = $k }
    }
    if ($stamp.Count) { Write-Host ("{0} files changed since the last green run." -f $changed.Count) }
    $chosen = [Collections.Generic.List[object]]::new()
    foreach ($entry in $entries) {
        $why = $null
        if (-not $stamp.Count) { $why = 'no green run recorded' }
        elseif ($kWIDE -contains $entry.Script) { $why = 'reads whole folders' }
        else {
            foreach ($file in (Get-Inputs $entry)) {
                $key = $file.Substring($repo.Length + 1)
                if ($changed.Contains($key)) { $why = "changed $key"; break }
            }
            if (-not $why) {
                $text = $textCache[$entry.Script]
                foreach ($leaf in $folders.Keys) {
                    if ($text.IndexOf($leaf, [StringComparison]::OrdinalIgnoreCase) -ge 0) { $why = "names $leaf ($($folders[$leaf]))"; break }
                }
            }
        }
        if ($why) { $chosen.Add($entry); Write-Host ("affected {0,-36} {1}" -f $entry.Id, $why) }
    }
    Write-Host ("{0} of {1} scripts affected since the last green run." -f $chosen.Count, $entries.Count)
    if ($List) { return }
    $entries = @($chosen)
    if (-not $entries.Count) { Write-Host 'PASS: tactical orders verification suite (nothing affected).'; return }
}

# ---- the MSVC environment once ------------------------------------------------------------
$work = Join-Path ([IO.Path]::GetTempPath()) ('VRV-suite-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
$savedVcvars = $env:VCVARS
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        if (Test-Path -LiteralPath $vswhere) {
            $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
            if ($vs) { $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat' }
        }
    }
    if ($vcvars -and (Test-Path -LiteralPath $vcvars) -and -not $env:VSCMD_VER) {
        $lines = & $env:ComSpec /d /c "call `"$vcvars`" >nul 2>&1 && set"
        if ($LASTEXITCODE) { throw "MSVC environment failed: $vcvars" }
        foreach ($line in $lines) {
            $eq = $line.IndexOf('=')
            if ($eq -gt 0) { [Environment]::SetEnvironmentVariable($line.Substring(0, $eq), $line.Substring($eq + 1)) }
        }
        $shim = Join-Path $work 'vcvars32.bat'
        [IO.File]::WriteAllText($shim, "@if defined VRV_SUITE_MSVC if defined VSCMD_VER exit /b 0`r`n@call `"$vcvars`" %*`r`n", [Text.Encoding]::ASCII)
        $env:VRV_SUITE_MSVC = '1'
        $env:VCVARS = $shim
    }

    # ---- schedule ---------------------------------------------------------------------------
    $times = @{}
    if (Test-Path -LiteralPath $timesFile) {
        (Get-Content -LiteralPath $timesFile -Raw | ConvertFrom-Json).PSObject.Properties | ForEach-Object { $times[$_.Name] = [double]$_.Value }
    }
    if ($Jobs -le 0) { $Jobs = [Environment]::ProcessorCount }
    if ($Serial) { $Jobs = 1 }
    $groupOf = @{}
    for ($g = 0; $g -lt $kSERIAL.Count; ++$g) { foreach ($s in $kSERIAL[$g]) { $groupOf[$s] = $g } }
    $index = @{}
    for ($i = 0; $i -lt $entries.Count; ++$i) { $index[$entries[$i].Id] = $i }
    $pending = [Collections.Generic.List[object]]::new()
    $ordered = if ($Serial) { $entries } else {
        $entries | Sort-Object @{ Expression = { if ($times.ContainsKey($_.Id)) { -$times[$_.Id] } else { -1e9 } } }, @{ Expression = { $index[$_.Id] } }
    }
    foreach ($e in $ordered) { $pending.Add($e) }
    $pwsh = (Get-Process -Id $PID).Path
    $running = [Collections.Generic.List[object]]::new()
    $busyGroups = [Collections.Generic.HashSet[int]]::new()
    $results = [Collections.Generic.List[object]]::new()
    $failed = $null
    $clock = [Diagnostics.Stopwatch]::StartNew()

    function Start-Entry($entry) {
        $n = $results.Count + $running.Count
        $out = Join-Path $work ('{0:d2}-{1}.out' -f $index[$entry.Id], $entry.Script)
        $err = Join-Path $work ('{0:d2}-{1}.err' -f $index[$entry.Id], $entry.Script)
        $argv = @('-NonInteractive', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', ('"{0}"' -f (Join-Path $PSScriptRoot $entry.Script))) + $entry.Args
        $p = Start-Process -FilePath $pwsh -ArgumentList $argv -WorkingDirectory $repo -NoNewWindow -PassThru `
            -RedirectStandardOutput $out -RedirectStandardError $err
        [pscustomobject]@{ Entry = $entry; Process = $p; Handle = $p.Handle; Out = $out; Err = $err; Watch = [Diagnostics.Stopwatch]::StartNew() }
    }
    function Read-SuiteOutput([string]$File) {
        for ($attempt = 0; ; ++$attempt) {
            try { return [IO.File]::ReadAllText($File).TrimEnd() }
            catch {
                $failure = $_.Exception.GetBaseException()
                if ($failure -isnot [IO.IOException] -or ($failure.HResult -band 0xffff) -notin @(32, 33) -or $attempt -ge 40) { throw }
                # A redirected handle can remain open briefly after the test process exits.
                Start-Sleep -Milliseconds 50
            }
        }
    }
    function Show-Result($r, [bool]$full) {
        Write-Host ('--- {0}: {1} in {2:n1} s' -f $r.Entry.Id, $(if ($r.Exit) { "FAIL (exit $($r.Exit))" } else { 'PASS' }), $r.Seconds)
        foreach ($file in @($r.Out, $r.Err)) {
            if (-not (Test-Path -LiteralPath $file)) { continue }
            $text = Read-SuiteOutput $file
            if ($text) { Write-Host $text }
        }
    }

    while ($pending.Count -or $running.Count) {
        # Start what may start.
        if (-not $failed -or $NoFailFast) {
            for ($i = 0; $i -lt $pending.Count -and $running.Count -lt $Jobs; ) {
                $e = $pending[$i]
                $g = if ($groupOf.ContainsKey($e.Script)) { $groupOf[$e.Script] } else { -1 }
                if ($g -ge 0 -and $busyGroups.Contains($g)) { ++$i; continue }
                if ($g -ge 0) { [void]$busyGroups.Add($g) }
                $running.Add((Start-Entry $e))
                $pending.RemoveAt($i)
            }
        } elseif ($pending.Count) { $pending.Clear() }
        if (-not $running.Count) { break }
        # Wait for one to end.
        $done = -1
        while ($done -lt 0) {
            for ($i = 0; $i -lt $running.Count; ++$i) { if ($running[$i].Process.HasExited) { $done = $i; break } }
            if ($done -lt 0) { Start-Sleep -Milliseconds 100 }
        }
        $r = $running[$done]
        $running.RemoveAt($done)
        $r.Process.WaitForExit()
        $r.Watch.Stop()
        $g = if ($groupOf.ContainsKey($r.Entry.Script)) { $groupOf[$r.Entry.Script] } else { -1 }
        if ($g -ge 0) { [void]$busyGroups.Remove($g) }
        $res = [pscustomobject]@{ Entry = $r.Entry; Exit = $r.Process.ExitCode; Seconds = $r.Watch.Elapsed.TotalSeconds; Out = $r.Out; Err = $r.Err }
        $results.Add($res)
        if ($res.Exit) {
            if (-not $failed) { $failed = $res }
            if (-not $NoFailFast) {
                # A process already gone makes taskkill write to stderr, which 'Stop' would turn
                # into a throw here, before the failed script is named.
                foreach ($other in $running) { try { & taskkill /T /F /PID $other.Process.Id 2>&1 | Out-Null } catch {} }
                foreach ($other in $running) { $other.Process.WaitForExit() }
                $running.Clear()
                $pending.Clear()
            }
        } else {
            Show-Result $res $true
        }
    }
    $clock.Stop()

    # Times for the next schedule (only measured ones replace older values).
    foreach ($r in $results) { if (-not $r.Exit) { $times[$r.Entry.Id] = [math]::Round($r.Seconds, 1) } }
    New-Item -ItemType Directory -Force -Path $stateDir | Out-Null
    $times | ConvertTo-Json | Set-Content -LiteralPath $timesFile -Encoding utf8

    Write-Host ''
    Write-Host ('Suite: {0} of {1} scripts in {2:n1} s with {3} at a time; slowest:' -f $results.Count, $entries.Count, $clock.Elapsed.TotalSeconds, $Jobs)
    foreach ($r in ($results | Sort-Object Seconds -Descending | Select-Object -First 8)) {
        Write-Host ('  {0,7:n1} s  {1}' -f $r.Seconds, $r.Entry.Id)
    }
    if ($failed) {
        foreach ($r in $results) { if ($r.Exit -and $r -ne $failed) { Show-Result $r $true } }
        Show-Result $failed $true
        $skipped = $entries.Count - $results.Count
        Write-Host ("FAIL: {0} (exit {1}); {2} scripts not run (fail-fast; -NoFailFast runs all)." -f $failed.Entry.Id, $failed.Exit, $skipped)
        exit 1
    }
    # A green full run, or a green affected run (every script a change reaches
    # was in it), keeps the tree as it started as the base of -Affected.
    if (-not $Only -and (-not $Affected -or (Test-Path -LiteralPath $stampFile))) {
        $sorted = [ordered]@{}
        foreach ($k in ($treeStamp.Keys | Sort-Object)) { $sorted[$k] = $treeStamp[$k] }
        $sorted | ConvertTo-Json | Set-Content -LiteralPath $stampFile -Encoding utf8
    }
    Write-Host 'PASS: tactical orders verification suite.'
} finally {
    $env:VCVARS = $savedVcvars
    Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue
}
