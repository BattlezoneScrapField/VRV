# Crosshair packs: sources

Editable sources of the crosshair packs VRV carries (T-499, T-498). Each
pack is a folder of PNGs, one for each of the game's reticles (`ir_cann` ... 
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
| ir_cann | `ir_cann1.png`, 14.05.2026 00:21 | ir_cann.dds `a3c497c4950c` | `840b2b0780eb`, kept in its sprites (T-511) |
| ir_com | `ir_com1.png`, 13.05.2026 02:21 | ir_com1.dds `98dc1d02cf4c` | `98dc1d02cf4c`, the same as ir_com1.dds |
| ir_horn | `ir_horn1.png`, 13.05.2026 03:41 | ir_horn.dds `036be20d59ab` | `036be20d59ab`, the same |
| ir_mag | none: the 0.6 file decoded (top level, RGBA) | ir_mag.dds `18ff06f2b35c` (BC7, 10 mipmaps, 06.05.2026) | `e27dff388faa`, BC7: same pixels, other bytes |
| ir_mort | none: the 0.6 file decoded | ir_mort.dds `1a10aff46bd6` (BC7, 04.05.2026) | `ec1c3f9f36f0`, BC7: same pixels |
| ir_rckt | `ir_rckt1.png`, 14.05.2026 00:17 | ir_rckt.dds `d362a522246a` | `d362a522246a`, the same |
| ir_shad | `ir_shad1.png`, 13.05.2026 23:32 | ir_shad.dds `23d6734697bf` | `f301322a2d3d`, kept in its sprites (T-511) |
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
- **ir_cann, ir_shad** (T-511, 29.10.2026): the game draws a reticle from
  its sprite rectangle (`interface\sprite.stb`), so art past it shows in the
  neighbouring reticle. gplstab's spikes were 130 texels across in a 128
  cell: the left tip (x 127, y 62..65) stood in gatstab's right edge (the
  owner's screenshot), the right tip in gspstab, the bottom tip in gminigun;
  the sheet's own edge already cut the top one. Cut at the cell on all sides
  (12 texels), so it stays symmetric. gshadow.A's glow ran 4 texels
  (x 252..255, y 172..225) into gshadow.1's cell: cleared (102 texels). The
  other pixels are the owner's.
- Some shapes resemble fluxord's pack in `_CROSHAIRING` (circles with ticks,
  triangles). If any was made from it, CC-BY-SA 3.0 asks for fluxord's
  credit and the same licence for those pictures: for the owner to confirm
  before a public release (`workshop\PERMISSIONS.md`).

## vacuum34's reticle mods, one by one (T-498)

The page also offers each of the owner's own reticle mods on its own: the
24 sets in `v:\___VAC\_BATTLEZONE\___vacuum34` with an `addonAssets` of
reticles, as published (the `*_building` folders hold the owner's working
PNGs, older than some published files; the published sheets count). Found
29.10.2026. The source here of each sheet is the published file's top level
decoded to PNG (texconv; the BGRA8 sheets of *Crosshair Reticles 1* were
checked to decode to their very bytes). `tools\New-CrosshairPack.ps1` makes
them again as the owner's png_to_dds.py v2.2 does, BC1 without mipmaps,
and keeps the sheets with soft edges (alpha neither none nor full: BC1 has
only on and off) in BC7 with mipmaps as published. A BC1 sheet keeps every
pixel's alpha and its colour to 5-6-5 bits. *Crosshair Reticles 1* has no
`ir_horn`: that reticle stays the game's (`Crosshair.h` without). The sheets
`sr_shad.dds` of *Dot Reticles Big* and *Crosshair T-Style Reticles* are no
reticle of the game's (not in `bz2r_res\baked\HUD\reticles`) and are left
out.

Each pack also has its preview for the page, `<prefix>preview.dds`: the ten
sheets made 128 x 128 (a pixel takes its square's most solid alpha and the
alpha-weighted colour) in a row.

Mods dated 05.05.2026 and later were made after the owner got fluxord's
pack (`_CROSHAIRING`, 05.05.2026); see the note on fluxord above.

## vac34_circle_reticles

`Circle Reticles` (Workshop 3714768566).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `63cc189f03f3` (BC7, 10 mipmaps) | `7da9bac02c65`, BC1 |
| ir_com | ir_com.dds `e372c47d387c` (BC7, 10 mipmaps) | `40a3abd70afd`, BC1 |
| ir_horn | ir_horn.dds `99139e3888c3` (BC7, 10 mipmaps) | `0dcf70ff0bf5`, BC1 |
| ir_mag | ir_mag.dds `525fec7d5b80` (BC7, 10 mipmaps) | `44c7112b5f34`, BC1 |
| ir_mort | ir_mort.dds `f10cba143198` (BC7, 10 mipmaps) | `800c202af1d5`, BC1 |
| ir_rckt | ir_rckt.dds `0d4b12276d55` (BC7, 10 mipmaps) | `0d1ea65e34c0`, BC1 |
| ir_shad | ir_shad.dds `99139e3888c3` (BC7, 10 mipmaps) | `0dcf70ff0bf5`, BC1 |
| sr_cann | sr_cann.dds `63cc189f03f3` (BC7, 10 mipmaps) | `7da9bac02c65`, BC1 |
| sr_mort | sr_mort.dds `5e110c31b7c8` (BC7, 10 mipmaps) | `ddc7c079bd85`, BC1 |
| sr_rcksp | sr_rcksp.dds `342e41d0d260` (BC7, 10 mipmaps) | `8cd197ea02db`, BC1 |

## vac34_cross_reticles

`Cross Reticles` (Workshop 3714787000).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `66e3c648e8e8` (BC7, 10 mipmaps) | `8a0a5a95c4b7`, BC1 |
| ir_com | ir_com.dds `4861290fdc83` (BC7, 10 mipmaps) | `f379a9ae304c`, BC1 |
| ir_horn | ir_horn.dds `f3ecc8a5420b` (BC7, 10 mipmaps) | `4589578c0be9`, BC1 |
| ir_mag | ir_mag.dds `9a8e1b57a2e5` (BC7, 10 mipmaps) | `2e338b429dde`, BC1 |
| ir_mort | ir_mort.dds `07d460159fb7` (BC7, 10 mipmaps) | `7847defddef9`, BC1 |
| ir_rckt | ir_rckt.dds `5af4320caf10` (BC7, 10 mipmaps) | `13f1e24e438a`, BC1 |
| ir_shad | ir_shad.dds `f3ecc8a5420b` (BC7, 10 mipmaps) | `4589578c0be9`, BC1 |
| sr_cann | sr_cann.dds `66e3c648e8e8` (BC7, 10 mipmaps) | `8a0a5a95c4b7`, BC1 |
| sr_mort | sr_mort.dds `36f0188d394d` (BC7, 10 mipmaps) | `75c0a8c98b9b`, BC1 |
| sr_rcksp | sr_rcksp.dds `e3051e79f860` (BC7, 10 mipmaps) | `9162727af595`, BC1 |

## vac34_crosshair_dynamic_v1

`Crosshair Dynamic v1` (not on the Workshop (its mod.ini only)).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `fd6b9c9a67d8` (BC7, 10 mipmaps) | `8f97c146a825`, BC1 |
| ir_com | ir_com.dds `bfab8f2ded96` (BC7, 10 mipmaps) | `6eb95bb1ec47`, BC1 |
| ir_horn | ir_horn.dds `bbea1418b3c1` (BC7, 10 mipmaps) | `354167d105e4`, BC1 |
| ir_mag | ir_mag.dds `18ff06f2b35c` (BC7, 10 mipmaps) | `e27dff388faa`, BC7 (soft edges) |
| ir_mort | ir_mort.dds `1a10aff46bd6` (BC7, 10 mipmaps) | `5c3e0c8d3054`, BC1 |
| ir_rckt | ir_rckt.dds `9577093aa233` (BC7, 10 mipmaps) | `d68ec4e5c19e`, BC1 |
| ir_shad | ir_shad.dds `70084fa2c286` (BC7, 10 mipmaps) | `946955039ed0`, BC1 |
| sr_cann | sr_cann.dds `fd6b9c9a67d8` (BC7, 10 mipmaps) | `8f97c146a825`, BC1 |
| sr_mort | sr_mort.dds `debb82bf1ecf` (BC7, 10 mipmaps) | `5bddee733a1f`, BC1 |
| sr_rcksp | sr_rcksp.dds `8ea3ac7814dc` (BC7, 10 mipmaps) | `7d022369f3b8`, BC1 |

## vac34_crosshair_reticles_1

`Crosshair Reticles 1` (Workshop 3624421668).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `f01149ff4bfd` (BGRA8 sRGB, no mipmaps) | `dc17c72a84e6`, BC1, row 3 moved (T-511) |
| ir_com | ir_com.dds `b4b69d1e1097` (BGRA8 sRGB, no mipmaps) | `0d3f1ec88f7b`, BC7 (soft edges) |
| ir_horn | none: the mod leaves it to the game | none, the game's own |
| ir_mag | ir_mag.dds `4bdc88f741a0` (BGRA8 sRGB, no mipmaps) | `02aa29c98bef`, BC1 |
| ir_mort | ir_mort.dds `c903bdb05cc6` (BGRA8 sRGB, no mipmaps) | `6d890482ea0a`, BC1 |
| ir_rckt | ir_rckt.dds `2b77b04f18b9` (BGRA8 sRGB, no mipmaps) | `2517a632fe22`, BC1, gjax moved (T-511) |
| ir_shad | ir_shad.dds `b1408371db75` (BGRA8 sRGB, no mipmaps) | `5ae4a997e9f7`, BC7 (soft edges) |
| sr_cann | sr_cann.dds `424095517c98` (BGRA8 sRGB, no mipmaps) | `2390e922cb1d`, BC1, row 3 moved (T-511) |
| sr_mort | sr_mort.dds `1496ff953251` (BGRA8 sRGB, no mipmaps) | `e076aa1c46c6`, BC1, gstatic moved (T-511) |
| sr_rcksp | sr_rcksp.dds `97614dfa1b26` (BGRA8 sRGB, no mipmaps) | `95d00a9e9b3f`, BC1 |

T-511 (29.10.2026): art standing one texel past its sprite rectangle lost
that row and showed it in the reticle below. Moved up a texel, every pixel
kept: the row-3 crosses of ir_cann and sr_cann (y 258..384 to 257..383, now
centred in x and y like the rows above), gjax.0/.1 of ir_rckt (y 257..384
to 256..383) and gstatic.0/.1 of sr_mort (y 1..128 to 0..127; no sprite
below, the row was only cut off). Art that crosses a cell border on purpose
(the two-cell gjax and gstatic designs, the crosses of *Crosshair Reticles
2*) stays. Test-Crosshair checks every sheet against `sprite.stb`.

## vac34_crosshair_reticles_2

`Crosshair Reticles 2` (Workshop 3714604608).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `cc8e379702d6` (BC7, 10 mipmaps) | `d5a8026970d2`, BC1 |
| ir_com | ir_com.dds `ccf6fd0fb549` (BC7, 10 mipmaps) | `28a2bfaddef4`, BC1 |
| ir_horn | ir_horn.dds `a635ee0ea37f` (BC7, 10 mipmaps) | `71a8cec7e303`, BC1 |
| ir_mag | ir_mag.dds `ae3986cf477a` (BC7, 10 mipmaps) | `380865c59a18`, BC1 |
| ir_mort | ir_mort.dds `f570b228f179` (BC7, 10 mipmaps) | `c275d0c08984`, BC1 |
| ir_rckt | ir_rckt.dds `07726299030f` (BC7, 10 mipmaps) | `03199adeaab1`, BC1 |
| ir_shad | ir_shad.dds `a635ee0ea37f` (BC7, 10 mipmaps) | `71a8cec7e303`, BC1 |
| sr_cann | sr_cann.dds `cc8e379702d6` (BC7, 10 mipmaps) | `d5a8026970d2`, BC1 |
| sr_mort | sr_mort.dds `0c59b24b913b` (BC7, 10 mipmaps) | `a87e77c831d2`, BC1 |
| sr_rcksp | sr_rcksp.dds `0a23700a5349` (BC7, 10 mipmaps) | `f58b79a99b1b`, BC1 |

## vac34_crosshair_reticles_incross

`Crosshair Reticles Incross` (Workshop 3720165113).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `da96f826d4d0` (BC7, 10 mipmaps) | `f80c8c031946`, BC1 |
| ir_com | ir_com.dds `bfab8f2ded96` (BC7, 10 mipmaps) | `6eb95bb1ec47`, BC1 |
| ir_horn | ir_horn.dds `bbea1418b3c1` (BC7, 10 mipmaps) | `354167d105e4`, BC1 |
| ir_mag | ir_mag.dds `bbc6c7f4f7b8` (BC7, 10 mipmaps) | `eee2e30a0ffa`, BC1 |
| ir_mort | ir_mort.dds `882e16581060` (BC7, 10 mipmaps) | `6bb6f006ef86`, BC1 |
| ir_rckt | ir_rckt.dds `dd98eb151a11` (BC7, 10 mipmaps) | `4351c6b88e86`, BC1 |
| ir_shad | ir_shad.dds `bbea1418b3c1` (BC7, 10 mipmaps) | `354167d105e4`, BC1 |
| sr_cann | sr_cann.dds `da96f826d4d0` (BC7, 10 mipmaps) | `f80c8c031946`, BC1 |
| sr_mort | sr_mort.dds `b59beab2fca6` (BC7, 10 mipmaps) | `793b0dc44f56`, BC1 |
| sr_rcksp | sr_rcksp.dds `9caaa9b3f335` (BC7, 10 mipmaps) | `9899900428c0`, BC1 |

## vac34_crosshair_reticles_incross_green

`Crosshair Reticles Incross Green` (Workshop 3720166627).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `9ec9847210a8` (BC7, 10 mipmaps) | `443e0b8ab4e9`, BC1 |
| ir_com | ir_com.dds `ee91733769a8` (BC7, 10 mipmaps) | `4041a546bb94`, BC1 |
| ir_horn | ir_horn.dds `360ceda84822` (BC7, 10 mipmaps) | `de0309053dff`, BC1 |
| ir_mag | ir_mag.dds `0a6aed908ca9` (BC7, 10 mipmaps) | `a18dca1ea764`, BC1 |
| ir_mort | ir_mort.dds `dcc18c93f1b9` (BC7, 10 mipmaps) | `6cebfb8bb65d`, BC1 |
| ir_rckt | ir_rckt.dds `6c4f5634fe02` (BC7, 10 mipmaps) | `504556d129d2`, BC1 |
| ir_shad | ir_shad.dds `360ceda84822` (BC7, 10 mipmaps) | `de0309053dff`, BC1 |
| sr_cann | sr_cann.dds `9ec9847210a8` (BC7, 10 mipmaps) | `443e0b8ab4e9`, BC1 |
| sr_mort | sr_mort.dds `5e722cb05178` (BC7, 10 mipmaps) | `edef56f30a64`, BC1 |
| sr_rcksp | sr_rcksp.dds `848828493e96` (BC7, 10 mipmaps) | `937ac9090001`, BC1 |

## vac34_crosshair_reticles_incross_greenbox

`Crosshair Reticles Incross Greenbox` (Workshop 3720163042).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `c9b8bdf01a1d` (BC7, 10 mipmaps) | `0a62c72c4097`, BC1 |
| ir_com | ir_com.dds `0b64346d97d0` (BC7, 10 mipmaps) | `346e69b16556`, BC1 |
| ir_horn | ir_horn.dds `1ef71d775823` (BC7, 10 mipmaps) | `bce98c9c624a`, BC1 |
| ir_mag | ir_mag.dds `c84ab5e6e562` (BC7, 10 mipmaps) | `be3e36e8546c`, BC1 |
| ir_mort | ir_mort.dds `1b603265c53d` (BC7, 10 mipmaps) | `82d3fc3bc60b`, BC1 |
| ir_rckt | ir_rckt.dds `33faf623d17c` (BC7, 10 mipmaps) | `ba6678dd02e2`, BC1 |
| ir_shad | ir_shad.dds `1ef71d775823` (BC7, 10 mipmaps) | `bce98c9c624a`, BC1 |
| sr_cann | sr_cann.dds `c9b8bdf01a1d` (BC7, 10 mipmaps) | `0a62c72c4097`, BC1 |
| sr_mort | sr_mort.dds `2d6665bd04ea` (BC7, 10 mipmaps) | `c3bc8b444e4a`, BC1 |
| sr_rcksp | sr_rcksp.dds `13de3782b674` (BC7, 10 mipmaps) | `5514f58d0490`, BC1 |

## vac34_crosshair_reticles_outcross

`Crosshair Reticles Outcross` (Workshop 3720160993).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `6b52405512e0` (BC7, 10 mipmaps) | `2c881cbaffcf`, BC1 |
| ir_com | ir_com.dds `bf295ad5e7c9` (BC7, 10 mipmaps) | `b778deae7300`, BC1 |
| ir_horn | ir_horn.dds `6cf391d171e0` (BC7, 10 mipmaps) | `3e9fa4bf6277`, BC1 |
| ir_mag | ir_mag.dds `ed48ec543831` (BC7, 10 mipmaps) | `dff6e8f09865`, BC1 |
| ir_mort | ir_mort.dds `ac9c7a7c121a` (BC7, 10 mipmaps) | `e5dbea26ffb2`, BC1 |
| ir_rckt | ir_rckt.dds `e5cb7fa36cd8` (BC7, 10 mipmaps) | `010c309c8ecc`, BC1 |
| ir_shad | ir_shad.dds `6cf391d171e0` (BC7, 10 mipmaps) | `3e9fa4bf6277`, BC1 |
| sr_cann | sr_cann.dds `6b52405512e0` (BC7, 10 mipmaps) | `2c881cbaffcf`, BC1 |
| sr_mort | sr_mort.dds `fdf48a0dd0a8` (BC7, 10 mipmaps) | `5a749fa0152d`, BC1 |
| sr_rcksp | sr_rcksp.dds `1c643baad96e` (BC7, 10 mipmaps) | `4a6a9d8ba093`, BC1 |

## vac34_crosshair_reticles_plane

`Crosshair Reticles Plane` (Workshop 3720168477).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `17fe0ca17baf` (BC7, 10 mipmaps) | `febd70a5a91b`, BC1 |
| ir_com | ir_com.dds `c02511eeeee4` (BC7, 10 mipmaps) | `b73daab28f3c`, BC1 |
| ir_horn | ir_horn.dds `aea51bbbdd28` (BC7, 10 mipmaps) | `1ac8a2938b33`, BC1 |
| ir_mag | ir_mag.dds `4cfb60b8fdd7` (BC7, 10 mipmaps) | `de68d1134d59`, BC1 |
| ir_mort | ir_mort.dds `b86476ff2989` (BC7, 10 mipmaps) | `db3f0bca3c2c`, BC1 |
| ir_rckt | ir_rckt.dds `1d10ceaaa992` (BC7, 10 mipmaps) | `914d72e5e417`, BC1 |
| ir_shad | ir_shad.dds `aea51bbbdd28` (BC7, 10 mipmaps) | `1ac8a2938b33`, BC1 |
| sr_cann | sr_cann.dds `17fe0ca17baf` (BC7, 10 mipmaps) | `febd70a5a91b`, BC1 |
| sr_mort | sr_mort.dds `e84f5585374b` (BC7, 10 mipmaps) | `93e804a83608`, BC1 |
| sr_rcksp | sr_rcksp.dds `c1115d0f9093` (BC7, 10 mipmaps) | `f3f27a6ab321`, BC1 |

## vac34_crosshair_reticles_plane_dot

`Crosshair Reticles Plane Dot` (Workshop 3720170216).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `011789781b00` (BC7, 10 mipmaps) | `8d0816e4424e`, BC1 |
| ir_com | ir_com.dds `259ad6098824` (BC7, 10 mipmaps) | `408a12c5b9a7`, BC1 |
| ir_horn | ir_horn.dds `c0194c50d200` (BC7, 10 mipmaps) | `b9f7a20e251b`, BC1 |
| ir_mag | ir_mag.dds `307a21219ddf` (BC7, 10 mipmaps) | `f434bbd96f9f`, BC1 |
| ir_mort | ir_mort.dds `336e13fc524a` (BC7, 10 mipmaps) | `e55238884f00`, BC1 |
| ir_rckt | ir_rckt.dds `f33d5efc1f80` (BC7, 10 mipmaps) | `5ee081d12e21`, BC1 |
| ir_shad | ir_shad.dds `c0194c50d200` (BC7, 10 mipmaps) | `b9f7a20e251b`, BC1 |
| sr_cann | sr_cann.dds `011789781b00` (BC7, 10 mipmaps) | `8d0816e4424e`, BC1 |
| sr_mort | sr_mort.dds `e1589f4fa346` (BC7, 10 mipmaps) | `a917b8bcf3d8`, BC1 |
| sr_rcksp | sr_rcksp.dds `7bdb0590342c` (BC7, 10 mipmaps) | `a40f43612a81`, BC1 |

## vac34_crosshair_reticles_rotated

`Crosshair Reticles Rotated` (Workshop 3720770926).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `415090e10222` (BC7, 10 mipmaps) | `c6a35dd12754`, BC1 |
| ir_com | ir_com.dds `06f6b80bb34d` (BC7, 10 mipmaps) | `77ded2e9fcff`, BC1 |
| ir_horn | ir_horn.dds `5606e3306a20` (BC7, 10 mipmaps) | `796db6e4210f`, BC1 |
| ir_mag | ir_mag.dds `ff8301af992d` (BC7, 10 mipmaps) | `0b5dab09e209`, BC7 (soft edges) |
| ir_mort | ir_mort.dds `0a43547648ec` (BC7, 10 mipmaps) | `fafc1befaf80`, BC7 (soft edges) |
| ir_rckt | ir_rckt.dds `f4bdb7b2f9d2` (BC7, 10 mipmaps) | `cb81cab73919`, BC1 |
| ir_shad | ir_shad.dds `5606e3306a20` (BC7, 10 mipmaps) | `796db6e4210f`, BC1 |
| sr_cann | sr_cann.dds `415090e10222` (BC7, 10 mipmaps) | `c6a35dd12754`, BC1 |
| sr_mort | sr_mort.dds `9fac8c1db1e2` (BC7, 10 mipmaps) | `b846039b8780`, BC1 |
| sr_rcksp | sr_rcksp.dds `22bf67fcf7fa` (BC7, 10 mipmaps) | `c14fb1419361`, BC7 (soft edges) |

## vac34_crosshair_reticles_rotated_dot

`Crosshair Reticles Rotated Dot` (Workshop 3720782649).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `73080765197f` (BC7, 10 mipmaps) | `8fc8f060fba7`, BC1 |
| ir_com | ir_com.dds `68a719d960fb` (BC7, 10 mipmaps) | `0e250557883e`, BC1 |
| ir_horn | ir_horn.dds `8ffcdcdc8470` (BC7, 10 mipmaps) | `cda9bce7c54d`, BC1 |
| ir_mag | ir_mag.dds `18ff06f2b35c` (BC7, 10 mipmaps) | `e27dff388faa`, BC7 (soft edges) |
| ir_mort | ir_mort.dds `adb7f8da84ff` (BC7, 10 mipmaps) | `d3bbf4453977`, BC7 (soft edges) |
| ir_rckt | ir_rckt.dds `b6cbdc210dd7` (BC7, 10 mipmaps) | `f3157624d301`, BC1 |
| ir_shad | ir_shad.dds `8ffcdcdc8470` (BC7, 10 mipmaps) | `cda9bce7c54d`, BC1 |
| sr_cann | sr_cann.dds `73080765197f` (BC7, 10 mipmaps) | `8fc8f060fba7`, BC1 |
| sr_mort | sr_mort.dds `35850eab56b2` (BC7, 10 mipmaps) | `fc4b415d490c`, BC1 |
| sr_rcksp | sr_rcksp.dds `0cc203d149f1` (BC7, 10 mipmaps) | `dae77517f53b`, BC7 (soft edges) |

## vac34_crosshair_reticles_static_small

`Crosshair Reticles Static Small` (Workshop 3720156563).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `21ef377691fd` (BC7, 10 mipmaps) | `3d81fd452e02`, BC1 |
| ir_com | ir_com.dds `8a262e16d327` (BC7, 10 mipmaps) | `e13170bbd352`, BC1 |
| ir_horn | ir_horn.dds `de4e08cb704a` (BC7, 10 mipmaps) | `1bb6d53ba987`, BC1 |
| ir_mag | ir_mag.dds `97eeb2d0c4b5` (BC7, 10 mipmaps) | `f798bd64b080`, BC1 |
| ir_mort | ir_mort.dds `364bc4f16606` (BC7, 10 mipmaps) | `c76d1fb55c99`, BC1 |
| ir_rckt | ir_rckt.dds `595246b36483` (BC7, 10 mipmaps) | `6ace9540ec66`, BC1 |
| ir_shad | ir_shad.dds `de4e08cb704a` (BC7, 10 mipmaps) | `1bb6d53ba987`, BC1 |
| sr_cann | sr_cann.dds `21ef377691fd` (BC7, 10 mipmaps) | `3d81fd452e02`, BC1 |
| sr_mort | sr_mort.dds `ec66b7e49a44` (BC7, 10 mipmaps) | `1746c055f44d`, BC1 |
| sr_rcksp | sr_rcksp.dds `cc95b6cfd543` (BC7, 10 mipmaps) | `63e284e633ae`, BC1 |

## vac34_crosshair_reticles_static_tiny

`Crosshair Reticles Static Tiny` (Workshop 3720159004).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `8e66de48fb8a` (BC7, 10 mipmaps) | `3d0979ac07ce`, BC1 |
| ir_com | ir_com.dds `12f6032841c4` (BC7, 10 mipmaps) | `acd807634ce6`, BC1 |
| ir_horn | ir_horn.dds `cd13823f8e43` (BC7, 10 mipmaps) | `43af531d3c76`, BC1 |
| ir_mag | ir_mag.dds `1233d447b17e` (BC7, 10 mipmaps) | `49aa5df6c3f8`, BC1 |
| ir_mort | ir_mort.dds `dcc206ddcac8` (BC7, 10 mipmaps) | `60d74788bf80`, BC1 |
| ir_rckt | ir_rckt.dds `c946becd355b` (BC7, 10 mipmaps) | `a50cf4917dac`, BC1 |
| ir_shad | ir_shad.dds `cd13823f8e43` (BC7, 10 mipmaps) | `43af531d3c76`, BC1 |
| sr_cann | sr_cann.dds `8e66de48fb8a` (BC7, 10 mipmaps) | `3d0979ac07ce`, BC1 |
| sr_mort | sr_mort.dds `887b68746416` (BC7, 10 mipmaps) | `304c72c59a7d`, BC1 |
| sr_rcksp | sr_rcksp.dds `577e17bd2b82` (BC7, 10 mipmaps) | `1d45e0258c8b`, BC1 |

## vac34_crosshair_static

`Crosshair Static` (Workshop 3714617330).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `664c6c30704f` (BC7, 10 mipmaps) | `bc63ff81b267`, BC7 (soft edges) |
| ir_com | ir_com.dds `444014da847e` (BC7, 10 mipmaps) | `f30fef76e251`, BC7 (soft edges) |
| ir_horn | ir_horn.dds `9d0a26737e51` (BC7, 10 mipmaps) | `02b1da316cb5`, BC7 (soft edges) |
| ir_mag | ir_mag.dds `9323d3b2ec33` (BC7, 10 mipmaps) | `07e8de522f78`, BC7 (soft edges) |
| ir_mort | ir_mort.dds `d44d805a8d61` (BC7, 10 mipmaps) | `48575dd25c74`, BC7 (soft edges) |
| ir_rckt | ir_rckt.dds `cdfbb5fb94df` (BC7, 10 mipmaps) | `2087b1336593`, BC7 (soft edges) |
| ir_shad | ir_shad.dds `9d0a26737e51` (BC7, 10 mipmaps) | `02b1da316cb5`, BC7 (soft edges) |
| sr_cann | sr_cann.dds `664c6c30704f` (BC7, 10 mipmaps) | `bc63ff81b267`, BC7 (soft edges) |
| sr_mort | sr_mort.dds `6dd5516471c3` (BC7, 10 mipmaps) | `c064ebcd297a`, BC7 (soft edges) |
| sr_rcksp | sr_rcksp.dds `0469c630681f` (BC7, 10 mipmaps) | `53045dd1f97a`, BC7 (soft edges) |

## vac34_crosshair_t_style_reticles

`Crosshair T-Style Reticles` (Workshop 3720150379).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `8cba27f10c71` (BC7, 10 mipmaps) | `6b2df1692b18`, BC1 |
| ir_com | ir_com.dds `f30d79805bab` (BC7, 10 mipmaps) | `c0fed8eb1d52`, BC1 |
| ir_horn | ir_horn.dds `9b465fda606b` (BC7, 10 mipmaps) | `724500d68a63`, BC1 |
| ir_mag | ir_mag.dds `dd2691cd472a` (BC7, 10 mipmaps) | `4574004a332c`, BC1 |
| ir_mort | ir_mort.dds `c6a96a5656bb` (BC7, 10 mipmaps) | `1ad895d75c9f`, BC1 |
| ir_rckt | ir_rckt.dds `c53e641ab5d5` (BC7, 10 mipmaps) | `b669d13b2ac2`, BC1 |
| ir_shad | ir_shad.dds `9b465fda606b` (BC7, 10 mipmaps) | `724500d68a63`, BC1 |
| sr_cann | sr_cann.dds `8cba27f10c71` (BC7, 10 mipmaps) | `6b2df1692b18`, BC1 |
| sr_mort | sr_mort.dds `c1578e1cf8ca` (BC7, 10 mipmaps) | `6e40459c5b89`, BC1 |
| sr_rcksp | sr_rcksp.dds `5f711f09190a` (BC7, 10 mipmaps) | `309fcc265c8d`, BC1 |

## vac34_crosshair_t_style_reticles_small

`Crosshair T-Style Reticles Small` (Workshop 3720153852).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `0bcbd65db486` (BC7, 10 mipmaps) | `eab8100342a9`, BC1 |
| ir_com | ir_com.dds `30adcbe054f7` (BC7, 10 mipmaps) | `a8018137fb68`, BC1 |
| ir_horn | ir_horn.dds `c2d0563e4805` (BC7, 10 mipmaps) | `f27a12185fc6`, BC1 |
| ir_mag | ir_mag.dds `1c00548cf7df` (BC7, 10 mipmaps) | `bf80e6907c4b`, BC1 |
| ir_mort | ir_mort.dds `1a10aff46bd6` (BC7, 10 mipmaps) | `5c3e0c8d3054`, BC1 |
| ir_rckt | ir_rckt.dds `a7433ec8c535` (BC7, 10 mipmaps) | `8d0b2a163373`, BC1 |
| ir_shad | ir_shad.dds `c2d0563e4805` (BC7, 10 mipmaps) | `f27a12185fc6`, BC1 |
| sr_cann | sr_cann.dds `0bcbd65db486` (BC7, 10 mipmaps) | `eab8100342a9`, BC1 |
| sr_mort | sr_mort.dds `debb82bf1ecf` (BC7, 10 mipmaps) | `5bddee733a1f`, BC1 |
| sr_rcksp | sr_rcksp.dds `3d8a9043f30a` (BC7, 10 mipmaps) | `231c4c3d3809`, BC1 |

## vac34_dot_reticles

`Dot Reticles` (Workshop 3714524579).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `82558f180b2d` (BC7, 10 mipmaps) | `06574d42640b`, BC1 |
| ir_com | ir_com.dds `883f5c33479d` (BC7, 10 mipmaps) | `9fd54d42d9a1`, BC1 |
| ir_horn | ir_horn.dds `3667e49e6a33` (BC7, 10 mipmaps) | `91bd9a0ac277`, BC1 |
| ir_mag | ir_mag.dds `1c24fdf12646` (BC7, 10 mipmaps) | `4612d2ca2b3e`, BC1 |
| ir_mort | ir_mort.dds `a254cb5c20e2` (BC7, 10 mipmaps) | `9d4ca0661658`, BC1 |
| ir_rckt | ir_rckt.dds `2ce2282eb85b` (BC7, 10 mipmaps) | `1e3df45b737d`, BC1 |
| ir_shad | ir_shad.dds `3667e49e6a33` (BC7, 10 mipmaps) | `91bd9a0ac277`, BC1 |
| sr_cann | sr_cann.dds `82558f180b2d` (BC7, 10 mipmaps) | `06574d42640b`, BC1 |
| sr_mort | sr_mort.dds `8fd76c958bfb` (BC7, 10 mipmaps) | `c3fd4a6c84b9`, BC1 |
| sr_rcksp | sr_rcksp.dds `34b64024abf1` (BC7, 10 mipmaps) | `7085ff576b22`, BC1 |

## vac34_dot_reticles_big

`Dot Reticles Big` (Workshop 3714742104).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `e3c7362be3dc` (BC7, 10 mipmaps) | `d431900c29bd`, BC1 |
| ir_com | ir_com.dds `c1dbd2188143` (BC7, 10 mipmaps) | `87794d406c80`, BC1 |
| ir_horn | ir_horn.dds `559f512d2d1a` (BC7, 10 mipmaps) | `80edb1287a3a`, BC1 |
| ir_mag | ir_mag.dds `ab620d035f30` (BC7, 10 mipmaps) | `3d57ddc6d79b`, BC1 |
| ir_mort | ir_mort.dds `0bc6190292cb` (BC7, 10 mipmaps) | `3d5d7d60df74`, BC1 |
| ir_rckt | ir_rckt.dds `06f9ac382fcd` (BC7, 10 mipmaps) | `61636ed65e6c`, BC1 |
| ir_shad | ir_shad.dds `559f512d2d1a` (BC7, 10 mipmaps) | `80edb1287a3a`, BC1 |
| sr_cann | sr_cann.dds `e3c7362be3dc` (BC7, 10 mipmaps) | `d431900c29bd`, BC1 |
| sr_mort | sr_mort.dds `5024d1f2fcc5` (BC7, 10 mipmaps) | `c1b8fbe4bf4f`, BC1 |
| sr_rcksp | sr_rcksp.dds `8a53fc104256` (BC7, 10 mipmaps) | `135f734f4dc3`, BC1 |

## vac34_dot_reticles_tiny

`Dot Reticles Tiny` (Workshop 3714734355).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `146726766a4c` (BC7, 10 mipmaps) | `6d3ea01eab9f`, BC1 |
| ir_com | ir_com.dds `e6b3541c2837` (BC7, 10 mipmaps) | `1139693fc9ff`, BC1 |
| ir_horn | ir_horn.dds `5fc1c67ea8f0` (BC7, 10 mipmaps) | `80c29958e2de`, BC1 |
| ir_mag | ir_mag.dds `1754f9a394b3` (BC7, 10 mipmaps) | `b891a5dfdd64`, BC1 |
| ir_mort | ir_mort.dds `a5cb7ff9f992` (BC7, 10 mipmaps) | `e68ef24b622b`, BC1 |
| ir_rckt | ir_rckt.dds `abec764ddb2c` (BC7, 10 mipmaps) | `113e8c7ec7e1`, BC1 |
| ir_shad | ir_shad.dds `5fc1c67ea8f0` (BC7, 10 mipmaps) | `80c29958e2de`, BC1 |
| sr_cann | sr_cann.dds `146726766a4c` (BC7, 10 mipmaps) | `6d3ea01eab9f`, BC1 |
| sr_mort | sr_mort.dds `f7a315ce92df` (BC7, 10 mipmaps) | `82f3814c6f18`, BC1 |
| sr_rcksp | sr_rcksp.dds `013d239ca602` (BC7, 10 mipmaps) | `c337837c6ddd`, BC1 |

## vac34_target_reticles

`Target Reticles` (Workshop 3720784174).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `0f4a7fed0844` (BC7, 10 mipmaps) | `f96c311e78be`, BC1 |
| ir_com | ir_com.dds `42e79046f286` (BC7, 10 mipmaps) | `c0c98f41c60b`, BC1 |
| ir_horn | ir_horn.dds `349f84aacd84` (BC7, 10 mipmaps) | `660c1e3bae06`, BC1 |
| ir_mag | ir_mag.dds `ebd00a28879a` (BC7, 10 mipmaps) | `bb3cff7bfeb6`, BC1 |
| ir_mort | ir_mort.dds `0a5578141477` (BC7, 10 mipmaps) | `f875d9de82af`, BC1 |
| ir_rckt | ir_rckt.dds `9577093aa233` (BC7, 10 mipmaps) | `d68ec4e5c19e`, BC1 |
| ir_shad | ir_shad.dds `349f84aacd84` (BC7, 10 mipmaps) | `660c1e3bae06`, BC1 |
| sr_cann | sr_cann.dds `0f4a7fed0844` (BC7, 10 mipmaps) | `f96c311e78be`, BC1 |
| sr_mort | sr_mort.dds `d60f4008d3dc` (BC7, 10 mipmaps) | `9a50b6e3bd32`, BC1 |
| sr_rcksp | sr_rcksp.dds `8ea3ac7814dc` (BC7, 10 mipmaps) | `7d022369f3b8`, BC1 |

## vac34_target_reticles_dot

`Target Reticles Dot` (Workshop 3720787905).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `78f1b079e1c7` (BC7, 10 mipmaps) | `c092615e3d49`, BC1 |
| ir_com | ir_com.dds `9ac7879c07ab` (BC7, 10 mipmaps) | `262addb1beb6`, BC1 |
| ir_horn | ir_horn.dds `70084fa2c286` (BC7, 10 mipmaps) | `946955039ed0`, BC1 |
| ir_mag | ir_mag.dds `7dc8328cd793` (BC7, 10 mipmaps) | `0f49e7a3f5ed`, BC1 |
| ir_mort | ir_mort.dds `9f30bde32b22` (BC7, 10 mipmaps) | `c65c19761777`, BC1 |
| ir_rckt | ir_rckt.dds `123b69900a8a` (BC7, 10 mipmaps) | `e244ddad76fd`, BC1 |
| ir_shad | ir_shad.dds `70084fa2c286` (BC7, 10 mipmaps) | `946955039ed0`, BC1 |
| sr_cann | sr_cann.dds `78f1b079e1c7` (BC7, 10 mipmaps) | `c092615e3d49`, BC1 |
| sr_mort | sr_mort.dds `9fb9b4002b84` (BC7, 10 mipmaps) | `fe076e6af98f`, BC1 |
| sr_rcksp | sr_rcksp.dds `837357a70fc1` (BC7, 10 mipmaps) | `81e650cb788f`, BC1 |

## vac34_no_reticles

`No Reticles` (Workshop 3736945437).

| Reticle | Published file (sha256, 12) | Built by VRV (sha256, 12) |
|---|---|---|
| ir_cann | ir_cann.dds `cc6b7cbfc894` (DXT1, 10 mipmaps) | `8d02933dbe8c`, BC1 |
| ir_com | ir_com.dds `cc6b7cbfc894` (DXT1, 10 mipmaps) | `8d02933dbe8c`, BC1 |
| ir_horn | ir_horn.dds `cc6b7cbfc894` (DXT1, 10 mipmaps) | `8d02933dbe8c`, BC1 |
| ir_mag | ir_mag.dds `c72903414531` (BC7, 10 mipmaps) | `8d02933dbe8c`, BC1 |
| ir_mort | ir_mort.dds `c72903414531` (BC7, 10 mipmaps) | `8d02933dbe8c`, BC1 |
| ir_rckt | ir_rckt.dds `cc6b7cbfc894` (DXT1, 10 mipmaps) | `8d02933dbe8c`, BC1 |
| ir_shad | ir_shad.dds `cc6b7cbfc894` (DXT1, 10 mipmaps) | `8d02933dbe8c`, BC1 |
| sr_cann | sr_cann.dds `cc6b7cbfc894` (DXT1, 10 mipmaps) | `8d02933dbe8c`, BC1 |
| sr_mort | sr_mort.dds `c72903414531` (BC7, 10 mipmaps) | `8d02933dbe8c`, BC1 |
| sr_rcksp | sr_rcksp.dds `c72903414531` (BC7, 10 mipmaps) | `8d02933dbe8c`, BC1 |
