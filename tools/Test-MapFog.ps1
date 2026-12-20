<# Fog of war on the map radar (src/shared/EngineMapFog.h; T-1096): the pixel
under a world point, what a unit's sight clears, the darkening of ground
never seen (Fog unseen %) and seen before (Fog seen %), and that nothing is
patched outside 2.0.185. The callers must feed it: the Routes page holds its
four settings, GamePrefsHost reads them and gathers the friendly eyes only
when the map is repainted, HudTunerHost follows it every UI tick and DllBase
gives the builder's call back at the mission's end. #>
[CmdletBinding()]
param([string]$FogSource)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-map-fog-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	# -FogSource tests another EngineMapFog.h (the regression's red run).
	$include = "/I`"$repo/src/shared`""
	if ($FogSource) {
		$alt = Join-Path $work 'alt'
		New-Item -ItemType Directory -Path $alt | Out-Null
		Copy-Item -LiteralPath $FogSource -Destination (Join-Path $alt 'EngineMapFog.h')
		$include = "/I`"$alt`" $include"
	}
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'mapfog.exe'
		$runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $include /Fe:`"$exe`" /Fo:`"$work/mapfog.obj`" `"$PSScriptRoot/tests/MapFogTests.cpp`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'Map fog fixture did not compile.' }
		& $exe
		if ($LASTEXITCODE) { throw 'Map fog fixture failed.' }
	}
	# T-1109: the "FOG1" save tail round trip and its malformed/network cases.
	$bzcc = if ($env:BZCC_DIR) { $env:BZCC_DIR } else { 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R' }
	$saveinclude = "$include /I`"$bzcc`""
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'mapfogsave.exe'
		$runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $saveinclude /Fe:`"$exe`" /Fo:`"$work/mapfogsave.obj`" `"$PSScriptRoot/tests/MapFogSaveTests.cpp`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'Map fog save fixture did not compile.' }
		& $exe
		if ($LASTEXITCODE) { throw 'Map fog save fixture failed.' }
	}
	$strip = { param($path) ([IO.File]::ReadAllLines((Join-Path $repo $path)) | ForEach-Object { ($_ -split '//', 2)[0] }) -join "`n" }
	$fog = & $strip 'src/shared/EngineMapFog.h'
	foreach ($rva in @('kCALL = 0x1a7530', 'kBEGIN = 0x2c1fa0, kEND = 0x2c20a0', 'kBITMAP = 0x4aa0d4', 'kREBUILD = 0x4aa0c2', 'kDRAW_TEST = 0x1a7bbf')) {
		if (-not $fog.Contains($rva)) { throw "EngineMapFog.h lost the 2.0.185 address $rva." }
	}
	if (-not ($fog -match 'messages::VerifiedImage\(module\)')) { throw 'The fog must take the call only in the verified 2.0.185 image.' }
	$host_ = & $strip 'src/shared/GamePrefsHost.cpp'
	$follow = [regex]::Match($host_, '(?s)void FollowMapFog\(\)\s*\{.*?\n\}')
	if (-not $follow.Success) { throw 'GamePrefsHost must define FollowMapFog().' }
	foreach ($key in @('"rroute.fog"', '"rroute.fogunseen"', '"rroute.fogseen"', '"rroute.fogsight"', '"rroute.fogcheat"')) {
		if (-not $follow.Value.Contains("LiveValue($key)")) { throw "FollowMapFog must read $key." }
	}
	if (-not $follow.Value.Contains('vrv::cheats::State("game.cheat bzradar")')) { throw 'FollowMapFog must read the game.cheat bzradar cheat state.' }
	if (-not ($follow.Value -match 'vrv::mapfog::Enabled\(settingOn, local, bzradar == 1, cheatClearsFog\)') -or -not $follow.Value.Contains('const bool settingOn = LiveValue("rroute.fog") != 0.0f;')) { throw 'FollowMapFog must apply the bzradar Cheat fog off rule.' }
	if (-not ($follow.Value -match '(?s)fog\.Tick\(.*GetAllGameObjectHandles')) { throw 'FollowMapFog must gather the eyes inside the repaint only.' }
	if (-not ($follow.Value -match 'IsTeamAllied\(local,\s*team\)')) { throw 'Allies must clear the fog too.' }
	if (-not ($follow.Value -match '!fog\.Installed\(\)\s*&&\s*!want\.on')) { throw 'The builder call must not be taken while the fog is off.' }
	# T-1103: each eye clears as far as its radar reaches, read once per ODF.
	if (-not ($follow.Value -match 'eyes\.push_back\(\{\s*p\.x,\s*p\.z,\s*reach\(h,\s*craft\)\s*\}\)')) { throw 'Every eye must carry its radar reach.' }
	if (-not ($follow.Value -match '(?s)reaches\.find\(name\).*vrv::mapfog::RadarRange\(cls,\s*craft,\s*false,\s*read\).*reaches\.emplace')) { throw 'The radar reach is read from the ODF once and cached by ODF.' }
	if (-not ($follow.Value -match 'GetObjInfo\(h,\s*Get_GOClass,\s*cls\)')) { throw 'The radar block follows the object class.' }
	if (-not ($follow.Value -match 'morph\s*&&\s*IsDeployed\(h\)')) { throw 'A deployed morph tank uses its deployed radar.' }
	if (-not ($fog -match 'field_\.Reveal\(f,\s*e\.x,\s*e\.z,\s*Sight\(e,\s*settings_\)\)')) { throw 'The fog must clear each eye by its own sight.' }
	# T-1105: the frame from the map's bounds (the cockpit radar), the explored
	# map kept across MapRadar_Init's new bitmaps and in the save.
	if (-not $fog.Contains('kBOUNDS = 0x483dd8')) { throw 'EngineMapFog.h lost the map bounds address 0x483dd8.' }
	if (-not ($fog -match '(?s)bool Frame_\(mapfog::Frame &f\)\s*\{.*?BoundsFrame\(bounds\[3\],\s*bounds\[2\],\s*bounds\[1\],\s*bounds\[0\]')) { throw 'The frame must come from the map bounds first.' }
	if ($fog -match 'bitmap != sourceBitmap_ && sourceBitmap_\) field_\.Reset') { throw 'A new map picture of the same mission must keep what was seen.' }
	if (-not ($fog -match '(?s)field_\.Reset\(f\.w,\s*f\.h\);\s*ApplyPending\(\);')) { throw 'A loaded explored map joins the field once it has its size.' }
	if (-not ($follow.Value -match '(?s)fog\.Team\(local\);.*fog\.Tick\(') -or -not $follow.Value.Contains('fog.TakeRestore(pixels, savedTeam)')) { throw 'FollowMapFog must name the local team and report the restore.' }
	$save = & $strip 'src/shared/MapFogSave.h'
	if (-not ($save -match 'kSAVE_TAG = 0x31474f46') -or -not $save.Contains('fog.Snapshot()') -or -not $save.Contains('fog.Restore(std::move(data))')) { throw 'MapFogSave.h must write and read the FOG1 block.' }
	# T-1106 (audit VI, wave XI): a network join must not carry the host's explored map to other players.
	if (-not ($save -match 'std::vector<std::int32_t> data = network \? std::vector<std::int32_t>\(\) : fog\.Snapshot\(\);') -or -not $save.Contains('const bool network = IsNetworkOn();')) { throw 'MapFogSave.h must write an empty FOG1 block in a network game.' }
	$director = & $strip 'src/shared/CpuDirector.cpp'
	if (-not $director.Contains('#include "MapFogSave.h"') -or -not $director.Contains('ret = ret && vrv::mapfog::SaveBlock();')) { throw 'CpuDirector must save the explored map after regen.' }
	$baseText = & $strip 'src/shared/DllBase.cpp'
	if (-not ($baseText -match '(?s)fog\.Repaints\(\).*vrv::mapfog::fog\.Remove\(\)')) { throw 'DllBase must log the repaints before giving the call back.' }
	$tuner = & $strip 'src/shared/HudTunerHost.cpp'
	if (-not $tuner.Contains('vrv::gameprefs::FollowMapFog();')) { throw 'HudTunerHost must follow the fog every UI tick.' }
	$base = & $strip 'src/shared/DllBase.cpp'
	if (-not $base.Contains('vrv::mapfog::fog.Remove()')) { throw 'DllBase must give the builder call back at the mission end.' }
	$prefs = & $strip 'src/shared/GamePrefs.h'
	if (-not ($prefs -match '"rroute\.fog",\s*kSWITCH,\s*kLIVE,\s*19,\s*0,\s*12,\s*SET_SWITCH,\s*0,\s*1,\s*1\s*\}')) { throw 'Fog of war is a switch on the Routes page, on by default.' }
	if (-not ($prefs -match '"rroute\.fogcheat",\s*kSWITCH,\s*kLIVE,\s*19,\s*0,\s*16,\s*SET_SWITCH,\s*0,\s*1,\s*1\s*\}')) { throw 'Cheat fog off is a switch on the Routes page, on by default.' }
	if (-not ($prefs -match '"rroute\.fogunseen",\s*kNUMBER,\s*kLIVE,\s*19,\s*0,\s*13,\s*SET_PERCENT,\s*0,\s*100,\s*75\s*\}')) { throw 'Fog unseen % is 0..100, default 75.' }
	if (-not ($prefs -match '"rroute\.fogseen",\s*kNUMBER,\s*kLIVE,\s*19,\s*0,\s*14,\s*SET_PERCENT,\s*0,\s*100,\s*35\s*\}')) { throw 'Fog seen % is 0..100, default 35.' }
	if (-not ($prefs -match '"rroute\.fogsight",\s*kNUMBER,\s*kLIVE,\s*19,\s*0,\s*15,\s*SET_RANGE,\s*50,\s*2000,\s*250\s*\}')) { throw 'Fog sight m is 50..2000, default 250.' }
	Write-Host 'PASS: map radar fog of war, its settings and wiring.'
} finally {
	if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
