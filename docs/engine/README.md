# Battlezone Combat Commander engine research

This is the canonical entry point for the engine documentation requested for the game's revival. It combines existing project knowledge, attributed public references and new analysis. **The research is active.** The collected interfaces and initial findings do not constitute a recovered or fully documented engine.

The measured installed target is `battlezone2.exe` **2.0.185** in `V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R`. The user-facing name `battlezone.exe` refers to this installation; no second executable with that filename was selected.

## Read by question

| Topic | Canonical reference |
| --- | --- |
| What is already covered, and what still needs evidence? | [Research plan](RESEARCH-PLAN.md) |
| What is the whole image made of, and what is still unexplained? | [Byte map](BYTE-MAP.md) |
| How much of the engine is actually documented, and what is the gap? | [Coverage ledger](COVERAGE.md) — measured described, anchored and gap bytes |
| Where is every recorded function, including the unresolved ones? | [Complete procedure index](PROCEDURES.md) — one row per inventory entry, evidence status and links to existing descriptions |
| What does the code at each recorded function look like, including the 12,699 with no prose? | [Measured procedure descriptions](PROCEDURE-DESCRIPTIONS.md) — span, instruction and branch census, referenced strings and direct call edges for all 14,122 entries |
| What do the largest undocumented procedures look like? | [Gap worklist](GAP-TOP.md) — census, strings, callees and callers for the top twenty |
| What are the eight largest uncited bodies, concretely? | [Gap contracts](GAP-CONTRACTS.md) — per-body measurements, call sites and caller containment for the ledger's eight largest gap rows |
| What does the entry point do before the engine runs, and where does its code end? | [Entry bootstrap](BOOTSTRAP.md) |
| Which carrier and address space support a native claim? | [Binary carriers](BINARY-CARRIERS.md), existing [capture source record](../iface/SOURCES.md#engine-capture-identity) |
| Is any exported API undocumented, and where does undocumented behaviour live? | [Export surface](EXPORTS.md) and the [object model](OBJECT-MODEL.md) |
| What is each exported function, with its declared contract? | [API reference](API-REFERENCE.md) — one entry for all 412 names |
| Where are the public documents, and which editions are duplicates? | [Source catalog](SOURCES.md) and `source-registry.json` |
| Exact mission callback layout and SDK/native linkage | [Mission ABI](MISSION-ABI.md) |
| Native classes, inheritance and vtable observations | [Object model](OBJECT-MODEL.md) |
| How are object class properties constructed and inherited? | [GameObjectClass loader](OBJECT-CLASS-LOAD.md) — measured fields, conversions and missing-key fallbacks |
| How are model vertices, bounds and split trees prepared? | [Mesh spatial data](GEOMETRY-SPATIAL.md) — packed layout, six function contracts and world-cell insertion |
| What do mission state getters and score setters actually do? | [Mission state and scoreboard](MISSION-STATE.md) — 25 export and 15 internal function contracts |
| How do object health, ownership, team, skill and alive-state APIs behave? | [Object state contracts](OBJECT-STATE.md) — native branches, handle resolution, field access and failure cases |
| Which object position is read or written, and how do motion/interpolation caches behave? | [Object motion contracts](OBJECT-MOTION.md) — all selected overloads, raw/derived transforms, velocity gates and dirty caches |
| Which other tiny functions have exact machine effects? | [Native leaf contracts](LEAF-CONTRACTS.md) — strictly recognized full bodies; counted separately from authored prose |
| What do sun, fog and rain commands change? | [Environment commands](ENVIRONMENT-COMMANDS.md) — bounds, query side effects and persistence limits |
| How does a key event become a named input slot, and what dispatches the console commands? | [Input contracts](CORE-INPUT.md) — the 256-slot name table, its 8 KiB arena, the 32-byte name cap and the 37 hashed dispatch keys; the module closes at 3/3 bound procedures |
| What do the terrain, sky and water loaders actually check? | [Terrain contracts](CORE-TERRAIN.md) — grid repair messages, the 32-multiple size guard, `SKY_`/`WATR`/`.TER`/`.TRN` tags, sky-point clamping and the once-only load flag; the module closes at 10/10 bound procedures |
| How does the pathfinder avoid neighbours, and when does its strip database refuse to grow? | [Pathing contracts](CORE-PATHING.md) — the avoidance pass and the `PATHING DATABASE IS FULL` capacity probe; the module closes at 2/2 bound procedures |
| How are entity bins indexed, per-world heaps laid out and ODF class chains resolved? | [obj76 contracts](CORE-OBJ76.md) — 64-bin rounding, the 16 KiB per-world stride, the entity constructor's index checks and the recursive classLabel resolver; closes at 10/10 |
| How are extruded meshes bounded and sprite textures named? | [Renderer contracts](CORE-RENDERER.md) — the two 8-argument extruders with their vertex/index overflow refusal and the `sprite.stb` bank loader; closes at 3/3 |
| What does the platform layer do for achievements, invites, GOG authorisation and Workshop downloads? | [Steam contracts](CORE-STEAM.md) — 14 bodies including the achievement pair, the shared invite flow, the GOG authorisation byte and the Workshop path under app id `624970` |
| How does the game decide the run state, close a mission and resolve its config file? | [gamelgc contracts](CORE-GAMELGC.md) — 29 bodies covering CLEANUP/PAUSE/EDIT/ESCAPE/SUCCESS/FAILURE run states, the Lua `uirescaler.lua` config resolution and the instant-action shell |
| How are savegames bounded, animation tables indexed and the clock paused? | [utility contracts](CORE-UTILITY.md) — 50 bodies: `Heap_Class` limits, the ASCII and binary load-save guards, `TRANSLATION_TABLE` half-open bounds, prefs and watchdog timing |
| How are the D3D11 index buffers created, locked and released? | [indexbuffer contracts](CORE-INDEXBUFFER.md) — the 19 bodies bound to `core/graphics/indexbuffer.cpp`: the 33-caller creation hub with `D3DFMT_INDEX16`, six 2DRect factories and the 38-caller release |
| How does the engine resolve streams, sub-directories and the custom pilots/saves/editor paths? | [filesys contracts](CORE-FILESYS.md) — the 14 bodies bound to `core/filesys/filesys.cpp`: config dispatch, the three custom-path validators, recursive stream guards and the `Config:` reader |
| How does the engine allocate memory, split chunks and grow its heap? | [dlmalloc contracts](CORE-DLMALLOC.md) — the 10 bodies bound to `core/system/dlmalloc.cpp`: bin scan, chunk split, heap growth, the non-returning `jmp 0x1111411` body and the two entry points |
| How are IFace controls built, styled and drawn? | [icontrol contracts](CORE-ICONTROL.md) — the 14 bodies bound to `core/interface/icontrol.cpp`: command dispatch, action/notification tables, style, geometry, justification, tab order and the text path |
| How does the engine read and write DDS textures? | [bitmapsavedds contracts](CORE-BITMAPSAVEDDS.md) — the 2 bodies bound to `core/graphics/bitmapsavedds.cpp`: the `ret 0xc` reader with its three reports and the 4,967-byte writer chain |
| What are the vertex limits on a Nozzle_Beam effect? | [dummy.cpp contracts](FUN3D-DUMMY.md) — the `Get_Ring` bound, the chunk/ring vertex caps and the three wrappers that build them |
| How does a team's build matrix get parsed and applied? | [Construction rig contracts](FUN3D-CONSTRUCTIONRIG.md) — the four matrix bodies that share one warning and dump all four rows, plus the limb-record initialiser |
| How does the template construction rig differ from the plain one? | [constructionrigt contracts](FUN3D-CONSTRUCTIONRIGT.md) — the four sibling matrix bodies at their own offsets, with the initialiser that resolves the hit-point and limb records |
| How is the sniper scope mesh built and capped? | [sniperinterface.cpp contracts](FUN3D-SNIPERINTERFACE.md) — the per-view guard, the vertex cap message and the Core index-buffer calls |
| What does a craft constructor bind, and how is a damage report checked? | [craft.cpp contracts](FUN3D-CRAFT.md) — the spray and smoke piece set, the `0x101` word written at `0x824`, and the cheat check that compares reported health and ammo |
| How are ODF files opened, cached and parsed? | [parameterdb.cpp contracts](FUN3D-PARAMETERDB.md) — the open-by-name cache hit and miss paths, the `0xc88`-byte label/block parser with its duplicate diagnostics, the recent-ODFs ring and the typed lookup that names the wrong class |
| How does an engine flame get its shared index buffer, and what happens when that fails? | [engineflame.cpp contracts](FUN3D-ENGINEFLAME.md) — the material refusal, the six descriptor slots and the release path that rebuilds the buffer |
| How does a walker find its legs and feet? | [walkerclass.cpp contracts](FUN3D-WALKERCLASS.md) — the single 4,574-byte body that resolves the skeleton nodes, names both foot refusals and reads the ten gait tables |
| What limits a rendered sphere? | [sphererenderclass.cpp contracts](FUN3D-SPHERERENDERCLASS.md) — the vertex and index caps, the shared index buffer and the variable-size frame |
| Which audio backend does the engine use, and how is a 3D sound updated? | [audiosys contracts](FUN3D-AUDIOSYS.md) — DirectSound 8 and XAudio2 setup with their failure literals, voice creation, and the pan/volume update |
| What draws the selection brackets around picked units? | [Selection display contracts](FUN3D-SELECTIONDISPLAY.md) — the 480-byte update helper and the 5,150-byte draw body, with their tables and object fields |
| What happens on a save load, and what can refuse it? | [Load/save game contracts](FUN3D-LOADSAVEGAME.md) — `LoadGame`, the `SaveVersion` gate, the `CLEANUP` switch and the file loader; all six bodies bound to the file |
| How is an AIP plan file read, and which refusals guard a plan change? | [AIP planner contracts](FUN3D-PLANNERS.md) — the `SetAIP` reader, its plan and condition vocabularies, and the `SetPlan` lock/join/same-plan gates |
| What does the radar draw, and when does it fire a blip? | [Cockpit radar contracts](FUN3D-COCKPITRADAR.md) — geometry build with its complexity cap, submission body and the contact loop that requests `blip01.wav`/`warn01b.wav` |
| What does a base object hold, and what does its save record contain? | [GameObject contracts](FUN3D-GAMEOBJECT.md) — constructor, `Init`, the named save fields, the `LoadObjects` join path and the two join ownership switches |
| How is a craft class built from its ODF keys, and how are its walk-cycle frame tables sized? | [CraftClass contracts](FUN3D-CRAFTCLASS.md) — the 15,082-byte constructor, the numbered key families and the two cycle setters; the first contracted file in `fun3d` |
| How does the engine import FBX/XSI meshes and animations? | [meshread contracts](CORE-MESHREAD.md) — the 29 bodies bound to `core/graphics/meshread.cpp`: file headers, animation keys and reduction, envelope matching, vertex/triangle budgets and materials |
| ODF keys, cache, grammar and typed getters | [ODF native investigation](ODF.md) |
| Which source modules and subsystems does the engine contain? | [Module inventory](MODULES.md) |
| CFG grammar, typed variables, console commands and native IFace | Existing [IFACE reference](../IFACE_REFERENCE.md), [dispatch model](../iface/DISPATCH.md), [per-function reference](../iface/FUNCTIONS.md) and [source/evidence boundaries](../iface/SOURCES.md) |
| BZN map layout, version ambiguity and conversion | Existing [BZN compatibility specification](../BZN_COMPAT_SPEC.md), [measured public185 findings](../GBD_PUBLIC185_PORT.md) |
| Native command hook ABI and its actual tests | Existing [development documentation](../DEVELOPMENT.md#native-command-abi) |
| How does a multiplayer game stay in sync, and where can it diverge? | [Network model](NETWORK.md), [networking surface](NETWORK-SURFACE.md) and the existing [MPI findings](../MPI_FINDINGS.md) |
| How are per-turn command buffers, move packets and input codecs implemented? | [Move and input contracts](NETWORK-MOVES.md) — exact append bounds, lifetime, packet fields and codec modes |
| How are session and per-player variables cached, hashed and restored? | [Network variable contracts](NETWORK-VARIABLES.md) — index remapping, cache tables, sentinels and maintenance behavior |
| What does the packet envelope check, and how are packets routed and dispatched? | [Packet contracts](NETWORK-PACKETS.md) — length range, destination sentinels, header CRC and recovered dispatcher table |
| Which history mismatch schedules a resync, and how are sender flags updated? | [Network control contracts](NETWORK-CONTROL.md) — history rings, signed thresholds, pending-turn queue and bounded sender sets |
| What happens when a peer's turns arrive late, and how are missed moves re-sent? | [Input pacing and lag contracts](NETWORK-LAG.md) — the 150/35-unit catch-up gate, two-turn fabrication, `0x87` lost-turn request, `0x88` cached-move resend, lag banner and per-player state dump |
| How does a session detect a dead peer, end, migrate the host and record state blocks? | [Session-end contracts](NETWORK-LIFECYCLE.md) — 512-turn stall poll, invalid kill turns, game-over `0x85` deletion, four migration thresholds, 18-block state ring and the reset/leave paths |
| How are received player lists, names, latency rows and routed payloads applied? | [Player packet contracts](NETWORK-PLAYERS.md) — variable row strides, name clamps, lookup sentinels, warning thresholds and sender-set filters |
| How does the player manager screen a joiner and edit the 16-slot roster? | [Player-manager contracts](NETWORK-PLAYERMGR.md) — five admission gates and reason codes, insert/update rows, two slot clears, row-and-buffer gap closing, the migration switch and the game-stats file |
| How does a console join command reach the multiplayer shell? | [Console command contracts](NETWORK-NETCOMMANDS.md) — mod-list stride and count, `* No Map *` and URL-prefix gates, the shell builder and its leaving tail, the map-select/start branch, the shell dispatcher and the join dialog router |
| How are packed game-state buffers checked, decompressed and consumed? | [State-transfer contracts](NETWORK-STATE.md) — header fields, guards, three checksums over each buffer, diagnostic fallthrough and state-consumption sequence |
| How are host state blocks built and received player rows reconciled? | [Host join contracts](NETWORK-JOIN.md) — header/row writer, player-field application, local save/reload, block comparison and optional dumps |
| How does a joining peer's comparison block arrive, and how are player slots exchanged? | [Handshake contracts](NETWORK-HANDSHAKE.md) — deferred 1,024-byte block adoption, roster registration and the 0xa010-stride slot exchange |
| Does the engine implement voice chat, and how are its devices chosen? | [Voice contracts](NETWORK-VOICE.md) — 16,000 sample-rate write, capture/playback enumeration, `0xdef00003`/`0xdef00002` fallback identifiers and per-device volume clamps |
| How does a master-server response become a row in the server list? | [Server browser contracts](NETWORK-BROWSER.md) — the 1,406-byte row layout, six response gates, key-to-offset map, 16 × `0x36` player rows and the game-type flag packer |
| How does a client leave the lobby and open a RakNet connection, with or without NAT negotiation? | [Connection contracts](NETWORK-CONNECT.md) — four measured bodies, the `+0x28` guard, the `+0x2c` outcome, the last-colon `atoi` port and the `ntohs` NAT path |
| Which network-bound procedures had no page yet? | [Residual contracts](NETWORK-RESIDUAL.md) — the module's last 27 procedures across 14 source files, measured body by body until the ledger reports no uncited network-bound entry |
| How does the shipped audio layer talk to DirectSound, cache files and stream Ogg? | [Audio support contracts](AUDIO-CONTRACTS.md) — 18 measured bodies in `dsutil.cpp`, `audiocache.cpp` and `streamoggsound.cpp`: caps enumeration, mmio chunk walk, buffer fill/lock, cache lookup and the Ogg seek path; [OggManager contracts](AUDIO-OGGMANAGER.md) add the nine manager bodies (setup, play, stop, release, seek callback, slot helpers) |
| What remains in the audio module? | Nothing at the binding lower bound: the two asset drivers (15,416 B) are contracted in [asset regeneration](AUDIO-REGEN.md), which closes audio at 29 of 29 bound procedures |
| How does the variable registry store and expose typed values? | [Variable registry contracts](CORE-VARITEM.md) — the accessors behind one source file with the measured type tag, flag word, scalar and pair slots and the inline string buffer |
| How does a mesh file get accepted, and when is its binary cache rebuilt? | [Mesh opening contracts](CORE-MESH-OPEN.md) — the three X-file magics, the token-loop entry values, the two axis flags and the cache naming, freshness and tag policy |
| How are mesh vertex, normal, colour, texture and triangle streams bounded? | [Mesh chunk contracts](CORE-MESH-CHUNKS.md) — the 60,000 vertex guard, the 8- and 12-byte strides, the two axis flags and the triangle reader's 256-index window |
| How are mesh animations read, and what caps their key tables? | [Mesh animation contracts](CORE-MESH-ANIM.md) — both entry bodies, the two parsers, the 512-key cap, the 48-byte key and the parser call order |
| How does FBX skinning resolve envelopes and bone weights? | [FBX envelope contracts](CORE-MESH-ENVELOPES.md) — the recursive skin walk, the accepted skinning types, the link-mesh resolver and the weight diagnostic's gate |
| What do the remaining FBX importer bodies do? | [FBX import contracts](CORE-MESH-READ-REST.md) — the geometry load, mesh-root path, `ReadFBX` entry, animation layer reader, material import and read, key removal and feature reconciliation; the file closes at 29/29 bound procedures |
| How would the networking layer be improved for multiplayer? | [Networking improvement design](NETWORK-IMPROVEMENTS.md) — wire format, digest ring, staged delivery |
| Current-world input, motion and jet observations | Existing [MPI motion trace](../MPI_MOTION_TRACE.md), [object trace](../OBJECT_TRACE.md), [jet trace](../JET_TRACE.md) |
| What belongs in published VRV source? | Existing [provenance](../PROVENANCE.md) and [licensing](../LICENSING.md) |

Each topic has one authored explanation. Existing documents remain canonical; the table links them rather than recreating them. Public source editions are registered once by source identity and content hash. Source text and authored interpretation are separate artifacts: the former preserves attribution, while the latter records the evidence and remaining uncertainty.

## Evidence location

The sibling `_BZ_REA` workspace contains the REA installation, collection/search tools and complete local analysis records. Engine binaries, captured sections, SDK payloads, Ghidra databases and full decompiler output remain outside the VRV source tree. Topic documents reference hashes, Evidence IDs and stable relative paths to those local records; a public checkout alone does not contain every private evidence artifact.

The raw public web archive is retained once in `_BZ_REA/corpus/web`. The local source store here holds normalized public documentation with exact-identity deduplication. Its `.gitignore` keeps third-party reference payloads out of accidental publication. No upstream redistribution grant is inferred from a readable public URL.

## Version discipline

Core author guides identify **2.0.185**. The collected maintainer patch notes identify **2.0.200**, and some archived SDK/extension references describe later builds. Historical Battlezone II source and extension APIs have their own identities. A newer document is useful evidence of that edition; it does not establish that its APIs exist or behave the same in the installed public build.

All native addresses are reported as an **RVA plus a named carrier**. An absolute address without its image base and artifact hash is insufficient. Source statements, byte observations, static interpretations, prior runtime reports and new runtime observations remain distinct evidence categories.
