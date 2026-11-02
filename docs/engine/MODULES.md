# Engine module inventory from debug source paths

This reference recovers the engine's **internal module structure** from data the
shipped code carries about itself. Every translation unit that logs a
diagnostic embeds its build-time `__FILE__` value, so the capture contains the
original source tree: `e:\bigboat\bz2\source\<module>\...`. The strings give a
source-file skeleton for subsystems that no header and no export names —
which is exactly the undocumented layer [Export surface](EXPORTS.md) locates.

Reviewed **2026-10-27**. **Observed** means bytes read from the named capture;
**inference** marks a reading no execution confirms. Carrier and address rules
are in [Binary carriers](BINARY-CARRIERS.md).

## Identity and method

| Input | Identity |
| --- | --- |
| Capture | `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7` |
| Record | `_BZ_REA/evidence/deep/modules/debug-source-paths.json` |
| Generator | `_BZ_REA/tools/scan_debug_paths.py` (record SHA-256 `130238bf5a725a02b977297ef8da708dd28e82edf7b95a24ae376e745003e6ed`, regenerated on demand) |
| Method | byte scan of the whole image for `e:\bigboat\bz2\source\` followed by the longest filename-charset run; exact-match deduplication |

The generator is a plain scan, not a disassembly: it finds path literals
wherever they live, including strings that no analysed function references.
The count is therefore a **lower bound** on translation units — a file that
never logs contributes nothing — and it says nothing about code size,
reachability or current use.

## Totals

318 unique source paths in 12 top-level modules.

| Module | Files |
| --- | ---: |
| `fun3d` | 178 |
| `core` | 71 |
| `network` | 21 |
| `utility` | 12 |
| `gamelgc` | 11 |
| `steam` | 7 |
| `terrain` | 6 |
| `audio` | 4 |
| `input` | 2 |
| `obj76` | 2 |
| `pathing` | 2 |
| `renderer` | 2 |
| **Total** | **318** |

`fun3d` holds 56% of the recovered files: the simulation and gameplay layer is
where the engine does most of its own work, and where the undocumented
capability that matters for modding lives.

## How the strings are used at runtime

One site is fully decoded, and it establishes the idiom. `OpenODF` refuses a
blank name by setting four globals and calling the log routine
(`0x110d6a8`):

| Global | Value written |
| --- | --- |
| `0x0b642058` | pointer to `e:\bigboat\bz2\source\fun3d\parameterdb.cpp` (`0x11a23b0`) |
| `0x0b64205c` | line `0x13a` = 314 |
| `0x0b642060` | pointer to `Sun Feb 25 13:10:45 2018` (`0x1190d44`) |
| `0x0b642064` | severity `3` |
| `0x0b642069` | `1` |

The same record shape recurs at the ODF parser's own sites with severities
`1` and `2` and lines `0x185`, `0x1f8`, `0x206`, `0x26e`, `0x27a`. So a path
literal is not stray debris: it names the file whose diagnostic is being
reported, and the neighbouring stamp names when that file was compiled. The
other 317 paths are **inferred** to feed the same idiom from their shape and
placement; only `parameterdb.cpp` is proven by a decoded store.

## Measured module binding

The [coverage ledger](COVERAGE.md) decodes every inventory procedure and keeps a
path reference only when the string's VA appears as an instruction immediate or
absolute displacement. That binds **825 procedures / 514,406 bytes** to the 12
modules here, led by `core` (321 procedures), `fun3d` (244) and `network` (110).
It is a lower bound twice over: a linear decode can desynchronise inside data,
and a translation unit with no logging site stays invisible. It does not turn
this page into a call map.

## What each module owns

The file names are the evidence; the descriptions are the reading they support.

| Module | Systems it covers |
| --- | --- |
| `fun3d` | Simulation: object and class roots (`gameobject`, `craft`, `building`, `person`), the weapon/ordnance families, AI (`aimission`, `aiprocess`, `aipbuildplans`, `planners`), economy and production (`factory`, `recycler`, `extractor`, `silo`, `supplydepot`), ODF (`parameterdb`), saves (`sav`, `loadsavegame`), scripting bridge (`scriptutils`), HUD/panels (`commandpanel`, `teampanel`, `radar*`, `mapradar`), mines, powerups, effects/render classes. |
| `core` | Engine substrate: virtual filesystem (`filesys/*`), graphics device and mesh pipeline (`graphics/*` including DXUT 11), the IFace control library (`interface/ic*`, `iface`, `ifvar`, `font*`, `cursor`, `keybind`), startup and command loop (`main/*`), memory (`redmemoryfl`, `dlmalloc`), diagnostics (`system/log`, `debug`, `dtrack`), and the variable/console layer (`utilsys/varsys`, `varitem`, `varptr`, `console`, `multilanguage`). |
| `gamelgc` | Game-logic and shell glue: mission and shell handlers, options, splash and MCI movie, exception handler, the three editor modes (`editcolor`, `editheight`, `edittexture`). |
| `network` | Multiplayer: RakNet manager, packet I/O, session/join handling, player input managers, netvars, cached move packets, Gamespy IRC/voice, file CRC checks. |
| `utility` | Tooling and services: Lua manager, menus, time manager, cmdline, load/save visitors (ascii and binary), label map, watchdog thread. |
| `terrain` | Terrain, water, sky sprites/points, rain, map clusters. |
| `renderer` | Extruded meshes and sprites. |
| `pathing` | Path search and neighbour avoidance. |
| `obj76` | The mission-object base pair (`entities`, `entityclass`) — the oldest object layer, named for its historical record size rather than a current one. |
| `input` | Game key mapping and input events. |
| `audio` | Cache, DirectSound utilities, Ogg streaming. |
| `steam` | Platform integration: achievements and friends for Steam and GOG, Workshop, platform shim. |

## Build stamps

The image carries **74 distinct** `__DATE__ __TIME__` literals, from
`Thu Apr 27 16:04:42 2017` to `Wed May  8 23:04:37 2019`. Two pairings with
recovered files, one proven and one read from adjacency:

| Stamp | File | Basis |
| --- | --- | --- |
| `Sun Feb 25 13:10:45 2018` | `fun3d\parameterdb.cpp` | **proven**: the ODF path stores this stamp into `0x0b642060` |
| `Sun May  5 23:42:35 2019` | `fun3d\person.cpp` | **adjacency only**: the two literals sit next to each other in `.rdata` |
| `Mon Nov  6 23:33:11 2017` | one 2017-era unit | earliest-era example, file unknown |

A stamp is per translation unit, so the set is a build-history fingerprint of
the 2.0.185 binary, not a build date for the product. Two consequences for
research: a stamp cannot date a subsystem on its own, and a difference between
two files' stamps does not prove a behavioural difference.

## Coverage map

This inventory turns the [research plan](RESEARCH-PLAN.md) ledger into named
files to analyse.

| Coverage area | Files to start from |
| --- | --- |
| Resource filesystem and lookup | `core\filesys\filesys.cpp`, `filesrc*.cpp`, `vnode.cpp`, `ptree.cpp` |
| ODF parser and typed properties | `fun3d\parameterdb.cpp` → [ODF](ODF.md) |
| CFG, VarSys and IFace | `core\utilsys\varsys.cpp`, `varitem.cpp`, `console.cpp`, `core\interface\iface.cpp`, `ifvar.cpp` |
| Simulation scheduler | `core\main\mainproc.cpp`, `runcodes.cpp`, `utility\timemanager.cpp` |
| Physics, collision, locomotion | `fun3d\craft.cpp`, `boid.cpp`, `hovercraft.cpp`, `walker.cpp`, `pathing\path.cpp` |
| Orders, AI tasks, AIPs | `fun3d\aimission.cpp`, `aiprocess.cpp`, `aipbuildplans.cpp`, `planners.cpp`, `pathing\avoidneighbor.cpp` |
| Economy, construction, teams | `fun3d\factory.cpp`, `recycler.cpp`, `extractor.cpp`, `silo.cpp`, `supplydepot.cpp`, `teamslots.cpp` |
| Weapons, damage, effects | `fun3d\weapon.cpp`, `ordnance.cpp`, `explosion.cpp`, `damagefield.cpp`, `beam.cpp` |
| Rendering, terrain, models | `terrain\terrain.cpp`, `renderer\extrudemesh.cpp`, `core\graphics\mesh*.cpp`, `fun3d\*renderclass.cpp` |
| Save/load and serialization | `fun3d\sav.cpp`, `loadsavegame.cpp`, `utility\binaryloadsavevisitor.cpp` |
| Networking and multiplayer | `network\netmgr.cpp`, `inpacket.cpp`, `playerinputmanager.cpp`, `netvars.cpp` |
| Audio, voice and media | `audio\oggmanager.cpp`, `streamoggsound.cpp`, `audiocache.cpp` |
| Platform, tooling, editor | `steam\workshop*.cpp`, `gamelgc\edit*.cpp`, `utility\luamanager.cpp`, `menu.cpp` |

## Full inventory

File names below are exactly as embedded, including the case the original tree
used. The machine-readable record also carries every absolute path.

**audio** (4): `audiocache.cpp`, `dsutil.cpp`, `oggmanager.cpp`, `streamoggsound.cpp`

**core** (71): `filesys\blockfile.cpp`, `filesys\filesrcdir.cpp`, `filesys\filesrcpack.cpp`, `filesys\filesrcstream.cpp`, `filesys\filesys.cpp`, `filesys\fscope.cpp`, `filesys\ptree.cpp`, `filesys\stdparse.cpp`, `filesys\tbuf.cpp`, `filesys\vnode.cpp`, `graphics\anim.cpp`, `graphics\bitmap.cpp`, `graphics\bitmapsavedds.cpp`, `graphics\dxut\dx11\dxut.cpp`, `graphics\dxut\dx11\dxutdevice11.cpp`, `graphics\dxut\dx11\dxutmisc.cpp`, `graphics\iloadsavevisitor.cpp`, `graphics\indexbuffer.cpp`, `graphics\lightrend.cpp`, `graphics\meshent.cpp`, `graphics\meshload.cpp`, `graphics\meshread.cpp`, `graphics\meshrend.cpp`, `graphics\openilimagewrapper.cpp`, `graphics\regenassets.cpp`, `graphics\renderhelperthread.cpp`, `graphics\vertexbuffer.cpp`, `graphics\vertexshader.cpp`, `graphics\vid.cpp`, `graphics\vidrend.cpp`, `input\event.cpp`, `input\input.cpp`, `interface\cursor.cpp`, `interface\font.cpp`, `interface\fontsys.cpp`, `interface\icchecklist.cpp`, `interface\icedit.cpp`, `interface\icgauge.cpp`, `interface\iclistbox.cpp`, `interface\iconsole.cpp`, `interface\icontrol.cpp`, `interface\icroot.cpp`, `interface\icslider.cpp`, `interface\icsquaregauge.cpp`, `interface\icticker.cpp`, `interface\iface.cpp`, `interface\iface_util.cpp`, `interface\ifvar.cpp`, `interface\keybind.cpp`, `main\maincmd.cpp`, `main\maininit.cpp`, `main\mainproc.cpp`, `main\runcodes.cpp`, `main\setup.cpp`, `redmemoryfl\redmemorypool.cpp`, `system\debug.cpp`, `system\dlmalloc.cpp`, `system\dtrack.cpp`, `system\dtrack.h`, `system\file.cpp`, `system\guardedbuffer.cpp`, `system\hardware.cpp`, `system\log.cpp`, `system\nlist.h`, `system\ntree.h`, `system\stack.h`, `utilsys\console.cpp`, `utilsys\multilanguage.cpp`, `utilsys\varitem.cpp`, `utilsys\varptr.cpp`, `utilsys\varsys.cpp`

**fun3d** (178): `aimission.cpp`, `aipbuildplans.cpp`, `aiprocess.cpp`, `aiputil.cpp`, `aircraft.cpp`, `anchorrocket.cpp`, `apc.cpp`, `arccannon.cpp`, `armory.cpp`, `armoryclass.cpp`, `artifact.cpp`, `artillery.cpp`, `assaulthover.cpp`, `assaulttank.cpp`, `audiosys.cpp`, `barracks.cpp`, `beam.cpp`, `blinkdevice.cpp`, `boid.cpp`, `boltrenderclass.cpp`, `bomber.cpp`, `bomberbay.cpp`, `bouncebomb.cpp`, `building.cpp`, `bullet.cpp`, `camerapod.cpp`, `cannon.cpp`, `chargegun.cpp`, `chunk.cpp`, `cintools.cpp`, `cockpitradar.cpp`, `collapse.cpp`, `commandpanel.cpp`, `commbunker.cpp`, `commtower.cpp`, `commvehicle.cpp`, `commvehicleh.cpp`, `consolehelper.cpp`, `constructionrig.cpp`, `constructionrigt.cpp`, `craft.cpp`, `craftclass.cpp`, `damagefield.cpp`, `daywrecker.cpp`, `deployable.cpp`, `deploybuilding.cpp`, `deploybuildingh.cpp`, `deposit.cpp`, `dispenser.cpp`, `dummy.cpp`, `engineflame.cpp`, `explosion.cpp`, `explosionclass.cpp`, `extractor.cpp`, `factory.cpp`, `factoryclass.cpp`, `fileutil.cpp`, `flagobject.cpp`, `flaremine.cpp`, `forcefield.cpp`, `gameobject.cpp`, `gameobjectclass.cpp`, `geomrenderclass.cpp`, `grenade.cpp`, `hovercraft.cpp`, `howitzer.cpp`, `imagelauncher.cpp`, `imagemissile.cpp`, `imagerefract.cpp`, `jammertower.cpp`, `jetpack.cpp`, `kingofhill.cpp`, `landcreature.cpp`, `landcreatureclass.cpp`, `lasermissile.cpp`, `laserpopper.cpp`, `lasersight.cpp`, `launcher.cpp`, `leaderround.cpp`, `lightning.cpp`, `loadbar.cpp`, `loadsavegame.cpp`, `lockshell.cpp`, `machinegun.cpp`, `magnetgun.cpp`, `magnetmine.cpp`, `magnetshell.cpp`, `mapradar.cpp`, `mine.cpp`, `minelayer.cpp`, `missile.cpp`, `moneypowerup.cpp`, `morphtank.cpp`, `mortar.cpp`, `motionsensor.cpp`, `multilauncher.cpp`, `navbeacon.cpp`, `objectspawn.cpp`, `ordnance.cpp`, `ordnanceclass.cpp`, `parameterdb.cpp`, `particlerenderclass.cpp`, `person.cpp`, `planners.cpp`, `plant.cpp`, `popper.cpp`, `poweredbuilding.cpp`, `powerplant.cpp`, `powerup.cpp`, `powerupprocess.cpp`, `proximitymine.cpp`, `pulseshell.cpp`, `radardamper.cpp`, `radarlauncher.cpp`, `radarmissile.cpp`, `radarpopper.cpp`, `recycler.cpp`, `recyclervehicle.cpp`, `recyclervehicleh.cpp`, `remotedetonator.cpp`, `salvolauncher.cpp`, `satchelcharge.cpp`, `satchelpack.cpp`, `satellitepanel.cpp`, `sav.cpp`, `scavenger.cpp`, `scavengerh.cpp`, `scrap.cpp`, `scriptutils.cpp`, `seeker.cpp`, `seismicwave.cpp`, `selectiondisplay.cpp`, `servicepowerup.cpp`, `servicetruck.cpp`, `servicetruckh.cpp`, `shieldeffect.cpp`, `shieldtower.cpp`, `shieldupgrade.cpp`, `silo.cpp`, `sniperinterface.cpp`, `snipershell.cpp`, `spawnbuoy.cpp`, `spawnpoint.cpp`, `specialitem.cpp`, `sphererenderclass.cpp`, `spraybomb.cpp`, `spraybuilding.cpp`, `staticrenderclass.cpp`, `statusdisplay.cpp`, `supplydepot.cpp`, `targetinggun.cpp`, `teampanel.cpp`, `teamslots.cpp`, `teleportal.cpp`, `terrainexpose.cpp`, `thermallauncher.cpp`, `thermalmissile.cpp`, `torpedo.cpp`, `torpedolauncher.cpp`, `tracerrenderclass.cpp`, `trackeddeployable.cpp`, `trackedvehicle.cpp`, `trailrenderclass.cpp`, `tripmine.cpp`, `tug.cpp`, `turretcraft.cpp`, `turrettank.cpp`, `twirlrenderclass.cpp`, `twirltrailrenderclass.cpp`, `walker.cpp`, `walkerclass.cpp`, `waverenderclass.cpp`, `weapon.cpp`, `weaponclass.cpp`, `weaponmine.cpp`, `weaponpowerup.cpp`, `wingman.cpp`, `worldpart.cpp`

**gamelgc** (11): `editcolor.cpp`, `editheight.cpp`, `edittexture.cpp`, `exceptionhandler.cpp`, `i76win.cpp`, `inithandler.cpp`, `mcimovie.cpp`, `missionhandler.cpp`, `options.cpp`, `shellhandler.cpp`, `splashscreens.cpp`

**input** (2): `gamekeys.cpp`, `inputevent.cpp`

**network** (21): `cachedmovepacket.cpp`, `chatline.cpp`, `filecrcs.cpp`, `filestocheck.cpp`, `gamespyirc.cpp`, `gamespyvoice.cpp`, `inpacket.cpp`, `joinblocker.cpp`, `mpvehicles.cpp`, `netcommands.cpp`, `netmgr.cpp`, `netvars.cpp`, `packetiomanager.cpp`, `playerinputmanager.cpp`, `playermgr.cpp`, `playertimestepinput.cpp`, `raknetmanager.cpp`, `raknetserverbrowser.cpp`, `recylist.cpp`, `sessionmgr.cpp`, `stjoinhandlers.cpp`

**obj76** (2): `entities.cpp`, `entityclass.cpp`

**pathing** (2): `avoidneighbor.cpp`, `path.cpp`

**renderer** (2): `extrudemesh.cpp`, `sprites.cpp`

**steam** (7): `achievementsgog.cpp`, `achievementssteam.cpp`, `netfriendsgog.cpp`, `netfriendssteam.cpp`, `platformgog.cpp`, `workshop.cpp`, `workshopsteam.cpp`

**terrain** (6): `mapcluster.cpp`, `rain.cpp`, `skypoints.cpp`, `skysprites.cpp`, `terrain.cpp`, `waterlayer.cpp`

**utility** (12): `animtypes.cpp`, `asciiloadsavevisitor.cpp`, `binaryheadersloadsavevisitor.cpp`, `binaryloadsavevisitor.cpp`, `cmdline.cpp`, `heaps.h`, `labelmap.cpp`, `localizewin.cpp`, `luamanager.cpp`, `menu.cpp`, `timemanager.cpp`, `watchdogthread.cpp`

## Remaining gaps

- **Partial RVAs.** This is a file inventory, not a code map. The
  [coverage ledger](COVERAGE.md) binds 825 procedures to modules by decoding
  operands that hold a path-string VA; the remaining procedures have no module
  binding, and only `parameterdb.cpp` has a fully decoded log site.
- **A lower bound.** Files without a logging site are invisible, and an
  embedded path does not prove the code is still linked into a reachable
  function.
- **Header-only units.** `dtrack.h`, `nlist.h`, `ntree.h`, `stack.h` and
  `heaps.h` appear without a `.cpp`, so this inventory cannot say whether the
  code lives in another unit or in an inline expansion.
- **Third-party code.** DXUT, OpenIL, dlmalloc and RakNet appear under engine
  module names; `EXPORTS.md` already separates their exports. The path list
  cannot, by itself, separate vendored from authored files.
- **No behaviour.** Module ownership is read from file names. Nothing here
  shows a call path, a runtime effect or a data layout.
