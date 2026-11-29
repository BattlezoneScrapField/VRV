<# The editor's object lists (T-642): tools/New-EditorObjects.ps1 run over a
small stand-in of the installed packs (no file of theirs: names and unitName
only, written here). The FE:R Hadean and Cerberi rows stay as they were; VSR's
recycler-variant craft and buildings join the Vehicle and Building lists as
"VSR_<Race>_<unitName>", the name inherited through classLabel when the ODF has
none (VSR, FE:R or the game's ODFs), CPU copies, non-VSR names and ODFs outside
the recycler variants left out; a name two ODFs share carries the ODF (less its "vsr"), fitted to the list's 36 characters. The
checked-in vrv_editor_objects.txt is read the same way. Optional -Generator
runs another copy of the script (the red half of a regression pair). #>
[CmdletBinding()]
param([string]$Generator)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $Generator) { $Generator = Join-Path $PSScriptRoot 'New-EditorObjects.ps1' }
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: Editor objects: $Text" }; $script:checks++ }
$checks = 0
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-editor-objects-' + [guid]::NewGuid().ToString('N'))
function Odf([string]$Path, [string]$Body) {
	$full = Join-Path $work $Path
	New-Item -ItemType Directory -Force -Path (Split-Path $full -Parent) | Out-Null
	[IO.File]::WriteAllText($full, $Body, [Text.Encoding]::ASCII)
}
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$ws = 'ws'
	# FE:R packs: one vehicle, building and powerup per race.
	Odf "$ws\2785542655\Hadean\evtank.odf" "[GameObjectClass]`r`nunitName = `"Xares`"`r`n"
	Odf "$ws\2785542655\Hadean\ebrecy.odf" "[GameObjectClass]`r`nunitName = `"Procreator`"`r`n"
	Odf "$ws\2785542655\Hadean\apammo.odf" "[GameObjectClass]`r`nunitName = `"Ammo`"`r`n"
	Odf "$ws\2785542655\Hadean\epshld.odf" "[GameObjectClass]`r`n"
	Odf "$ws\2814914461\Cerberi\cvtank.odf" "[GameObjectClass]`r`nunitName = `"Krul`"`r`n"
	Odf "$ws\2814914461\Cerberi\cbrecy.odf" "[GameObjectClass]`r`nunitName = `"Foundry`"`r`n"
	Odf "$ws\2814914461\Cerberi\cpammo.odf" "[GameObjectClass]`r`nunitName = `"Cell`"`r`n"
	# The game's own ODFs VSR's inherit from.
	Odf 'res\baked\ISDF\vehicles\ivtank.odf' "[GameObjectClass]`r`nunitName = `"Tank`"`r`n"
	Odf 'res\baked\Scion\buildings\fbkiln.odf' "[GameObjectClass]`r`nunitName = `"Kiln`"`r`n"
	# VSR Standard (3532748119) and Experimental/Plus (1325933293).
	$std = "$ws\3532748119\Recycler_Variants\Standard"
	Odf "$std\ISDF\Vehicles\ivtank_vsr.odf" "[GameObjectClass]`r`nclassLabel = `"ivtank`"`r`n"
	Odf "$std\ISDF\Vehicles\ivtankcpu_vsr.odf" "[GameObjectClass]`r`nclassLabel = `"ivtank`"`r`n"
	Odf "$std\Scion\Buildings\fbkiln_vsr.odf" "[GameObjectClass]`r`nclassLabel = `"fbkiln`"`r`n"
	Odf "$std\Hadean\Vehicles\evtankf_vsr.odf" "[GameObjectClass]`r`nclassLabel = `"evtank`"`r`nunitName = `"Xares FS`"`r`n"
	Odf "$std\Hadean\Vehicles\evtanks_vsr.odf" "[GameObjectClass]`r`nclassLabel = `"evtank`"`r`n"
	$exp = "$ws\1325933293\VSR\Recycler Variants\Experimental"
	Odf "$exp\ISDF\Vehicles\ivtank_12xvsr.odf" "[GameObjectClass]`r`nclassLabel = `"ivtank_vsr`"`r`n"
	Odf "$exp\ISDF\Vehicles\ivloop_vsr.odf" "[GameObjectClass]`r`nclassLabel = `"ivloop_vsr`"`r`n"
	Odf "$std\Hadean\Vehicles\evrecy_vsr.odf" "[GameObjectClass]`r`nunitName = `"Procreator Vehicle`"`r`n"
	Odf "$exp\Hadean\Vehicles\evrecy_12xvsr.odf" "[GameObjectClass]`r`nclassLabel = `"evrecy_vsr`"`r`n"
	Odf "$exp\Cerberi\Buildings\cbrecy_vsr.odf" "[GameObjectClass]`r`nclassLabel = `"cbrecy`"`r`n"
	Odf "$exp\Cerberi\Vehicles\cvrecy.odf" "[GameObjectClass]`r`nunitName = `"Recycler`"`r`n"
	Odf "$exp\Hadean\Buildings\Portal\hbport_vsr.odf" "[GameObjectClass]`r`nunitName = `"Portal`"`r`n"
	Odf "$exp\ISDF\Buildings\Portal\PortalFx_I0.odf" "[GameObjectClass]`r`n"
	Odf "$ws\1325933293\VSR\Config\MPI\ivscout_vsr.odf" "[GameObjectClass]`r`nunitName = `"Scout`"`r`n"
    foreach ($race in 'i','f','e') { Odf "$ws\1325933293\VSR\Extras\Camera Pods\${race}vcamr_vsr.odf" "[GameObjectClass]`r`nclassLabel = `"camerapod_vsr`"`r`n" }
    Odf "$ws\1325933293\VSR\Extras\Camera Pods\camerapod_vsr.odf" "[GameObjectClass]`r`nunitName = `"Camera Pod`"`r`n"
	$out = Join-Path $work 'out'
	$run = @{ Workshop = (Join-Path $work $ws); OutDir = $out }
	# A generator from before VSR's rows has no -GameRes: it still runs, so the check below decides.
	if ((Get-Command $Generator).Parameters.ContainsKey('GameRes')) { $run.GameRes = Join-Path $work 'res' }
	& $Generator @run | Out-Null
	$rows = @(Get-Content -LiteralPath (Join-Path $out 'vrv_editor_objects.txt') | Where-Object { $_ -and $_ -notmatch '^//' })
	$fer = @('1|evtank|Hadean_Xares', '2|ebrecy|Hadean_Procreator', '4|apammo|Hadean_Ammo', '4|epshld|Hadean_epshld',
		'1|cvtank|Cerberi_Krul', '2|cbrecy|Cerberi_Foundry', '4|cpammo|Cerberi_Cell')
	Assert (($rows | Select-Object -First $fer.Count) -join ';' -ceq ($fer -join ';')) "FE:R rows changed: $($rows -join ';')"
	$vsr = @($rows | Select-Object -Skip $fer.Count)
	# The list shows about 36 characters: a row naming its ODF drops "vsr", then shortens the unit name.
	$want = @('1|evtanks_vsr|VSR_Hadean_Xares', '1|evtankf_vsr|VSR_Hadean_Xares FS',
		'1|evrecy_vsr|VSR_Hadean_Procreator (evrecy)', '1|evrecy_12xvsr|VSR_Hadean_Procreator (evrecy_12x)',
		'1|ivloop_vsr|VSR_ISDF_ivloop_vsr', '1|ivtank_12xvsr|VSR_ISDF_Tank (ivtank_12x)', '1|ivtank_vsr|VSR_ISDF_Tank (ivtank)',
		'2|cbrecy_vsr|VSR_Cerberi_Foundry', '2|hbport_vsr|VSR_Hadean_Portal', '2|fbkiln_vsr|VSR_Scion_Kiln',
        '1|ivrv_cam_pod|VSR_ISDF_Camera Pod (empty)', '1|fvrv_cam_pod|VSR_Scion_Camera Pod (empty)', '1|evrv_cam_pod|VSR_Hadean_Camera Pod (empty)')
	foreach ($w in $want) { Assert ($vsr -ccontains $w) "missing VSR row '$w' in: $($vsr -join ';')" }
	Assert ($vsr.Count -eq $want.Count) "unexpected VSR rows: $($vsr -join ';')"
	foreach ($gone in 'ivtankcpu_vsr', 'cvrecy', 'PortalFx_I0', 'portalfx_i0', 'ivscout_vsr') {
		Assert (-not ($rows | Where-Object { ($_ -split '\|')[1] -ceq $gone })) "$gone must not be listed"
	}
	$lastVehicle = -1; $firstBuilding = $vsr.Count
	for ($i = 0; $i -lt $vsr.Count; $i++) { if ($vsr[$i] -like '1|*') { $lastVehicle = $i } elseif ($i -lt $firstBuilding) { $firstBuilding = $i } }
	Assert ($lastVehicle -lt $firstBuilding) "VSR vehicles before buildings: $($vsr -join ';')"
	# The shipped list: every row valid for ProjectEditorObjects and VSR's in it.
	$shipped = @(Get-Content -LiteralPath (Join-Path $repo 'mod\Data\Config\Editor\vrv_editor_objects.txt') | Where-Object { $_ -and $_ -notmatch '^//' })
	$odfs = @{}
	foreach ($row in $shipped) {
		$p = $row -split '\|', 3
		Assert ($p.Count -eq 3 -and $p[0] -in '1', '2', '4' -and $p[1] -cmatch '^[a-z0-9_]{2,31}$' -and $p[2].Length -ge 1 -and $p[2].Length -le 48 -and
			$p[2] -cmatch '^[\x20-\x7E]+$' -and $p[2] -notmatch '["\\]') "invalid shipped row '$row'"
		Assert (-not $odfs.ContainsKey($p[1])) "shipped ODF listed twice: $($p[1])"
		Assert ($p[2] -notlike 'VSR_*' -or $p[2].Length -le 36) "shipped VSR row wider than the list: '$row'"
		$odfs[$p[1]] = $p[2]
	}
	foreach ($odf in 'ivtank_vsr', 'ivrecy_vsr', 'fvtank_vsr', 'evtank_vsr', 'cvtank_vsr', 'ibfact_vsr', 'fbkiln_vsr', 'evtank', 'cvtank', 'ivrv_cam_pod', 'fvrv_cam_pod', 'evrv_cam_pod') {
		Assert $odfs.ContainsKey($odf) "shipped list lacks $odf"
	}
	Assert ($odfs['ivtank_vsr'] -ceq 'VSR_ISDF_Tank (ivtank)' -and $odfs['fvtank_vsr'] -ceq 'VSR_Scion_Warrior') "shipped VSR labels: $($odfs['ivtank_vsr']) / $($odfs['fvtank_vsr'])"
    # Compile the real host helper with the SDK calls supplied by a fixture.
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),"#pragma once`n")
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if($vs) { $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat' }
    }
    if(-not $vcvars -or -not (Test-Path -LiteralPath $vcvars)) { throw 'MSVC Build Tools are required.' }
    foreach ($flags in '/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG') {
        $exe=Join-Path $work 'pods.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/pods.obj`" `"$PSScriptRoot/tests/EditorCameraPodsTests.cpp`" || exit /b 1`r`n")
        & $env:ComSpec /d /c $runner
        if ($LASTEXITCODE) { throw 'Editor Camera Pod fixture did not compile.' }
        & $exe
        if ($LASTEXITCODE) { throw 'Editor Camera Pod fixture failed.' }
    }
	Write-Host "PASS: $checks editor object list checks"
} finally {
	$resolved = [IO.Path]::GetFullPath($work)
	if ($resolved.StartsWith($tempRoot + '\VRV-editor-objects-', [StringComparison]::OrdinalIgnoreCase) -and (Test-Path -LiteralPath $resolved)) {
		Remove-Item -LiteralPath $resolved -Recurse -Force
	}
}
