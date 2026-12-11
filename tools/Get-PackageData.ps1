<#
.SYNOPSIS
Lists the reviewed VRV data files for both package builders.
.DESCRIPTION
Local imports are not release inputs. New owned data must be added here after
its origin is reviewed. This list works from a source archive without Git.

-OwnedMaps lists the owner's own vacuum34 map pack instead (mod\Data\Maps, an
ignored local input copied there by Sync-LocalMaps.ps1). Only the folders
named below and only each map's own files are listed; other maps in
mod\Data\Maps and stale copies under an old name stay local.
#>
[CmdletBinding()]
Param(
	[string]$SourceRoot = (Split-Path $PSScriptRoot -Parent),
	[switch]$DataOnly,
	[switch]$OwnedMaps,
	[switch]$OwnedSounds,
	# The folder -> map name list alone, for fixtures in a clone without the pack.
	[switch]$OwnedMapNames
)

$ErrorActionPreference = 'Stop'
$root = [IO.Path]::GetFullPath((Join-Path $SourceRoot 'mod'))

# Folder -> map name. Made by vacuum34, published with the native Workshop item.
$ownedMapList = [ordered]@{
	'Brave Lil Toaster' = 'braveliltoaster'
	'Gram' = 'gram'
	'Hard' = 'vsrhard'
	'Illuminate' = 'Illuminate'
	'Imposter' = 'imposter'
	'Ramide' = 'ramide'
	'Special' = 'vsrspecial'
	'Stable' = 'stable'
	'White as Snow' = 'whiteassnow'
	'Wireless' = 'Wireless'
}
$ownedMapFiles = @('.bzn', '.inf', '.des', '.trn', '.ter', '.sky', '.wat', '.dds', '_load.dds')
if ($OwnedMapNames) { return [pscustomobject]@{ Maps = $ownedMapList; Files = $ownedMapFiles } }

function Assert-NoLink([string]$Path, [string]$Label) {
	$item = Get-Item -LiteralPath $Path -Force -ErrorAction SilentlyContinue
	if (-not $item) { throw "Package data missing: $Label ($Path)" }
	if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Package data contains a link: $Path" }
	$item
}

# -OwnedSounds: vacuum34's own sound pack (sound\*.wav, part of the mod and
# of the repository), for the Workshop item. They keep the game's names and
# so replace those sounds once the item is mounted ahead of VSR and the stock
# resources. A source archive without the folder lists none.
if ($OwnedSounds) {
	$sounds = Join-Path ([IO.Path]::GetFullPath($SourceRoot)) 'sound'
	if (-not (Test-Path -LiteralPath $sounds)) { return @() }
	Assert-NoLink $sounds 'sound' | Out-Null
	return @(Get-ChildItem -LiteralPath $sounds -File -Force -Filter '*.wav' | Sort-Object Name | ForEach-Object {
		if ($_.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Package data contains a link: $($_.FullName)" }
		if ($_.Name -notmatch '^[A-Za-z0-9_.-]+\.wav$') { throw "Unexpected sound name: $($_.Name)" }
		[pscustomobject]@{ Relative = "Data/Sound/$($_.Name)"; Source = $_.FullName }
	})
}

if ($OwnedMaps) {
	$maps = Join-Path $root 'Data/Maps'
	foreach ($path in @($root, (Join-Path $root 'Data'), $maps)) { Assert-NoLink $path 'Data/Maps' | Out-Null }
	$sets = @($ownedMapList.Keys | ForEach-Object { [pscustomobject]@{ Folder = $_; Name = $ownedMapList[$_]; Files = $ownedMapFiles } })
	$result = foreach ($set in $sets) {
		$folder = $set.Folder; $name = $set.Name
		Assert-NoLink (Join-Path $maps $folder) "Data/Maps/$folder" | Out-Null
		# Real file names keep their case (Illuminate.bzn beside illuminate.dds).
		$wanted = @($set.Files | ForEach-Object { "$name$_" })
		$files = @(Get-ChildItem -LiteralPath (Join-Path $maps $folder) -File -Force | Where-Object { $wanted -icontains $_.Name })
		foreach ($suffix in $set.Files) {
			if (-not ($files | Where-Object { $_.Name -ieq "$name$suffix" })) { throw "Package data missing: Data/Maps/$folder/$name$suffix" }
		}
		foreach ($file in $files) {
			if ($file.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Package data contains a link: $($file.FullName)" }
			[pscustomobject]@{ Relative = "Data/Maps/$folder/$($file.Name)"; Source = $file.FullName }
		}
	}
	return $result
}
$relativePaths = @(
	'VRV.cfg',
	'Data/UI/vrv_ui_main.tga', 'Data/UI/vrv_ui_plain.tga', 'Data/UI/vrv_ui_black.tga',
	'Data/UI/vrv_load_saipelion.dds',
	'Data/UI/vrv_cursor.cur', 'Data/UI/vrv_cursor_32.dds',
	# T-1013: the Portable Service Pod row's two icons, from the owner's
	# hp_service_pod.png and hp_use_scrap.png (the row's other textures are
	# made at mission start, GaugeHud.h PspHudFiles).
	'Data/UI/vrv_psp_pod.dds', 'Data/UI/vrv_psp_scrap.dds',
	# VRV's HUD colour ramp and its scaling family (New-HudColorize.ps1): the
	# game's own names, so they replace the baked HUD colour at every scale.
	'Data/HUD/colorize.dds', 'Data/HUD/colorize_x1_5.dds', 'Data/HUD/colorize_x2_0.dds',
	'Data/HUD/colorize_x2_5.dds', 'Data/HUD/colorize_x3_0.dds', 'Data/HUD/colorize_x3_5.dds',
	'Data/HUD/colorize_x4_0.dds', 'Data/HUD/colorize_x4_5.dds', 'Data/HUD/colorize_x5_0.dds',
	'Data/Config/Shell/vrv_shell_prefs.cfg',
	'Data/Config/Escape/vrv_campod.cfg',
	# T-1081: the build list of a constructor the player drives.
	'Data/Config/Escape/vrv_rigbuild.cfg',
	# T-955: the mortar ladder's indexed re-scan of the profile addon folder.
	'Data/Config/Escape/vrv_mortar_mount.cfg',
	'Data/Config/Escape/vrv_escape_aces.cfg',
	'Data/Config/Escape/vrv_escape_heal.cfg',
	'Data/Config/Escape/vrv_escape_orders.cfg',
	'Data/Config/Escape/vrv_escape_screen.cfg',
	'Data/Config/Escape/vrv_heal_vars.cfg',
	'Data/Config/Escape/vrv_escape_jet.cfg',
	'Data/Config/Escape/vrv_escape_keys.cfg',
	'Data/Config/Escape/vrv_escape_crosshair.cfg',
	'Data/Config/Escape/vrv_escape_extras.cfg',
	'Data/Config/Escape/vrv_escape_graphic.cfg',
	'Data/Config/Escape/vrv_hud_tuner.cfg',
	# VRV-authored references to installed native icons; no texture payloads.
	'Data/Config/vrv_killfeed_icons.txt',
	# The radar styles' rims (New-RadarRims.ps1 from vacuum34's own Grey Radar
	# and BZ1 Radar, radar/SOURCES.md).
	# T-707: the VSR Experimental build's satellite icon (bzcsat.svg), 64 x 64.
	'Data/vrv_bzcsat64.dds',
	'Data/Radar/vrv_radar_grey.dds',
	'Data/Radar/vrv_radar_bz1.dds',
	'Data/Radar/vrv_radar_gold.dds',
	'Data/Radar/vrv_radar_red.dds',
	'Data/Radar/vrv_radar_cyan.dds',
	'Data/Radar/vrv_radar_ice.dds',
	'Data/Effects/vrv_shieldglint.odf', # a shield's glint, VRV's own
	# T-838: the editor's sound point (an ObjectSpawn spawning nothing), VRV's own.
	'Data/Editor/vrv_sndpoint.odf',
    # Saved Camera Pods must exist before the mission DLL starts its runtime.
    'Data/Editor/ivrv_cam_pod.odf', 'Data/Editor/fvrv_cam_pod.odf', 'Data/Editor/evrv_cam_pod.odf',
	# T-826: the bullet-hole atlas, procedural (tools/New-HoleAtlas.py).
	'Data/vrv_holes.dds',
	# T-833: metal bullet holes from the owner's pictures (media/decals/metal,
	# tools/New-MetalHoleAtlas.py): multiply encoding and plate picture.
	'Data/vrv_mhole1.dds', 'Data/vrv_mhole2.dds',
	# T-832: ground decals from the owner's pictures (media/decals, tools/New-DecalAtlas.py).
	'Data/vrv_decals.dds',
	# Procedural VRV hit sounds (tools/New-HitmarkerSounds.py), not local voices.
	'Data/hit_mark.wav', 'Data/hit_crit.wav', 'Data/hit_kill.wav',
	# Original generated silence for both native confirmations of Ctrl+,.
	'Data/Sound/bzbody0.wav', 'Data/Sound/bzbody1.wav',
	'Data/Sound/bztnt0.wav', 'Data/Sound/bztnt1.wav',
	'Data/Sound/bzfree0.wav', 'Data/Sound/bzfree1.wav',
	'Data/Sound/bzradar0.wav', 'Data/Sound/bzradar1.wav',
	'Data/Sound/bzedit0.wav', 'Data/Sound/bzedit1.wav',
	'Data/Sound/sjam01.wav', # Jammer/Excluder ambient loop: generated silence.
	'Data/Sound/reject.wav', # the engine's "rejected" beep: generated silence (T-784/T-802).
	# The jet's trail puffs, one a race, VRV's own (UnitOrders::JetTrail).
	'Data/Effects/vrv_jet_isdf.odf',
	'Data/Effects/vrv_jet_scion.odf',
	'Data/Effects/vrv_jet_hadean.odf',
	'Data/Effects/vrv_jet_cerberi.odf',
	'Data/Effects/sparker.odf', # the build effect's sparks, VRV's own
	# T-912: the service pod's green-blue refresh, VRV's own (ServiceRefresh.h).
	'Data/Effects/vrv_service_refresh.odf',
	'Data/Weapons/vrv_nativejet.odf',
	'Data/Weapons/vrv_nativejet_carrier.odf',
	'Data/Weapons/vrv_lmsl.odf',
	'Data/Weapons/vrv_glmsl.odf',
	'Data/Weapons/vrv_aplmsl.odf',
	'Data/Weapons/vrv_gbmbmort.odf', # editor-only Bomber-Mortar test weapon
	'Data/Weapons/vrv_bmbmort.odf',
	'Data/Weapons/vrv_apbmbmort.odf',
	'Data/Weapons/atstab_c.odf',
	'Data/Config/ibarmo.odf',
	'Data/Config/LocalPrefs.ini',
	'Data/Config/Shell/vrv_shell_options.cfg',
	'Data/Config/Shell/bzshell_instant.cfg',
	'Data/Config/Shell/bzshell_instant_xo_VRV.cfg',
	# VRV's main menu, Play Presets, MPI NOW and Map Creator (New-MainMenu.ps1)
	'Data/Config/Shell/bzshell.cfg',
	'Data/Config/Shell/vrv_kb_go.cfg', # T-691: empty, for older pages left in a profile
	'Data/Config/Shell/vrv_kb_h_1.cfg',
	'Data/Config/Shell/vrv_kb_h_4.cfg',
	'Data/Config/Shell/bzshell_multi_warn_unit.cfg',
	'Data/Config/Shell/vrv_shell_build.cfg',
	'Data/Config/Shell/vrv_shell_colors.cfg',
	'Data/Config/Shell/vrv_pool_list.cfg',
	'Data/Config/Shell/vrv_mymaps_list.cfg',
	# T-836: Instant Action runs it whenever it opens; the profile's copy wins.
	'Data/Config/Shell/vrv_instant_values.cfg',
	'Data/Config/Shell/vrv_last_map.cfg',
	'Data/Config/Shell/vrv_shell_play.cfg',
	'Data/Config/Shell/vrv_shell_mpi.cfg',
	'Data/Config/Shell/vrv_shell_maps.cfg',
	'Data/Config/Shell/vrv_play_vars.cfg',
	'Data/Config/Shell/vrv_mpi_vars.cfg',
	'Data/Config/Shell/vrv_maps_vars.cfg',
	'Data/Config/Shell/vrv_menu_guard.cfg',
	'Data/Config/Shell/vrv_autostart.cfg',
	'Data/Config/Shell/vrv_playnow_roll.cfg',
	'Data/Config/Shell/vrv_mpinow_roll.cfg',
	'Data/Config/Editor/bzeditor_enter.cfg',
	'Data/Config/Editor/bzeditor_path.cfg',
	'Data/Config/Editor/vrv_editor_keys.cfg',
	'Data/Config/Editor/vrv_editor_env.cfg',
	'Data/Config/Editor/bzeditor_exit.cfg',
	'Data/Config/Editor/vrv_editor_objects.txt',
	# Map Creator's blank map (New-MapTemplates.ps1, vacuum34's own template).
	'Data/Templates/vrv_new_blank.bzn',
	'Data/Templates/vrv_new_blank.trn',
	'Data/Templates/vrv_new_blank.ter',
	'Data/Templates/vrv_new_blank.sky',
	'Data/Templates/vrv_new_blank.wat'
) + @('presets', 'mpinow', 'newmap', 'mymaps', 'repair', 'editor', 'hotkeys', 'paths' | ForEach-Object { "Data/Config/Shell/vrv_help_$_.txt" }) + @(2..14 | ForEach-Object { "Data/Config/Shell/bzshell_instant_xo_VRVffa$_.cfg" }) + @(
	# The preset pages' views (New-MainMenu.ps1 PresetViewFiles, T-487).
	1..10 | ForEach-Object {
		$s = $_
		"Data/Config/Shell/Views/vrv_play_open_$s.cfg"; "Data/Config/Shell/Views/vrv_mpi_open_$s.cfg"
		0..4 | ForEach-Object { "Data/Config/Shell/Views/vrv_play_view_${s}_map$_.cfg" }
		foreach ($k in 'session', 'visible') { 0..1 | ForEach-Object { "Data/Config/Shell/Views/vrv_mpi_view_${s}_$k$_.cfg" } }
	}) + @(
	# The crosshair packs (New-CrosshairPack.ps1 from crosshair\, whose
	# SOURCES.md has each set's origin): each pack's copies of the reticles
	# under its own names, which the DLL copies under the game's for the next
	# start, and its preview for the page (src/shared/Crosshair.h kPACKS).
	# Test-Crosshair.ps1 holds the folder to exactly those files; a source
	# archive without src/ lists them too.
	Get-ChildItem -LiteralPath (Join-Path $root 'Data/Crosshair') -File -Force | Where-Object { $_.Name -cmatch '^vac34_x[hm]\d\d_[a-z_]+\.(dds|png)$' } |
		Sort-Object Name | ForEach-Object { "Data/Crosshair/$($_.Name)" }
	) + @(
	# The extras (New-Extras.ps1 from extras\, whose SOURCES.md has each of
	# vacuum34's mods): their copies under names of their own and the list
	# the DLL copies them by, under the game's names for the next start
	# (src/shared/Extras.h). Test-Extras.ps1 holds the folder to exactly those.
	'Data/Extras/vrv_extras.txt'
	Get-ChildItem -LiteralPath (Join-Path $root 'Data/Extras') -File -Force | Where-Object { $_.Name -cmatch '^vac34_ex_[a-z]+_[A-Za-z0-9_.-]+$' } |
		Sort-Object Name | ForEach-Object { "Data/Extras/$($_.Name)" }
	) + @(
	# The VRV Extras page's cards' pictures (New-ModPreviews.ps1 from
	# vacuum34's own Workshop previews, extras\previews). Test-Extras.ps1 holds
	# the folder to exactly the cards'.
	Get-ChildItem -LiteralPath (Join-Path $root 'Data/Previews') -File -Force | Where-Object { $_.Name -cmatch '^vrv_preview_[a-z0-9_]+\.dds$' } |
		Sort-Object Name | ForEach-Object { "Data/Previews/$($_.Name)" }
	) + @(
	# The Font Tool's library (T-629, tools\New-FontLibrary.py): the list and
	# the supplied families as VFZ1 bundles. The stock and BZ1 UI fonts are
	# only named there (the game's and Data/Extras' own files), never copied.
	'Data/Fonts/vrv_fonts.list'
	Get-ChildItem -LiteralPath (Join-Path $root 'Data/Fonts') -File -Force | Where-Object { $_.Name -cmatch '^vrv_f_[0-9a-f]{24}\.vfz$' } |
		Sort-Object Name | ForEach-Object { "Data/Fonts/$($_.Name)" }
	) + @(
	# The jet's and shield's HUD bands are made by the mission DLL for the
	# player's HUD scale (src/shared/GaugeHud.h), not carried as files.
	'Data/Taunts/CREDITS.txt',
	'Data/Taunts/Taunts_attack.otf'
)

# First-start defaults imported from the owner's profile
# (tools/Import-CurrentAsDefaults.ps1): the manifest and its flat files.
$relativePaths += @(Get-ChildItem -LiteralPath (Join-Path $root 'Data') -File -Force |
	Where-Object { $_.Name -cmatch '^vrv_defaults(?:_[0-9]{4}\.bin|\.list)$' } |
	Sort-Object Name | ForEach-Object { "Data/$($_.Name)" })

# Validate the complete selected inventory before emitting anything. Reject
# links in every input component, including mod itself, before copying bytes.
$result = foreach ($relative in $relativePaths) {
	if ($DataOnly -and $relative -eq 'VRV.cfg') { continue }
	$path = $root
	foreach ($part in @('') + @($relative -split '/')) {
		if ($part) { $path = Join-Path $path $part }
		$item = Get-Item -LiteralPath $path -Force -ErrorAction SilentlyContinue
		if (-not $item) { throw "Package data missing: $relative ($path)" }
		if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Package data contains a link: $path" }
	}
	if ($item.PSIsContainer) { throw "Package data is not a file: $relative" }
	[pscustomobject]@{ Relative = $relative; Source = $path }
}
$result
