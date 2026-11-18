<#
.SYNOPSIS
Exercises IA/MPI generation from conflicting source defaults and the MPI
launcher's non-executing plan. Does not start a game or contact Steam.
#>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
# Imported player defaults may deliberately differ between IA and MPI.
# Check generation against the configured input, not historical zero values.
$presetAst = [scriptblock]::Create([IO.File]::ReadAllText((Join-Path $PSScriptRoot 'VrvDefaults.psd1'))).Ast
$preset = $presetAst.EndBlock.Statements[0].PipelineElements[0].Expression.SafeGetValue()
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-preset-' + [guid]::NewGuid().ToString('N'))
$script:checks = 0
function Assert([bool]$Condition, [string]$Message) {
    $script:checks++
    if (-not $Condition) { throw $Message }
}
function Read-Section([string]$Path, [string]$Name) {
    $values = @{}; $section = ''
    foreach ($line in [IO.File]::ReadAllLines($Path)) {
        if ($line -match '^\[([^\]]+)\]') { $section = $Matches[1] }
        elseif ($section -ieq $Name -and $line -match '^\s*([^=\s]+)\s*=\s*(.*)$') {
            $key = $Matches[1]; $value = $Matches[2]; $quoted = $false
            for ($i = 0; $i -lt $value.Length; $i++) {
                if ($value[$i] -eq '"') { $quoted = -not $quoted; continue }
                if (-not $quoted -and ($value[$i] -eq ';' -or ($value[$i] -eq '/' -and $i + 1 -lt $value.Length -and $value[$i + 1] -eq '/'))) {
                    $value = $value.Substring(0, $i); break
                }
            }
            $value = $value.Trim().Trim('"')
            Assert (-not $values.ContainsKey($key)) "Duplicate $Name setting $key in $Path."
            $values[$key] = $value
        }
    }
    return $values
}
try {
    $source = Join-Path $work 'source'; $ia = Join-Path $work 'ia'
    $game = Join-Path $work 'Game [VRV] & test'
    $mpi = Join-Path $game 'VRV\Core\Missions\Multiplayer\VRV MPI'
    New-Item -ItemType Directory -Path $source -Force | Out-Null
    $before = @{}
    foreach ($layout in @('team', 'ffa')) {
        $teamplay = [int]($layout -eq 'team')
        $mapName = if ($teamplay) { 'aztec_team' } else { 'ffa_map' }
        $assetCheck = if ($teamplay) { 'STvsrcheck.odf' } else { 'custom_map_check.odf' }
        $inf = @"
[DESCRIPTION]
missionName = "$mapName"
mapTga = "preview.tga"
ivar3 = 99
[NetVars]
ivar3 = $teamplay
ivar7 = 3
ivar7 = 51
ivar12 = 0
ivar18 = 0
ivar22 = 0
ivar24 = 1
ivar26 = -1
ivar96 = 99
ivar104 = 105
svar3 = "Other_"
svar5 = "ivrecyplus"
svar8 = "$assetCheck"
ivar121 = 77
[Extra]
ivar7 = 42
svar3 = "Preserved_"
"@
        [IO.File]::WriteAllText((Join-Path $source "$mapName.inf"), $inf)
        [IO.File]::WriteAllText((Join-Path $source "$mapName.bzn"), "binarySave [1] = false`ndllName = strategy02.dll`nmsn_filename = $mapName.bzn`npathName = Player_1`npathName = Player_2`npathName = Enemy_6`n")
    }
    foreach ($file in Get-ChildItem -LiteralPath $source -File) { $before[$file.FullName] = (Get-FileHash -LiteralPath $file.FullName).Hash }
    $written = & (Join-Path $PSScriptRoot 'New-SkirmishMaps.ps1') -Source $source -OutDir $ia -MpiOutDir $mpi
    Assert ($written -eq 2) 'Both source layouts must produce IA and MPI entries.'
    foreach ($name in @('aztec_team', 'ffa_map')) {
        $net = Read-Section (Join-Path $mpi "$name.inf") 'NetVars'
        foreach ($pair in @(@('ivar7', '-1'), @('ivar12', '1'), @('ivar18', '3'), @('ivar22', '3'), @('ivar24', '0'),
            @('ivar26', '180'), @('svar3', 'VSR_'), @('svar5', 'ivrecy_vsr'), @('svar6', 'stratstartingvsr.odf'), @('ivar121', '77'))) {
            Assert ($net[$pair[0]] -eq $pair[1]) "$name MPI: wrong $($pair[0])."
        }
        Assert ($net.ivar3 -eq [string][int]($name -eq 'aztec_team')) "${name}: retain its teamplay layout."
        $expectedCheck = if ($name -eq 'aztec_team') { 'MPIVSRCheck.odf' } else { 'custom_map_check.odf' }
        Assert ($net.svar8 -eq $expectedCheck) "${name}: preload MPI assets while retaining a map-specific check list."
        Assert ($net.ivar2 -eq '5') "${name}: leave team slots for the computers."
        $extra = Read-Section (Join-Path $mpi "$name.inf") 'Extra'
        Assert ($extra.ivar7 -eq '42' -and $extra.svar3 -eq 'Preserved_') 'Do not replace another section.'
        $description = Read-Section (Join-Path $mpi "$name.inf") 'DESCRIPTION'
        Assert ($description.missionName -eq "[VRV MPI] $name" -and $description.mapTga -eq 'preview.tga') 'Keep the map metadata.'
        $instant = Read-Section (Join-Path $ia "$name\${name}_vrv.inf") 'DESCRIPTION'
        Assert ($instant.options_instant_bool21 -eq [string]$preset.Instant.options_instant_bool21 -and $instant.options_instant_int5 -eq [string]$preset.Instant.options_instant_int5) 'IA player and computer bonuses follow configured defaults.'
        Assert ($net.ivar23 -eq [string]$preset.NetVars.ivar23 -and $net.ivar24 -eq [string]$preset.NetVars.ivar24) 'MPI player and computer bonuses follow configured defaults.'
        Assert ($instant.options_instant_string0 -eq $net.svar3) 'IA and MPI must select the same AIP set.'
        Assert ($instant.options_instant_string1 -eq $net.svar5) 'IA and MPI must select the same human recycler.'
        Assert ($instant.options_instant_string2 -eq $preset.Instant.options_instant_string2 -and $net.svar12 -eq $preset.NetVars.svar12) 'IA and MPI retain their configured CPU recyclers.'
        Assert ($instant.options_instant_string3 -eq $net.svar6) 'IA and MPI must select the same starting list.'
        Assert ([double]$instant.options_instant_float1 -eq [int]$net.ivar26) 'IA and MPI must use the same first-plan delay.'
        Assert ($net.ivar96 -eq $instant.options_instant_int7) 'IA and MPI must choose the same computer #2 race.'
        Assert ($net.ivar104 -eq '0') 'Clear CPUs beyond the actual map capacity.'
    }
    foreach ($file in $before.Keys) { Assert ((Get-FileHash -LiteralPath $file).Hash -eq $before[$file]) 'Never modify a source map.' }
    # T-821: AI Commander and Concurrent scrap are separate session integers.
    $src = Join-Path (Split-Path $PSScriptRoot -Parent) 'src'
    $strat = [IO.File]::ReadAllText((Join-Path $src 'strategy\VRVStrat.cpp'))
    $boot = [IO.File]::ReadAllText((Join-Path $src 'shared\WorkshopBootstrap.cpp'))
    $runtime = [IO.File]::ReadAllText((Join-Path $src 'shared\RuntimeData.h'))
    $m = [regex]::Match($strat, 's\.AiCommander\s*=\s*\(GetVarItemInt\("network\.session\.(ivar\d+)"\)')
    Assert $m.Success 'VRVStrat.cpp: AI Commander must read one session integer.'
    $aiVar = $m.Groups[1].Value
    Assert ($aiVar -eq 'ivar124') 'AI Commander keeps ivar124 (docs/CONTROLS.md, AI_Unit''s shell).'
    $m = [regex]::Match($boot, '(?s)bool ParallelScrapWanted\(\)\s*\{.*?IsNetworkOn\(\)\)\s*return\s+GetVarItemInt\(([^)]+)\)')
    Assert $m.Success 'WorkshopBootstrap.cpp: Concurrent scrap must read a session integer in a network game.'
    $reader = $m.Groups[1].Value.Trim()
    $scrapName = $null
    if ($reader -match '^"network\.session\.(ivar\d+)"$') { $scrapVar = $Matches[1] }
    else {
        $scrapName = ($reader -split '::')[-1]
        $c = [regex]::Match($runtime, [regex]::Escape($scrapName) + '\[\]\s*=\s*"network\.session\.(ivar\d+)"')
        Assert $c.Success "RuntimeData.h must define $scrapName."
        $scrapVar = $c.Groups[1].Value
    }
    Assert ($scrapVar -ne $aiVar) "Concurrent scrap and AI Commander both read network.session.$aiVar."
    $index = [int]($scrapVar -replace 'ivar', '')
    # 0..127 are the host's settings (128+ are per-player blocks, engine 0x1d7e83).
    # Taken: stock 0-49 and 63, VSR 50, 53-55, 60, 67-104, 115, 117-121, 127,
    # VRV 105-114, 122-124, FE: Remastered 116, 125, 126, Stock Expansion 123-127.
    $taken = @(0..50) + @(53, 54, 55, 60, 63) + @(67..127)
    Assert ($index -ge 0 -and $index -le 127 -and $taken -notcontains $index) "Concurrent scrap's $scrapVar is not a free host session integer."
    $roll = [regex]::Match($runtime, '(?s)inline std::string ProjectMpiStatsRoll\(.*?\n\}')
    Assert $roll.Success 'RuntimeData.h: ProjectMpiStatsRoll is missing.'
    $writesScrap = $roll.Value.Contains("network.session.$scrapVar ") -or ($scrapName -and $roll.Value.Contains($scrapName))
    Assert $writesScrap "The MPI NOW roll must write $scrapVar, the integer the mission reads."
    Assert (-not $roll.Value.Contains("network.session.$aiVar ")) 'The MPI NOW roll must leave AI Commander to the session.'
    foreach ($key in $preset.NetVars.Keys) { Assert ($key -ne $scrapVar) "Map NetVars must not preset Concurrent scrap ($scrapVar)." }
    # T-739: Enhance AI weapons is its own free host integer: Strategy02 reads
    # the one the MPI NOW roll writes, apart from AI Commander and the scrap switch.
    $m = [regex]::Match($strat, 's\.EnhanceAIWeapons\s*=\s*\(GetVarItemInt\("network\.session\.(ivar\d+)"\)')
    Assert $m.Success 'VRVStrat.cpp: Enhance AI weapons must read one session integer.'
    $weaponsVar = $m.Groups[1].Value
    $c = [regex]::Match($runtime, 'kMpiEnhanceWeaponsVar\[\]\s*=\s*"network\.session\.(ivar\d+)"')
    Assert ($c.Success -and $c.Groups[1].Value -eq $weaponsVar) "RuntimeData.h kMpiEnhanceWeaponsVar must name $weaponsVar, the integer Strategy02 reads."
    Assert ($weaponsVar -ne $aiVar -and $weaponsVar -ne $scrapVar -and $weaponsVar -ne 'ivar122' -and $weaponsVar -ne 'ivar123') "Enhance AI weapons shares $weaponsVar with another setting."
    $index = [int]($weaponsVar -replace 'ivar', '')
    Assert ($index -ge 0 -and $index -le 127 -and $taken -notcontains $index) "Enhance AI weapons' $weaponsVar is not a free host session integer."
    Assert ($roll.Value.Contains('kMpiEnhanceWeaponsVar') -and $roll.Value.Contains('enhanceaiweapons?1:0')) 'The MPI NOW roll must write the Enhance AI weapons choice.'
    foreach ($key in $preset.NetVars.Keys) { Assert ($key -ne $weaponsVar) "Map NetVars must not preset Enhance AI weapons ($weaponsVar)." }
    $prep = [IO.File]::ReadAllText((Join-Path $src 'shared\MapPreparation.cpp'))
    Assert ([regex]::IsMatch($prep, '(?s)ProjectMpiStatsRoll\(.*?"concurrentextractor".*?"enhanceaiweapons"\)\.c_str\(\)\)==1\)\);')) 'MapPreparation.cpp: the MPI NOW trip must pass the slot''s Enhance AI weapons to the roll.'
    $preloadSource = Join-Path $work 'preload-source'
    New-Item -ItemType Directory -Path $preloadSource | Out-Null
    $preloadCases = @(
        @('empty', '""', 'MPIVSRCheck.odf'),
        @('absent', $null, 'MPIVSRCheck.odf'),
        @('stock', '"sTvSrChEcK" ; stock list', 'MPIVSRCheck.odf'),
        @('custom', '"custom/path/check.odf" ; map assets', 'custom/path/check.odf'),
        @('mpi', '"MPIVSRCheck.odf"', 'MPIVSRCheck.odf')
    )
    foreach ($case in $preloadCases) {
        $name = $case[0]
        $assetLine = if ($null -eq $case[1]) { '' } else { "svar8 = $($case[1])" }
        [IO.File]::WriteAllText((Join-Path $preloadSource "$name.bzn"), "binarySave [1] = false`ndllName = strategy02.dll`nPlayer_1 Enemy_6`n")
        [IO.File]::WriteAllText((Join-Path $preloadSource "$name.inf"), "[DESCRIPTION]`nmissionName = $name`n[NetVars]`n$assetLine`n")
    }
    $preloadMpi = Join-Path $work 'preload-mpi'
    $preloadNative = Join-Path $work 'preload-native'
    $null = & (Join-Path $PSScriptRoot 'New-SkirmishMaps.ps1') -Source $preloadSource -OutDir (Join-Path $work 'preload-ia') -MpiOutDir $preloadMpi
    $null = & (Join-Path $PSScriptRoot 'New-SkirmishMaps.ps1') -Source $preloadSource -OutDir $preloadNative -ReuseSourceMap -CatalogueOutDir (Join-Path $work 'preload-markers')
    foreach ($case in $preloadCases) {
        $name = $case[0]
        $legacy = Read-Section (Join-Path $preloadMpi "$name.inf") 'NetVars'
        $native = Read-Section (Join-Path $preloadNative "$name/$name.inf") 'NetVars'
        Assert ($legacy.svar8 -ceq $case[2] -and $native.svar8 -ceq $case[2]) "Preload case ${name}: legacy and native descriptions must retain the correct asset list."
    }
    $first = (Get-FileHash -LiteralPath (Join-Path $mpi 'aztec_team.inf')).Hash
    $null = & (Join-Path $PSScriptRoot 'New-SkirmishMaps.ps1') -Source $source -OutDir $ia -MpiOutDir $mpi
    Assert ((Get-FileHash -LiteralPath (Join-Path $mpi 'aztec_team.inf')).Hash -eq $first) 'Regeneration must be deterministic.'
    [IO.File]::WriteAllText((Join-Path $game 'battlezone2.exe'), 'fixture, never executed')
    $plan = & (Join-Path $PSScriptRoot 'Start-VrvMpi.ps1') -BzDir $game -Password 'test_123' -PlanOnly
    Assert ($plan.Map -eq 'aztec_team') 'Prefer the generated Aztec map for the initial lobby.'
    Assert ($plan.Arguments -eq '/nointro /config VRV.cfg') 'Use the VRV profile and shell.'
    Assert ($plan.Commands[0] -eq 'network.lanonly 0') 'Open Internet mode.'
    Assert ($plan.Commands -contains 'network.session.password test_123') 'Apply the password before creating the session.'
    Assert ([array]::IndexOf($plan.Commands, 'network.session.password test_123') -lt [array]::IndexOf($plan.Commands, 'network.session.create')) 'Password order.'
    Assert ($plan.Commands -contains 'network.session.svar0 "aztec_team.bzn"') 'Select a generated MPI preset.'
    $failure = $null
    try { & (Join-Path $PSScriptRoot 'Start-VrvMpi.ps1') -BzDir $game -Password 'x;quit' -PlanOnly } catch { $failure = $_ }
    Assert ($null -ne $failure) 'Reject console command injection before launching.'
    Write-Host "PASS: $script:checks IA/MPI preset, source preservation and launcher-plan checks."
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-preset-*') { throw 'Unexpected fixture cleanup path.' }
    if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
