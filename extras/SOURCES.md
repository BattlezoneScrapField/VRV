# Extras: vacuum34's small Workshop mods (T-497)

VRV offers these of vacuum34's own Workshop mods as switches on the Esc menu's
VRV Extras page (VRV Screen > Extras >>, `src/shared/Extras.h`), each on a
card with the picture the owner made for its Workshop page (T-495,
`previews/`, `tools/New-ModPreviews.ps1`); `FOLDER.md` has every entry of the
owner's folder and where VRV has it. The files here
are the mods as published on the Steam Workshop (BZCC, app 624970, each item's
`addonAssets`), the same as the owner's copies in `___vacuum34` (29.10.2026).
`tools/New-Extras.ps1` builds VRV's copies from them into `mod/Data/Extras`
under names of their own, with the list `vrv_extras.txt`; a switch puts its
choice's copies under the game's names into the profile's `addon\VRV Extras`
for the next start of the game.

| Folder | Mod | Workshop | Switch | Choice |
|---|---|---|---|---|
| `bzui` | BZ1 User Interface | 3741883483 | bzui | On |
| `less_sound` | Less Sound | 3712437547 | lesssound | On |
| `blackout` | Blackout Background | 3715370363 | blackout | On |
| `cursor` | Basic Cursor | 3715317845 | cursor | On |
| `grey_icons` | Grey Group Icons | 3716085111 | icons | Grey |
| `old_icons` | Old Icons | 3718532983 | icons | Old |
| `old_icons_grey` | Old Icons Grey | 3718541406 | icons | Old Grey |
| `gauge` | Horizontal Gauge | 3716130494 | gauge | On |
| `mirrored` | Mirrored UI | 3716234543 | bzui | Mirrored |

Not switches of this list, and why:

- Color Scheme Ash Protocol (3715364703): its colours are in `bzgame_init_color.cfg`,
  a file of the game's 2.0.206 that 2.0.185 does not read, and its `bzshell.cfg`
  would take the place of VRV's main menu. HUD colours are T-494's.
- Mirrored UI No Chat No Stats (3720791052): Mirrored UI with the chat box
  and the scoreboard moved off the screen, as NO CHAT&STATS does: the Mirrored
  UI card with NO CHAT&STATS's (`FOLDER.md`).
- NO CHAT, NO CHAT&STATS: VRV Screen's objective box and scoreboard switches
  (T-501); their cards on this page set the same.
- Grey Radar, BZ1 Radar: the radar styles of Ctrl+. (T-500); their cards on
  this page pick the same styles.
- The reticle mods: VRV Crosshair (T-498); a card on this page opens it.
- BZui (`___vacuum34\_BZui`), the owner's working folder and zips of BZ1
  User Interface: the published item above is newer (`FOLDER.md`).

## bzui

BZ1 User Interface, Workshop 3741883483. The owner's copy,
`___vacuum34\BZ1 User Interface`, has the same files: BZ1's look for the
menus and the HUD, made for the game's CommunityPatch (2.0.205/206). VRV carries it
fixed for 2.0.185 (T-496); `tools/Import-BZui.py` makes `bzui` from the
published files and the game's 2.0.185 and 2.0.206 files, and records each
published file in `bzui.tsv`: as published, merged or fixed (with its
sha256 both ways), or left out and why. Of its 595 files VRV carries 485:

- 464 as published.
- 18 merged onto 2.0.185's files (16 shell screens, the keys, the scrap
  gauge): BZui changed 2.0.206's, and 2.0.185's differ (the multiplayer
  options' chat buttons among them), so BZui's changes go onto 2.0.185's own
  (`git merge-file`).
  Its keys keep 2.0.185's playback keys (Ctrl+R, Ctrl+P), and their KeyName()
  table, 2.0.206's, is commented out: 2.0.185 answers each line with
  "Unknown command".
- `bzgame_base.cfg`, `bzgame_command.cfg`: the base panel's lights were
  gauges on control.base.health1-3, which 2.0.185 does not have: the game
  stopped (Internal exception) when the base panel showed. Now 2.0.185's
  STATIC Light, which the game colours itself, in BZui's place and size.
  BZui's command panel has its rows at fixed places, not one under another
  like the game's: VRV puts its own rows (AutoDeploy, Hunt, AutoBuild...) on
  them (`src/shared/RuntimeData.h` ProjectCommand).
- `bzgame_init.cfg`: 2.0.185 has no cockpit radar camera (BZui set its
  distance, field of view and angle), so its 550 x 550 box covered a quarter
  of the screen; the box now makes BZ1's ellipse at the bottom left, in HUD
  units. The target view sat 1428 HUD units from the left, off the screen
  at HUD scale 2: it is now at the screen's right edge at every scale.

Left out: VRV's own screens (`bzshell.cfg`, `bzshell_instant.cfg`,
`bzshell_multi_warn_unit.cfg`, `bzshell_option.cfg`: the main menu, Instant
Action, the unit warning and VRV Menu's Options; BZui's MAGENTA is its green,
so they match it), 28 of the game's own files BZui carries unchanged, 62
that are the game's own but for comments and blank lines (2.0.185's
multiplayer game pages among them, with the studio's header VRV does not
publish), and 16 spare layouts the game never loads
(`bzgame_*_<variant>.cfg`, `bzshell_loadbar.cfg`).

## mirrored

Mirrored UI, Workshop 3716234543. The owner's copy, `___vacuum34\Mirrored UI`,
has the same files: the game's HUD on the other side (the base panel, the
command menu and the radars at the right, the group icons next to the base
panel, the objective box, the scoreboard and the weapons at the left, hull and
ammo in Horizontal Gauge's bar, the radar grey), made on the game's 2.0.206
files. It is the BZ1 User Interface switch's third choice (Mirrored): the two
replace the same files. VRV carries its 10 files fixed for 2.0.185 (T-504);
`tools/Import-Mirrored.py` makes `mirrored` from the published files and the
game's 2.0.185 and 2.0.206 files, and records each in `mirrored.tsv` with its
sha256 as published and as carried:

- 3 as published: `bzgame_weapon.cfg` (Horizontal Gauge's with the weapons at
  the left), `gauge1.dds` (Horizontal Gauge's) and `ihrad00.dds` (a grey
  radar rim). They come last in VRV's list, so with Horizontal Gauge on too
  the weapons stay at the left.
- 5 merged onto 2.0.185's files (`git merge-file`: Mirrored UI changed
  2.0.206's): the command menu, the group icons, the objective box, the scrap
  gauge (Mirrored UI's grey) and the scoreboard (2.0.185's, with no backdrop
  behind the chat). The info panel keeps 2.0.185's width.
- `bzgame_base.cfg`: 2.0.206's base panel lights are gauges on
  control.base.health1-3, which 2.0.185 does not have (Internal exception when
  the base panel shows, as in BZ1 User Interface). VRV's is 2.0.185's base
  panel in Mirrored UI's order and places: Power, 3, 2, 1, Nav at the right.
- `bzgame_init.cfg`: 2.0.206's runs `bzgame_init_color/cursor/font/sound.cfg`,
  which 2.0.185 does not have. VRV's is 2.0.185's own with Mirrored UI's
  layout: its map radar, the game's cockpit radar box mirrored (2.0.185 draws
  the radar into its box, Mirrored UI's 300 x 280 was for 2.0.206's radar
  camera), both at the right edge at every HUD scale (Mirrored UI's XDiff 930
  was the right edge at HUD scale 2 only), its target view (20 pixels higher:
  VRV's bar under it touched the objective box at HUD scale 2) and grey radar;
  Mirrored UI's `game.teamcolors 2` is left out (2.0.185 does not know the
  command when the file runs: "Unknown command" in the console, nothing set).

VRV's rows on the command menu go to the right edge with it
(`src/shared/RuntimeData.h` RightRows), the jet's and shield's bands above
the bars (`src/shared/GaugeHud.h`). NO CHAT or NO CHAT&STATS's cards with it
write the game's own scoreboard with a part hidden (`src/shared/HudBoxes.h`):
the part still shown stands where the game has it.

## less_sound

Less Sound, Workshop 3712437547. Its 35 audible sounds, with stereo sources downmixed to mono (T-553); its 477 silent ones (`silent.txt`, each with its published file) VRV writes itself. Its 8-bit silent files hold 0 in every sample, the bottom of the scale: a full offset rather than silence. VRV writes 128, the middle.

Not carried: `sound/amb_wind - Copy (4).wav` (`e6679a736b83`), `sound/amb_wind - Copy.wav` (`e6679a736b83`).

| File | Published as | Carried sha256 (12) | Bytes |
|---|---|---|---|
| avwalke2.wav | `sound/avwalke2.wav` | `f51049527aca` | 180072 |
| conswalk.wav | `sound/conswalk.wav` | `cdfe56856ee8` | 43364 |
| gchain01.wav | `sound/gchain01.wav` | `11eef320d8c8` | 9196 |
| gchain_c.wav | `sound/gchain_c.wav` | `16f657ac3a2e` | 9192 |
| gmini01.wav | `sound/gmini01.wav` | `a6f7929ef000` | 4940 |
| gmini02.wav | `sound/gmini02.wav` | `2f16f200ca7b` | 8276 |
| gsnipe00.wav | `sound/gsnipe00.wav` | `f14fcfe4f920` | 161788 |
| iapc04.wav | `sound/iapc04.wav` | `fb6f892376ee` | 144518 |
| ibrecy02.wav | `sound/ibrecy02.wav` | `92e3b6a202f7` | 273442 |
| iext.wav | `sound/iext.wav` | `a054345ae6e5` | 133820 |
| iext00.wav | `sound/iext00.wav` | `a054345ae6e5` | 133820 |
| iext01-up.wav | `sound/iext01-up.wav` | `02d36471a01c` | 174606 |
| iext01.wav | `sound/iext01.wav` | `02d36471a01c` | 174606 |
| iserv03.wav | `sound/iserv03.wav` | `7fedb9744e41` | 116532 |
| iwalk02.wav | `sound/iwalk02.wav` | `de17561d17ee` | 180072 |
| lock01.wav | `sound/lock01.wav` | `b22cb81ade3a` | 8418 |
| lock02.wav | `sound/lock02.wav` | `b22cb81ade3a` | 8418 |
| sbrecy02.wav | `sound/sbrecy02.wav` | `eacc6e766324` | 248174 |
| select.wav | `sound/select.wav` | `5c1a70e8c630` | 2462 |
| sfxvolume.wav | `sound/sfxvolume.wav` | `65677ed73e60` | 44258 |
| shmroll.wav | `sound/shmroll.wav` | `8edde509bfc8` | 4564 |
| snip01.wav | `sound/snip01.wav` | `f14fcfe4f920` | 161788 |
| spawn.wav | `sound/spawn.wav` | `b2ecef7d568f` | 13562 |
| squish.wav | `sound/squish.wav` | `0eb35a751e4c` | 84694 |
| step.wav | `sound/step.wav` | `ada296f72b1d` | 26214 |
| suck.wav | `sound/suck.wav` | `b6efad5adf77` | 113916 |
| team0107.wav | `sound/radio_mute/attack_sound/team0107.wav` | `b5bfe6da97d3` | 26904 |
| team0607.wav | `sound/radio_mute/attack_sound/team0607.wav` | `6cfd71ed0fa0` | 29386 |
| trundepl.wav | `sound/trundepl.wav` | `e6238b188748` | 27448 |
| UFOHatchOpen_HV.939.wav | `sound/UFOHatchOpen_HV.939.wav` | `ef72f0448275` | 692780 |
| warn01b.wav | `sound/warn01b.wav` | `09dff207a710` | 19244 |
| wmgr1.wav | `sound/wmgr1.wav` | `19a7c267ee14` | 7330 |
| xchaincar_a.wav | `sound/xchaincar_a.wav` | `ba19287c2aea` | 22824 |
| xchaincar_c.wav | `sound/xchaincar_c.wav` | `ba19287c2aea` | 22824 |
| xchaingnd.wav | `sound/xchaingnd.wav` | `dc8c1b562c92` | 55816 |

Original stereo sources before mono conversion (sample rate, bit depth and duration preserved):

| File | Original sha256 (12) | Original bytes |
|---|---|---|
| avwalke2.wav | `2508b25c2fae` | 361228 |
| iext.wav | `a929ebead707` | 267596 |
| iext00.wav | `a929ebead707` | 267596 |
| iwalk02.wav | `6a7bd0af4c34` | 361228 |
| suck.wav | `fa06db3f7ca3` | 229028 |
| UFOHatchOpen_HV.939.wav | `9d03b57876ec` | 1399740 |
| warn01b.wav | `57ed23963cd7` | 46744 |

## blackout

Blackout Background, Workshop 3715370363. Its 25 menu backgrounds as published.

| File | Published as | Carried sha256 (12) | Bytes |
|---|---|---|---|
| BackStarField.dds | `Background/BackStarField.dds` | `661878e684a7` | 152 |
| file_load.dds | `Background/file_load.dds` | `661878e684a7` | 152 |
| instant.dds | `Background/instant.dds` | `661878e684a7` | 152 |
| isdf_death.dds | `Background/isdf_death.dds` | `661878e684a7` | 152 |
| login.dds | `Background/login.dds` | `661878e684a7` | 152 |
| main.dds | `Background/main.dds` | `6a641d3a7ec1` | 8294548 |
| Main_end.dds | `Background/Main_end.dds` | `661878e684a7` | 152 |
| multip_1a.dds | `Background/multip_1a.dds` | `661878e684a7` | 152 |
| multip_client.dds | `Background/multip_client.dds` | `661878e684a7` | 152 |
| multip_create.dds | `Background/multip_create.dds` | `661878e684a7` | 152 |
| multip_end.dds | `Background/multip_end.dds` | `661878e684a7` | 152 |
| multip_extra.dds | `Background/multip_extra.dds` | `661878e684a7` | 152 |
| multip_team.dds | `Background/multip_team.dds` | `661878e684a7` | 152 |
| option_graphic.dds | `Background/option_graphic.dds` | `661878e684a7` | 152 |
| option_input.dds | `Background/option_input.dds` | `661878e684a7` | 152 |
| option_input2.dds | `Background/option_input2.dds` | `661878e684a7` | 152 |
| option_sound.dds | `Background/option_sound.dds` | `661878e684a7` | 152 |
| options_stats.dds | `Background/options_stats.dds` | `661878e684a7` | 152 |
| scion_death.dds | `Background/scion_death.dds` | `661878e684a7` | 152 |
| shell_addons.dds | `Background/shell_addons.dds` | `661878e684a7` | 152 |
| Shell_Mods.dds | `Background/Shell_Mods.dds` | `661878e684a7` | 152 |
| Shell_PreMods.dds | `Background/Shell_PreMods.dds` | `661878e684a7` | 152 |
| singlep_Archive.dds | `Background/singlep_Archive.dds` | `661878e684a7` | 152 |
| singlep_Briefing.dds | `Background/singlep_Briefing.dds` | `661878e684a7` | 152 |
| singlep_main.dds | `Background/singlep_main.dds` | `661878e684a7` | 152 |

## cursor

Basic Cursor, Workshop 3715317845. Made for the game's 2.0.206 files: `bzgame_init_cursor.cfg` draws `cursorHD` (one 32 x 32 frame, hotspot 0, 0) and picks a bigger `cursorHD_x*.png` for a bigger interface. The 2.0.185 game reads neither: its `bzgame_init.cfg` draws `cursor.tga` (the game's `cursor.dds`), 16 frames of 32 x 32 in a 128 x 128 sheet, hotspot 5, 10. VRV draws the owner's arrow from `cursorHD.png` into each frame, its tip on that hotspot: `cursor.dds`, R8G8B8A8_UNORM, every mip.

Not carried: `bzgame_init_cursor.cfg` (`34555b909493`), `cursorHD_x1_5.png` (`22de725de070`), `cursorHD_x2_0.png` (`609dc75beb5d`), `cursorHD_x2_5.png` (`7d85562d8473`), `cursorHD_x3_0.png` (`2f9732d54c5b`), `cursorHD_x3_5.png` (`c77873fd4641`), `cursorHD_x4_0.png` (`e843a2492a55`), `cursorHD_x4_5.png` (`99da343fe0c3`), `cursorHD_x5_0.png` (`9f7e40e150a1`).

| File | Published as | Carried sha256 (12) | Bytes |
|---|---|---|---|
| cursorHD.png | `cursorHD.png` | `3cee5d2b4c64` | 497 |

## grey_icons

Grey Group Icons, Workshop 3716085111. Its 43 icons as published.

| File | Published as | Carried sha256 (12) | Bytes |
|---|---|---|---|
| icon_base.dds | `icons/icon_base.dds` | `0ad4ba2c92fe` | 5616 |
| icon_base_armo.dds | `icons/icon_base_armo.dds` | `efdecd811070` | 5616 |
| icon_base_fact.dds | `icons/icon_base_fact.dds` | `e36cb88c31df` | 5616 |
| icon_base_nav.dds | `icons/icon_base_nav.dds` | `6d08d73c6039` | 5616 |
| icon_base_recy.dds | `icons/icon_base_recy.dds` | `d9999afb9fab` | 5616 |
| icon_fbspir.dds | `icons/icon_fbspir.dds` | `4d9d908a20e4` | 5616 |
| icon_fc111100.dds | `icons/icon_fc111100.dds` | `128bee22008c` | 5616 |
| icon_fspilo.dds | `icons/icon_fspilo.dds` | `d41fe0060e60` | 5616 |
| icon_fssold.dds | `icons/icon_fssold.dds` | `af467d03d51d` | 5616 |
| icon_fvarch.dds | `icons/icon_fvarch.dds` | `30fe6b96e91b` | 5616 |
| icon_fvartl.dds | `icons/icon_fvartl.dds` | `feed17e89216` | 5616 |
| icon_fvatank.dds | `icons/icon_fvatank.dds` | `5f8226c6ecf3` | 5616 |
| icon_fvcons.dds | `icons/icon_fvcons.dds` | `3008777b294f` | 5616 |
| icon_fvrecy.dds | `icons/icon_fvrecy.dds` | `ec071769a568` | 5616 |
| icon_fvsav.dds | `icons/icon_fvsav.dds` | `3b95c3f07143` | 5616 |
| icon_fvscav.dds | `icons/icon_fvscav.dds` | `563ec841b37d` | 5616 |
| icon_fvscout.dds | `icons/icon_fvscout.dds` | `a316b410acb2` | 5616 |
| icon_fvsent.dds | `icons/icon_fvsent.dds` | `e84e0aa963b6` | 5616 |
| icon_fvserv.dds | `icons/icon_fvserv.dds` | `bab1fe3c51fd` | 5616 |
| icon_fvtank.dds | `icons/icon_fvtank.dds` | `9635f6d9168d` | 5616 |
| icon_fvtug.dds | `icons/icon_fvtug.dds` | `049fadbba806` | 5616 |
| icon_fvturr.dds | `icons/icon_fvturr.dds` | `b14418d9034f` | 5616 |
| icon_fvwalk.dds | `icons/icon_fvwalk.dds` | `1c723a0cf2bb` | 5616 |
| icon_ibgtow.dds | `icons/icon_ibgtow.dds` | `8747729586a1` | 5616 |
| icon_ispilo.dds | `icons/icon_ispilo.dds` | `bb0a138720c1` | 5616 |
| icon_issold.dds | `icons/icon_issold.dds` | `250f48f4a474` | 5616 |
| icon_ivapc.dds | `icons/icon_ivapc.dds` | `97f004e35a2b` | 5616 |
| icon_ivatank.dds | `icons/icon_ivatank.dds` | `5412c116cde6` | 5616 |
| icon_ivbomb.dds | `icons/icon_ivbomb.dds` | `224f66408998` | 5616 |
| icon_ivcons.dds | `icons/icon_ivcons.dds` | `d98d30bcde31` | 5616 |
| icon_ivintc.dds | `icons/icon_ivintc.dds` | `5b68623e8766` | 5616 |
| icon_ivmbike.dds | `icons/icon_ivmbike.dds` | `73ada7ea846a` | 5616 |
| icon_ivmisl.dds | `icons/icon_ivmisl.dds` | `56bd04c71895` | 5616 |
| icon_ivrckt.dds | `icons/icon_ivrckt.dds` | `4d5c67ddf32e` | 5616 |
| icon_ivrecy.dds | `icons/icon_ivrecy.dds` | `1c2d8129fd39` | 5616 |
| icon_ivscav.dds | `icons/icon_ivscav.dds` | `4a47f89f6606` | 5616 |
| icon_ivscout.dds | `icons/icon_ivscout.dds` | `f56daa68077b` | 5616 |
| icon_ivserv.dds | `icons/icon_ivserv.dds` | `c6ddf9f646e5` | 5616 |
| icon_ivstas.dds | `icons/icon_ivstas.dds` | `b419f1cacf3e` | 5616 |
| icon_ivtank.dds | `icons/icon_ivtank.dds` | `d31a8bdba8ee` | 5616 |
| icon_ivtug.dds | `icons/icon_ivtug.dds` | `a2a509116976` | 5616 |
| icon_ivturr.dds | `icons/icon_ivturr.dds` | `bbaa758b0993` | 5616 |
| icon_ivwalk.dds | `icons/icon_ivwalk.dds` | `33a8cea7271d` | 5616 |

## old_icons

Old Icons, Workshop 3718532983. Its 36 TGAs as DDS: the game asks for `icon_<unit>.dds`. The pixels as they were, R8G8B8A8_UNORM, every mip.

| File | Published as | Carried sha256 (12) | Bytes |
|---|---|---|---|
| icon_base.tga | `HUD/icons/icon_base.tga` | `a088d7519067` | 16428 |
| icon_base_armo.tga | `HUD/icons/icon_base_armo.tga` | `20fa7d781652` | 16428 |
| icon_base_fact.tga | `HUD/icons/icon_base_fact.tga` | `f93b462c5c22` | 16428 |
| icon_base_nav.tga | `HUD/icons/icon_base_nav.tga` | `f8f9ffd9ecca` | 16428 |
| icon_base_recy.tga | `HUD/icons/icon_base_recy.tga` | `ef211a99d066` | 16428 |
| icon_fspilo.tga | `HUD/icons/icon_fspilo.tga` | `4799207e91b2` | 16428 |
| icon_fvarch.tga | `HUD/icons/icon_fvarch.tga` | `36e94d1d2c30` | 16428 |
| icon_fvartl.tga | `HUD/icons/icon_fvartl.tga` | `efef7415b7b1` | 16428 |
| icon_fvatank.tga | `HUD/icons/icon_fvatank.tga` | `7bc4743e6adb` | 16428 |
| icon_fvcons.tga | `HUD/icons/icon_fvcons.tga` | `3b6df5a05fd0` | 16428 |
| icon_fvrecy.tga | `HUD/icons/icon_fvrecy.tga` | `205e9396a43b` | 16428 |
| icon_fvscav.tga | `HUD/icons/icon_fvscav.tga` | `407bdaaf82d3` | 16428 |
| icon_fvscout.tga | `HUD/icons/icon_fvscout.tga` | `37360d7fdd78` | 16428 |
| icon_fvsent.tga | `HUD/icons/icon_fvsent.tga` | `564d69ae1ec3` | 16428 |
| icon_fvserv.tga | `HUD/icons/icon_fvserv.tga` | `37e079f7f7f9` | 16428 |
| icon_fvtank.tga | `HUD/icons/icon_fvtank.tga` | `502719001f24` | 16428 |
| icon_fvtug.tga | `HUD/icons/icon_fvtug.tga` | `fee7bd1e31f9` | 16428 |
| icon_fvturr.tga | `HUD/icons/icon_fvturr.tga` | `107a42bf2617` | 16428 |
| icon_fvwalk.tga | `HUD/icons/icon_fvwalk.tga` | `d4a409b29f8c` | 16428 |
| icon_ispilo.tga | `HUD/icons/icon_ispilo.tga` | `2020a378904e` | 16428 |
| icon_ivapc.tga | `HUD/icons/icon_ivapc.tga` | `7cccf5d0ea18` | 16428 |
| icon_ivatank.tga | `HUD/icons/icon_ivatank.tga` | `b3c4a6427ef4` | 16428 |
| icon_ivbomb.tga | `HUD/icons/icon_ivbomb.tga` | `3deec489b240` | 16428 |
| icon_ivcons.tga | `HUD/icons/icon_ivcons.tga` | `2d266b5e03bc` | 16428 |
| icon_ivmbike.tga | `HUD/icons/icon_ivmbike.tga` | `b561eda2561d` | 16428 |
| icon_ivmisl.tga | `HUD/icons/icon_ivmisl.tga` | `e11e180bc860` | 16428 |
| icon_ivrckt.tga | `HUD/icons/icon_ivrckt.tga` | `465678376e65` | 16428 |
| icon_ivrecy.tga | `HUD/icons/icon_ivrecy.tga` | `5d47f31b2315` | 16428 |
| icon_ivscav.tga | `HUD/icons/icon_ivscav.tga` | `805a8d529d7d` | 16428 |
| icon_ivscout.tga | `HUD/icons/icon_ivscout.tga` | `1a19df491560` | 16428 |
| icon_ivserv.tga | `HUD/icons/icon_ivserv.tga` | `55ca65b28b19` | 16428 |
| icon_ivstas.tga | `HUD/icons/icon_ivstas.tga` | `4011a7fa1353` | 16428 |
| icon_ivtank.tga | `HUD/icons/icon_ivtank.tga` | `704311900312` | 16428 |
| icon_ivtug.tga | `HUD/icons/icon_ivtug.tga` | `1bdff697dc40` | 16428 |
| icon_ivturr.tga | `HUD/icons/icon_ivturr.tga` | `a7eb5dd1cfcc` | 16428 |
| icon_ivwalk.tga | `HUD/icons/icon_ivwalk.tga` | `f6955693a943` | 16428 |

## old_icons_grey

Old Icons Grey, Workshop 3718541406. As Old Icons.

| File | Published as | Carried sha256 (12) | Bytes |
|---|---|---|---|
| icon_base.tga | `HUD/icons/icon_base.tga` | `ee76b109fbdb` | 16428 |
| icon_base_armo.tga | `HUD/icons/icon_base_armo.tga` | `29cf12ecc57d` | 16428 |
| icon_base_fact.tga | `HUD/icons/icon_base_fact.tga` | `2f404d80a46e` | 16428 |
| icon_base_nav.tga | `HUD/icons/icon_base_nav.tga` | `8ce2dbabdb3e` | 16428 |
| icon_base_recy.tga | `HUD/icons/icon_base_recy.tga` | `773b3abe4cfa` | 16428 |
| icon_fspilo.tga | `HUD/icons/icon_fspilo.tga` | `6653111738fd` | 16428 |
| icon_fvarch.tga | `HUD/icons/icon_fvarch.tga` | `6ccdec5f7f29` | 16428 |
| icon_fvartl.tga | `HUD/icons/icon_fvartl.tga` | `6268b5b8c898` | 16428 |
| icon_fvatank.tga | `HUD/icons/icon_fvatank.tga` | `3b5f7a2f2d64` | 16428 |
| icon_fvcons.tga | `HUD/icons/icon_fvcons.tga` | `f1b2bd257282` | 16428 |
| icon_fvrecy.tga | `HUD/icons/icon_fvrecy.tga` | `05e560f9659a` | 16428 |
| icon_fvscav.tga | `HUD/icons/icon_fvscav.tga` | `99001314df66` | 16428 |
| icon_fvscout.tga | `HUD/icons/icon_fvscout.tga` | `a34703d2ef45` | 16428 |
| icon_fvsent.tga | `HUD/icons/icon_fvsent.tga` | `d60d3af68cf5` | 16428 |
| icon_fvserv.tga | `HUD/icons/icon_fvserv.tga` | `9fc6ca139b33` | 16428 |
| icon_fvtank.tga | `HUD/icons/icon_fvtank.tga` | `e8b68824814c` | 16428 |
| icon_fvtug.tga | `HUD/icons/icon_fvtug.tga` | `782a609814ae` | 16428 |
| icon_fvturr.tga | `HUD/icons/icon_fvturr.tga` | `ade02719354d` | 16428 |
| icon_fvwalk.tga | `HUD/icons/icon_fvwalk.tga` | `3ab4740d664b` | 16428 |
| icon_ispilo.tga | `HUD/icons/icon_ispilo.tga` | `2aa89817d6ad` | 16428 |
| icon_ivapc.tga | `HUD/icons/icon_ivapc.tga` | `0fffc308da30` | 16428 |
| icon_ivatank.tga | `HUD/icons/icon_ivatank.tga` | `e974acfca7dd` | 16428 |
| icon_ivbomb.tga | `HUD/icons/icon_ivbomb.tga` | `1b4c92c62e5c` | 16428 |
| icon_ivcons.tga | `HUD/icons/icon_ivcons.tga` | `e3bf2c72f5cb` | 16428 |
| icon_ivmbike.tga | `HUD/icons/icon_ivmbike.tga` | `0d7fa8a7be4a` | 16428 |
| icon_ivmisl.tga | `HUD/icons/icon_ivmisl.tga` | `ea38563b5699` | 16428 |
| icon_ivrckt.tga | `HUD/icons/icon_ivrckt.tga` | `583cac5e3100` | 16428 |
| icon_ivrecy.tga | `HUD/icons/icon_ivrecy.tga` | `54b7f674fa58` | 16428 |
| icon_ivscav.tga | `HUD/icons/icon_ivscav.tga` | `16e835842a73` | 16428 |
| icon_ivscout.tga | `HUD/icons/icon_ivscout.tga` | `92ea0c823121` | 16428 |
| icon_ivserv.tga | `HUD/icons/icon_ivserv.tga` | `656726759152` | 16428 |
| icon_ivstas.tga | `HUD/icons/icon_ivstas.tga` | `d2c5c87b434f` | 16428 |
| icon_ivtank.tga | `HUD/icons/icon_ivtank.tga` | `cc61796b5067` | 16428 |
| icon_ivtug.tga | `HUD/icons/icon_ivtug.tga` | `d1a37642fb88` | 16428 |
| icon_ivturr.tga | `HUD/icons/icon_ivturr.tga` | `21678e7db3a0` | 16428 |
| icon_ivwalk.tga | `HUD/icons/icon_ivwalk.tga` | `f21b780b10db` | 16428 |

## gauge

Horizontal Gauge, Workshop 3716130494. Its `bzgame_weapon.cfg` (the 2.0.185 file with the gauge moved) and `gauge1.dds` as published. VRV's jet and shield bands lie above its bars (T-504, `src/shared/GaugeHud.h`).

| File | Published as | Carried sha256 (12) | Bytes |
|---|---|---|---|
| bzgame_weapon.cfg | `config/bzgame_weapon.cfg` | `f06749a70c97` | 4338 |
| gauge1.dds | `HUD/gauge1.dds` | `f75f1a7c00a8` | 22052 |
