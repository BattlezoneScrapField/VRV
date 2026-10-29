# Crosshair packs: sources

Editable sources of the crosshair packs VRV carries (T-499). Each pack is a
folder of ten PNGs, one for each of the game's reticles (`ir_cann` ... 
`sr_rcksp`, `src\shared\Crosshair.h` kRETICLES), each a 512 x 512 sheet of
4 x 4 frames as the game's own (`bz2r_res\baked\HUD\reticles`). Edit a PNG,
run `tools\New-CrosshairPack.ps1` and the pack's files in
`mod\Data\Crosshair` are made again; `tools\Test-Crosshair.ps1` checks that
the PNGs build into exactly those files. The game shows a pack once the
player picks it on the Esc menu's VRV Crosshair page (VRV Screen >
Crosshair >>), from the next start of the game.

## vac34_crosshair_pack_0.6

vacuum34's own reticles, version 0.6. Found 29.10.2026 by comparing
`v:\___VAC\_BATTLEZONE\___vacuum34\_CROSHAIRING` and
`Documents\My Games\Battlezone Combat Commander\addon_vac34\_VACUI\reticles`:

- `_CROSHAIRING\crosshairs` is fluxord's *Crosshairs Pack for Red Eclipse*
  1.00 (2011, CC-BY-SA 3.0, its `License.txt` and `Readme.txt`), 20 crosshairs
  for another game, last changed in 2011. No file of it is in VRV.
- `_VACUI\reticles` (last change 14.05.2026) is the newest. The owner zipped
  it as `reticles_0.6.zip` inside `_VACUI_0.7a.zip` ... `_VACUI_0.7c.zip` and
  `_BZui_0.6.zip` ... `_BZui_0.7b.zip` (byte for byte the same files), and it
  is the reticles folder of the owner's Workshop mod *BZ1 User Interface*
  (3741883483). The later `_VACUI` / `_BZui` zips hold the same files, but
  for `_VACUI_0.7a.zip`, whose reticles folder held the blank set:
  `reticles_blank.zip` (01.06.2026) is the mod *No Reticles*, not a newer
  pack.

The owner's own conversion is `png_to_dds.py` v2.2 in `reticles_0.6.zip`: texconv
BC1_UNORM without mipmaps. VRV's build does the same and gives the very
same bytes (checked with the owner's texconv of 22.08.2025 and with
DirectXTex 2026.5.8.1 in `tools\DirectXTex`).

| Reticle | Source PNG here (from `_VACUI\reticles`) | 0.6 file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|---|
| ir_cann | `ir_cann1.png`, 14.05.2026 00:21 | ir_cann.dds `a3c497c4950c` | `a3c497c4950c`, the same |
| ir_com | `ir_com1.png`, 13.05.2026 02:21 | ir_com1.dds `98dc1d02cf4c` | `98dc1d02cf4c`, the same as ir_com1.dds |
| ir_horn | `ir_horn1.png`, 13.05.2026 03:41 | ir_horn.dds `036be20d59ab` | `036be20d59ab`, the same |
| ir_mag | none: the 0.6 file decoded (top level, RGBA) | ir_mag.dds `18ff06f2b35c` (BC7, 10 mipmaps, 06.05.2026) | `e27dff388faa`, BC7: same pixels, other bytes |
| ir_mort | none: the 0.6 file decoded | ir_mort.dds `1a10aff46bd6` (BC7, 04.05.2026) | `ec1c3f9f36f0`, BC7: same pixels |
| ir_rckt | `ir_rckt1.png`, 14.05.2026 00:17 | ir_rckt.dds `d362a522246a` | `d362a522246a`, the same |
| ir_shad | `ir_shad1.png`, 13.05.2026 23:32 | ir_shad.dds `23d6734697bf` | `23d6734697bf`, the same |
| sr_cann | `sr_cann1.png`, 13.05.2026 23:49 | sr_cann.dds `319cb165adc7` | `319cb165adc7`, the same |
| sr_mort | none: the 0.6 file decoded | sr_mort.dds `debb82bf1ecf` (BC7, 04.05.2026) | `37c65fd98080`, BC7: same pixels |
| sr_rcksp | none: the 0.6 file decoded | sr_rcksp.dds `8ea3ac7814dc` (BC7, 05.05.2026) | `d7e5bf1559a4`, BC7: same pixels |

Notes for 1.0:

- **ir_com**: the folder's `ir_com.dds` (`7ea49dfff818`, 13.05.2026 02:20,
  the one BZ1 User Interface carries) was made a minute before the PNG's last
  change (the centre dots in each state's colour, as the other reticles have
  them); the owner's batch of 14.05 made `ir_com1.dds` from the final PNG.
  VRV builds the final PNG, the newest. To go back, take the older file's
  pixels instead.
- **ir_mag, ir_mort, sr_mort, sr_rcksp** came into 0.6 from the owner's
  earlier reticle mods (BC7 with mipmaps): ir_mag as in *Crosshair Dynamic
  v1* and *Crosshair Reticles Rotated Dot* (3720782649), ir_mort and sr_mort
  as in *Crosshair T-Style Reticles Small* (3720153852), sr_rcksp as in
  *Target Reticles* (3720784174). Their PNGs were not found, so their source
  here is the 0.6 file decoded; VRV keeps them BC7 with all mipmaps
  (`$Bc7Sets` in New-CrosshairPack.ps1), and they decode to the same pixels.
  Once the owner's drawing files turn up, put them here instead.
- Some shapes resemble fluxord's pack in `_CROSHAIRING` (circles with ticks,
  triangles). If any was made from it, CC-BY-SA 3.0 asks for fluxord's
  credit and the same licence for those pictures: for the owner to confirm
  before a public release (`workshop\PERMISSIONS.md`).
