# Weapon effects nearer BZ2 (T-661)

The owner found the weapon effects of BZCC dull and asked for them to look
heavier and easier to see, "as if back in BZ2", without overdoing it, from a
study of the original BZ2 ODFs (`V:\___VAC\_BATTLEZONE\_BZ2\_RAW`). This page
records the comparison, what VRV changes and what it was measured to cost.

## BZ2 against BZCC

BZCC kept BZ2's weapon, ordnance and explosion ODFs by name and mostly added
to them: of 114 explosions in both, the median hit has 1.44 times the particle
classes and 1.34 times the particles of BZ2's. Their sizes stayed (median ratio
of the biggest sprite 1.0, of the light 1.0, of the lifetime 1.0). What looks
duller is where BZCC went the other way:

- **Bullets on craft**: BZ2's `xbulcar` threw hot embers (`spark.tga`
  twirling on `sim_ember`, each with a trail, one second). BZCC's has a 1.3 m
  sprite, a light and no embers; it is the only explosion whose ember classes
  were dropped.
- **Lights of the strong hits**: stabber (`xstabcar_c`, `xstabgnd_c`) and
  bazooka (`xbazxpl_a/_c`, `xbazgnd_a/_c`) lit 60 m in BZ2 and light 25 m (the
  `_c` ones 10 m) in BZCC; the pulse hit `xpulhit_c` went from 60 m to 35 m.
- **Bazooka blasts** shrank: `xbazgnd_a` 60 m to 25 m, `xbazxpl_c` 30 m to
  10 m.

Per class (the ordnance's `classLabel` in BZ2; medians over the ordnance found
in both games; "hit" is its `xplVehicle`; VRV is the projection described
below, over VSR and the stock files):

| class | ordnance | trail radius m BZ2 / BZCC / VRV | hit sprite m | hit light m | hit particles |
|---|---|---|---|---|---|
| bullet | 58 (cannons, miniguns, stabbers, bazookas) | 0.55 / 1.2 / 1.56 | 2.5 / 2.7 / 3.78 | 20 / 20 / 25 | 6 / 7 / 12 |
| beam | 10 (blast, bolt, flash) | 0.5 / 0.85 / 1.1 | 2.0 / 3.0 / 3.0 | 0.2 / 15 / 22.5 | 1 / 7.5 / 9.5 |
| grenade | 5 (artillery, mortar shells) | 1.0 / 2.0 / 2.6 | 60 / 60 / 60 | 60 / 60 / 60 | 3 / 25 / 28 |
| thermal missile | 5 (hornet, fire-and-forget, stinger) | 1.0 / 2.4 / 3.12 | 2.5 / 11 / 12 | 10 / 35 / 40 | 7 / 36.5 / 44 |
| image missile | 2 (locker, shadow) | 1.5 / 3.1 / 4.03 | 10 / 10 / 10 | 20 / 32.5 / 32.5 | 22 / 36.5 / 44 |
| pulse | 2 (plasma stabber) | 1.25 / 2.85 / 3.71 | 6.5 / 6.85 / 7.66 | 40 / 35 / 35 | 15 / 29.5 / 32.5 |
| sniper shell | 2 | 1.0 / 1.0 / 1.3 | 1.75 / 2.65 / 3.15 | - / 10 / 12.5 | 2.5 / 5 / 8.5 |
| bounce bomb | 2 (jax, MDM) | 1.25 / 1.6 / 2.08 | 31.5 / 33.25 / 34.06 | 30.1 / 52.5 / 52.5 | 5.5 / 30 / 34.5 |
| spray bomb | 2 (gas, splinter) | 2.0 / 2.25 / 2.92 | 60 / 60 / 66 | 60 / 60 / 60 | 3 / 3 / 8 |

Muzzle flashes (the weapon's `flashName`): cannons 10 / 8 / 11.2 m, machine
guns 3 / 2.8 / 3.32 m, the sonic gun 20 / 30 / 42 m, the jet pack 5 / 5 / 7 m.
Mortars, launchers and dispensers have none in either game.

## What VRV changes

`WeaponFx.h` projects the player's own ODFs at each mission start, beside the
death effects (`RuntimeFx.h`): every weapon among the game's ODFs, the
ordnance it fires (and every ordnance ODF), and the explosions that ordnance
names. Each gets a role:

| role | files | change |
|---|---|---|
| muzzle | weapon | every drawn section's radii x1.4 |
| trail | ordnance | x1.3; saturated, never thin (T-673, below) |
| impact | `xplGround`, `xplExpire` | trails and tracers x1.4; sprites x1.4 under 4 m, x1.25 under 15 m, x1.1 above; weld sparks |
| hit | `xplVehicle`, `xplBuilding` | as impact, plus embers and weld sparks |

- Lights (`draw_light`) of any role: radii x1.5, at most 60 m (BZ2's own
  ceiling); a light already above 60 m stays.
- Smoke, dust and scorch (alpha-blended sections): half the size increase,
  and they last 1.25 times longer unless they are flying chunks.
- Embers: where an explosion already throws `sim_ember` particles, its own or
  borrowed from another file (`xleadcar` throws `xbulcar.spark`, the laser
  hits `xlasegnd.chunks`, the salvo hits `xsalvognd.ash`), half as many again (at most 4 more). A
  hit on a craft or building that throws none gets BZ2's two kinds back (3
  twirling sparks and 2 with trails, 0.8 s), if its particle list has room
  (the engine reads 16 classes) and writes no class past its declared count
  (`xgaussbld` declares 3 and writes a 4th, which a higher count would show).
  Over VSR and the stock files: 45 hits get the embers back.
- Weld sparks (T-673, owner: tiny particles "as after welding" on every hit, on
  the ground and on objects, everywhere, because the physics shows so well): every
  impact and hit throws small hot points (`draw_twirl`, 9 cm radius by default)
  and thin streaks (`draw_trail`, 4.5 cm, 0.1 s trail). The added classes live
  four seconds by default and allow 8192 particles per class. Both fall and bounce
  (`sim_ember`). The hit's biggest sprite sets how many and how fast: 5 + 3 at
  6 m/s under 5 m, 8 + 5 at 9 m/s under 20 m, 14 + 9 at 14 m/s above. Deep orange,
  because additive pale yellow washes out to white on the sand. Over VSR and the
  stock files 172 of 174 explosions get the point and 169 the streak: a list of 15
  classes takes the point alone, the two with all 16 (`xlockgnd`, `xstinggnd_c`)
  and any inherited list nothing. The older embers now need room for these two.
  Adjust the added fragments on **Ctrl+. > Bulletholes** for the next solo
  mission; network peers use identical particle definitions.
- Minigun hits as the chain gun's (T-819, owner: the same particles on a hit as
  Chaingun and Iongun, the minigun's thicker and easier to see). The stock
  minigun's hits (`xbulcar`, `xbulbld`, `xbulgnd`) throw no fast sparks; every
  explosion a `mini*` ordnance names (and the parent its list comes from) gets
  3 hot sparks flung at 25 m/s, 10 up, as `xchaincar_c` and `xioncar`
  (`draw_twirl`, 18 cm against the chain gun's 8 cm, 0.9 s), 2 sparks with
  `trail2.tga` trails (6 cm against 2 cm, 0.8 s) and, where it lands on the
  ground, 2 bouncing dirt chunks as `xchaingnd_c` (`sim_chunk`). They come
  before the weld sparks; a list of 15 takes the spark alone, 16 nothing. The
  same definitions on every peer.
- Saturated, meaty shots (T-673, owner: all weapons saturated and meaty in the
  end). A shot's drawn parts have their weakest channels pulled down and the
  strongest brought to full, as BZ2's are (`120 127 230` comes to `70 82 255`);
  grey, white, dark colours and smoke stay. Minigun's visible trail reaches
  0.85 m without changing its timing or damage. A shot narrower than 0.3 m at its
  widest grows to 0.4 m, no part under 0.1 m; a shot wide somewhere keeps its
  shape. Of 113 drawn shots none stays thin.
- Over BZ2 Effects (`Bz2Classic.h`, the file's first line is its mark): the
  colours and sizes stay BZ2's, the hits get the weld sparks and a thin shot of
  BZ2's grows.
- Not changed: damage, kick, sounds, how long a flash or a spark lasts,
  `draw_multi`/`draw_emit` containers (their parts are scaled as sections),
  explosions whose particle list is inherited from a parent ODF (the parent's
  projection covers them), and any file VRV projects already (death effects,
  AI craft).

Particles are drawn only, never simulated, and the projection is computed from
the same files on every machine: a network game stays in step.

## Checked in game

Scenario `weaponfx` (test-hook DLLs, `VrvTestHooks.h`): two lines of craft
60 m ahead of the player on `vrv_new_blank.bzn` fight without dying, flying as
they want. `VRV_WEAPONFX_PAIRS` sets the craft per side, `VRV_WEAPON_FX_OFF=1`
keeps the game's own effects (the test build only). `VRV_WEAPONFX_HOLD=1` nails
them in place, as the pictures below were taken: not for judging the shooting
(T-674, VSR scouts over 30 s: nailed, four of the five ISDF craft sit at full
throttle and fire in 0 to 2 s; free, all ten fire in 16 to 29 s). VRV.log `TEST
story` gives each craft's seconds of fire and throttle.
Driver: `.saipen\evidence\T-661\Run-Fx.ps1` (`-Off`, `-Pairs`, `-Tag`),
pictures every 2 s in `shots-<tag>\`.

- Before and after, 5 pairs: `shots-before\` and `shots-after\` (frames 03, 07:
  the hits on the craft are bigger and brighter, embers fly off them).
- Big fight, 30 pairs (60 craft): frame rate 44.5 before and 46 after (median
  CPU frame time 23.4 and 22.3 ms over 9 pictures each): no measurable drop.
- Cost at mission start: VRV.log `Native runtime timing ... weaponfx`
  141 to 187 ms for 589 files (parsed once per file; the first version, which
  re-read every line for each key, took 625 ms).
- After the review fixes (borrowed embers, no class past the declared count):
  `shots-review\`; the packaged release in PLAY NOW: `shot-package2-*.png`
  (`Smoke-Package.ps1`, the package's own DLL loaded).
- Weld sparks, T-673 (`.saipen\evidence\T-663\shots-weld6`, `-weld5` with BZ2
  Effects, frames side by side in `T-673\sheet-*.png`): tiny orange sparks on hulls
  and sand, in both modes. The first size (11 cm, pale yellow) read as white grains
  near the camera. Big fight, 40 pairs (80 craft), median CPU frame time over 6
  pictures: 25.2 ms with all weapon effects, 23.1 ms with the game's own, about
  40 and 43 frames per second. `T-673\RealFiles.cpp` runs the projection over
  the real stock and VSR files for the counts above. UNVERIFIED: the bounce is
  the engine's `sim_ember`, stills do not show it moving.
- The long pale needles at a green hit are the game's own: the ion gun's
  `xioncar.sparks` (`215 255 83`, `trailTime = 1.0`, 25 m/s), left as they are.
- An ODF the projection cannot read leaves the game's own weapon effects and
  the rest of VRV's projection in place (VRV.log `Native weapon effects: the
  game's own (...)`).
