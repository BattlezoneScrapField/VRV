# BZ2 Effects (T-663)

The owner asked for the weapon effects to look as they did in Battlezone II,
1:1 where possible: not only the hits (T-661, `WEAPON_FX.md`) but the sprites
and the shots themselves, "the ISDF minigun and plasma very meaty, with that
little star". Later: BZCC's minigun bullets are "thin and pale"; wanted are
short, thick, bright, saturated tracers, "more arcade, as in the original
BZ2".

## What makes the difference

BZCC kept BZ2's weapon, ordnance and explosion ODFs by name (of BZ2's 397
effect ODFs, 349 have a BZCC file of the same name), but drew them in two ways
of its own:

- **Textures.** BZ2 has 26 effect textures (TGA, 128 or 256 square). Its
  `bulhit`, `flare`, `particle`, `plasma`, `ground` and `blast` carry a bright
  core with star rays; BZCC's files of the same names (BC1 DDS) are softer
  blobs. This is most of the "meaty" look.
- **Render sections.** BZ2's minigun shot is a saturated blue trail
  (`draw_trail`, `trail.tga`, `0 127 255`); BZCC's is a pale lilac tracer
  (`draw_tracer`, `spark2.tga`, `120 127 230`) with a smoke trail. Hits keep
  their section names but often draw something else (`xbulcar`: BZ2 throws a
  star core, two twirling sparks and an ember trail; BZCC a shard sprite,
  smoke, the core and a light from `xbulgnd`).

## What VRV does

Nothing of BZ2's is in VRV's source or Workshop item (`PROVENANCE.md`): VRV
reads the player's own Battlezone II.

- **Switch.** VRV Extras, page "Sound, radar, more", card **BZ2 Effects**
  (`vrv.extras.classicfx`, `Extras.h`; the profile's `VRV-extras.txt`). It
  takes effect at the next mission start (or Restart). The card's picture is
  VRV's own drawing (`tools/New-Bz2EffectsPreview.py`).
- **Where BZ2 is.** The first line of the profile's `VRV-bz2.txt` names the
  folder: a BZ2 install (its `data.pak`, with `patch13.pak` over it and
  `smtex.pak` under it; `UEPPreRelease.pak`, the unofficial expansion, is not
  read) or a folder of its files unpacked. Without the file VRV looks where
  BZ2's installers put it (`C:\Program Files (x86)\Battlezone II` and a few
  more). VRV.log says what it found: `BZ2 Effects: ...`.
- **Reading.** `Bz2Classic.h`: BZ2's paks (`DOCP` version 2: a header, then a
  table of files, each its folder, name, offset, bytes in the pak and size;
  fewer bytes than the size means zlib) and an inflate written for VRV from
  RFC 1950/1951 (stored, fixed and dynamic blocks, the Adler-32 checked).
  Checked on the owner's BZ2: all 10 582 entries of `smtex.pak`, `data.pak`
  and `patch13.pak` unpack with their checksums.
- **Textures.** Each texture BZ2's effect sections name is decoded (TGA true
  colour, grey or mapped, plain or run length) and written as an
  uncompressed DDS, `R8G8B8A8_UNORM_SRGB` with every mip halved in linear
  light, under a name of VRV's own (`vrvbz2_bulhit.dds` for `bulhit.tga`), into
  the mission's runtime projection: the game draws sRGB textures as they
  are, as BZ2 drew its own. A texture without alpha gets its brightest
  channel as alpha. The game's own effects keep the game's textures.
- **ODFs.** Each of the game's ODFs (VSR's or stock, as mounted) with a
  weapon, ordnance or explosion class that BZ2 has by name is projected
  (`ProjectFile`): the weapon's `flashName`, the ordnance's `renderName` and
  the explosion's `particle*` keys become BZ2's, and every section they name
  is copied in, BZ2's textures renamed to VRV's. A section of another BZ2
  file (`xbulgnd.light` in `xbulcar`) is copied under a name of its own
  (`vrvbz2_xbulgnd_light`), so the file needs nothing else of BZ2's. Damage,
  speed, range, kick, sounds and every other key stay the game's. The file is
  marked `// VRV BZ2 effects (T-663, Bz2Classic.h)`; the weapon effects of
  T-661 do not scale such files. T-673 adds only its weld sparks to their hits
  and grows a shot still thin; BZ2's colours and sizes stay (`docs/WEAPON_FX.md`).
- **Thin bullets drawn bold.** BZ2 drew its minigun, chain gun and their
  kin (`minigun_a/c`, `minidm`, `chain_a/c`, `tracer`, `trainer_a/c`) as a
  `draw_trail` 2 to 5 cm wide. In the game at 1080p that is a hair close up
  and nothing at all at 30 m (seen: the ISDF scouts' shots vanished with the
  switch on). The owner asked for them "contrasting, bright and fat", as BZ2
  looked on the screens of its day. A bullet (`classLabel = "bullet"`) whose
  BZ2 render draws nothing but trails under 0.3 m (`BoldSections`; lights do
  not count) draws `vrvbz2_bold`: two tracers of the trail's colour at full
  strength (`vrvbz2_bold_glow`, 0.4 m, 4.5 m long; `vrvbz2_bold_core`, the
  colour 60 % toward white, 0.15 m, 3.5 m), in the game's own `spark2.tga`,
  over BZ2's own trail. The minigun's `0 127 255` becomes a saturated cyan
  streak with a pale core. Anything wider (plasma, stabbers, rockets) stays
  as BZ2 drew it.
- **Network.** Only looks: particles are drawn, never simulated. But the
  engine's asset check (`network.session.svar8`) compares ODFs between
  machines, and not everyone has BZ2 or the switch, so a mission started with
  other players keeps the game's own effects (`IsNetworkOn() && CountPlayers()
  > 1`, VRV.log `BZ2 Effects: the game's own in a network game with other
  players`). A sole host has them; someone joining that game later is not
  tested with two machines (UNVERIFIED).

## Checked

- `tools/Test-Bz2Classic.ps1` (in `build.cmd` and the suite): zlib streams of
  each block type and damaged ones, a pak, TGA (bottom-up, run length, 32
  bits), the DDS header and a linear-light mip, the projection (BZ2's render,
  the game's numbers, other files' sections renamed, a file BZ2 lacks left
  alone, a projected file left alone), the call before the weapon effects,
  the switch, its variable and card, and no BZ2 texture in VRV's files; the
  bold rule (a thin bullet drawn bold over its BZ2 section, its colour and
  pale core; a wide trail and a non-bullet left as BZ2 drew them).
- Over the owner's BZ2 and BZCC's stock ODFs: 422 of the game's effect ODFs,
  406 BZ2 files read, 26 textures made, 303 files projected (the rest are
  BZCC's own names or have no drawn keys of BZ2's), 8 of them drawn bold.
  `smoke2.tga`, which patch 1.3's ODFs name, is in none of BZ2's paks: those
  sections keep the game's texture of that name.
- In the game (VSR, `.saipen/evidence/T-663/Run-Bz2.ps1`, ISDF scouts
  against Scion): VRV.log `BZ2 Effects: 304 of the game's 986 weapon,
  ordnance and explosion file(s) drawn as BZ2 draws them, 26 texture(s)`, the
  projection 125-141 ms of the mission start, no error in the game's log.
  BZ2's star hit flashes show; the minigun's shots are thick saturated cyan
  streaks with a pale core (`crop-scouton3-05.png`), where BZCC drew a pale
  lilac tracer and BZ2's trail alone was not seen.
