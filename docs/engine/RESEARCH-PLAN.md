# Engine research coverage and open work

The full objective is to collect the documentation and implementation knowledge needed to revive the game, from every relevant source found, without parallel copies of the same knowledge. Work remains open until the required interfaces, data formats and engine subsystems below have useful evidence-backed references. Source inventories and passing documentation checks do not prove implementation coverage.

## Completion evidence

1. The requested documentation directory provides a stable topic index and one canonical explanation per topic. Existing VRV references remain linked, not rewritten.
2. A source registry identifies author, URL/commit, edition, retrieval context and hashes. Reimporting unchanged sources adds no duplicate body; different editions remain distinct.
3. Native findings bind to the actual public185 target or to an explicitly identified historical capture. Function boundaries, signatures and carrier/base differences are checked before semantic claims.
4. Every subsystem below has a documented interface/data model and a bounded implementation account where evidence is available. Missing source, undecoded code and untested behavior are recorded as open work, not silently marked complete.
5. Claims useful for reconstruction distinguish static reasoning from actual behavior. Format compatibility, ABI fixtures, load success, gameplay and multiplayer acceptance require appropriately scoped evidence.
6. Cross-links, source hashes, deduplication and reproducible extraction checks pass for the final recorded corpus. Those checks validate documentation artifacts, not the whole engine.

## Coverage ledger

| Area | Evidence currently available | Remaining investigation |
| --- | --- | --- |
| **Documentation coverage itself** | [Coverage ledger](COVERAGE.md) is the current count authority for the 14,122 recorded procedures, including described, declaration-only, anchored and gap sets. Its citation counts are proxies, not semantic completion. The separate [native leaf contracts](LEAF-CONTRACTS.md) records exact small-body effects, excluded from authored percentages; [every-procedure navigation](PROCEDURES.md) keeps unresolved rows explicit | Continue the [gap worklist](GAP-TOP.md), finish the partially interpreted class loader, geometry consumers and environment dispatcher; extend recognition over the 412,863 unattributed bytes; replace legacy citation proxies with reviewed contracts |
| Whole-image byte accounting | [Byte map](BYTE-MAP.md): every one of 5,316,976 file bytes assigned to one class; `.text` 87.84% inside inventory rows, 67.44% of the remainder shown to be truncated row tails; `.rdata` 41.8% unattributed with a target census of its 48,410 pointer-shaped dwords; `.data` RTTI (850 names) and bss reservation separated; the entry stub's control-flow graph measured at [entry bootstrap](BOOTSTRAP.md) as an executable prefix of at least 10,097 bytes, past the inventory's 9,995-byte cut | Extend truncated rows mechanically; name the sparse read-only record arrays; the encrypted boot payload stays outside static reach |
| Target/build/carrier identity | Vetted in [Binary carriers](BINARY-CARRIERS.md): both carriers' identities, relocation check, per-section comparison and the RVA-plus-carrier convention; the [byte map](BYTE-MAP.md) now locates the entry point inside `.bind` and finds no bound-import directory there | Bind every remaining native result to a carrier; the protected-code difference is attributed to the boot section, and the boot phase itself is not statically readable |
| Exported API versus internal code | [Export surface](EXPORTS.md): all 892 export rows assigned to owners; the 412-name engine API is fully declared; [API reference](API-REFERENCE.md) gives every one of the 412 names its declaration, ordinal, RVA and measured span; 14,122-procedure internal inventory | Name internal subsystems (ODF, AI, resource, render) and give each a bounded, call-path-backed account |
| Internal module structure | [Module inventory](MODULES.md): 318 source paths in 12 modules recovered from debug `__FILE__` literals, 74 build stamps, coverage map to named files; [coverage ledger](COVERAGE.md) binds 825 procedures / 514,406 bytes to those modules by decoded path-string operands | Bind the remaining procedures to files; `parameterdb.cpp` is still the only fully decoded log site |
| Mission SDK ABI and callbacks | Installed header/library, LuaMission imports, clean native bridge entry | Complete field offsets/prototypes, exact linkage and cross-version callback matrix |
| Object model and lifecycle | [Object model](OBJECT-MODEL.md): 811 classes, 830 locators/vftables, 651/651 historical tables revalidated; [GameObjectClass construction](OBJECT-CLASS-LOAD.md) binds its constructor to RTTI and documents selected member offsets, coercion and inherited defaults | Remaining member layout and constructor phases, lifecycle paths, virtual-slot signatures and the ODF `classLabel` mapping |
| Resource filesystem and lookup | Installed root CFG, Workshop docs, existing IFACE resource notes | Trace filename normalization, lookup priority, archive/file indexing, cache lifetime and invalidation |
| ODF parser and typed properties | [ODF reference](ODF.md): all 17 exports accounted for, ParameterDB identified, case-folded CRC-32 keys verified, three-level cache, recovered grammar, duplicate diagnostics, per-type coercion, 15/32-byte inline truncation, `%n` hardening, reference-counted lifetime | Long-value path, the 32-bit record companion, severity semantics, class-validation trigger sites, the post-open calls on the already-open path |
| CFG, VarSys and IFace | Existing broad [IFACE documentation](../IFACE_REFERENCE.md); [dispatch model](../iface/DISPATCH.md) and [per-function reference](../iface/FUNCTIONS.md): 28 analysed handlers, 420 command names with a located key comparison (269 blocks, 126 span sites, 25 text sites), 31 registrars and 112 callees on public185; [variable registry contracts](CORE-VARITEM.md) cover every accessor of one `varitem.cpp` file (17 bodies, 3,151 B) with the measured type tag, flag word and value slots, leaving the registry policy itself open | Its [explicit open questions](../iface/SOURCES.md#open-questions-and-honest-limits): state-dependent behavior, commands whose branch block is a fragment, and the runtime registry |
| Simulation/world scheduler | Existing motion, input and public185 adapter findings | Native timestep/world transitions, prediction/replay ordering, determinism and scheduler call paths |
| Physics, collision and locomotion | Existing hover/jet/object traces and declared ODF parameters | Collision shapes, contact resolution, movement integration, terrain interaction and verified numerical contracts |
| Orders, AI tasks, AIPs and paths | Complete AIP guide, installed AIPs, existing AI tactics and order code | Native task state machines, plan dispatch, navigation/path search and scheduling relationships |
| Economy, construction and teams | ODF/AIP interfaces and SDK declarations; [mission state](MISSION-STATE.md) gives 25 exported and 15 internal contracts, scoreboard layout, world-zero write guards and aggregate propagation; [class construction](OBJECT-CLASS-LOAD.md) explains cost/time defaults | Native ownership, alliances, resource accounting, production queues and remaining state transitions |
| Weapons, damage and effects | ODF/render guides, existing public185 damage/bullet adapter findings | Native projectile/beam/hit resolution, damage scaling/order, effect lifetime and attribution |
| Rendering, terrain, models and animation | Author tutorials, installed resources and imports; [environment commands](ENVIRONMENT-COMMANDS.md) explains selected sun/fog/rain assignments, bounds, rebuilds and persistence limits; [mesh opening contracts](CORE-MESH-OPEN.md) give the X-file magics, the token-entry values and the `.msh` cache naming, freshness and tag policy, and [mesh chunk contracts](CORE-MESH-CHUNKS.md) bound the five stream readers; [mesh animation contracts](CORE-MESH-ANIM.md) cover both animation entry bodies, the two parsers and the three key readers (512-key cap, 48-byte key); [FBX envelope contracts](CORE-MESH-ENVELOPES.md) follow the recursive skin walk, the accepted skinning types and the link-mesh resolver | Remaining environment branches and helpers, submission pipeline, terrain LOD, visibility/culling, material/shader selection, animation data and engine invariants |
| Binary resource formats | BZN tools, installed signatures and existing map conversion proofs | Version-specific TER/SKY/WAT/MSH/MSHA/BMF/BM2/PAK layouts; independent parse/roundtrip validation |
| Save/load and serialization | BZN compatibility docs, mission callbacks and project save-shape tests | Full game-save schema, object fixups, handle persistence, load ordering and resync differences |
| Audio | [Audio support contracts](AUDIO-CONTRACTS.md) document the 18 DirectSound, audio-cache and Ogg-stream bodies in `dsutil.cpp`, `audiocache.cpp` and `streamoggsound.cpp`; [OggManager contracts](AUDIO-OGGMANAGER.md) add the nine setup/play/stop/release bodies. [Asset regeneration contracts](AUDIO-REGEN.md) close the module at 29 of 29 bound procedures with the two drivers (15,416 B) |
| Networking and multiplayer | [Network model](NETWORK.md) and [surface](NETWORK-SURFACE.md) retain topology and attribution. Complete bounded bodies now support [moves/input](NETWORK-MOVES.md), [variables](NETWORK-VARIABLES.md), [packet routes/checksum](NETWORK-PACKETS.md) and [history/resync control](NETWORK-CONTROL.md), [player packets](NETWORK-PLAYERS.md) and [received-state consumption](NETWORK-STATE.md) and [host join construction/application](NETWORK-JOIN.md) and [handshake/slot exchange](NETWORK-HANDSHAKE.md) and [voice initialization/devices](NETWORK-VOICE.md) and [server-browser response rows](NETWORK-BROWSER.md) and [input pacing/lag and resend](NETWORK-LAG.md) and [session end/teardown](NETWORK-LIFECYCLE.md) and [player-manager admission/roster](NETWORK-PLAYERMGR.md) and [console commands/shell](NETWORK-NETCOMMANDS.md) and [the module's residual contracts](NETWORK-RESIDUAL.md): strict 1,403-byte append maximum, 4..1,443-byte send envelope, 33 high-type routes, 18-entry history ring, signed scheduling thresholds and pending-turn queue. [Improvement design](NETWORK-IMPROVEMENTS.md) remains a proposal; existing MPI reports carry scoped runtime evidence | Remaining handler payloads, cross-packet ordering, history producer and world-state coverage, state serialization schema, recovery execution, object-level divergence attribution, two-client acceptance |
| Audio, voice and media | Native middleware imports and author configuration | Spatialization, mixer/channel policy, streaming, codec boundaries and playback lifecycle |
| Platform/tooling/editor | Launch flags, legacy editor document, SDK, baking/model tutorials | Tool-version compatibility, asset-conversion contracts, diagnostics and repeatable authoring workflow |

## Current execution

The deeper pass settled the carrier, mission-ABI, object-model and
ODF-wrapper fronts, then opened the layer below them. Public-source
integration with deduplication is recorded in the [source catalog](SOURCES.md)
and `source-registry.json`; the exact mission ABI/linkage is in
[Mission ABI](MISSION-ABI.md); carrier provenance and rebasing are in
[Binary carriers](BINARY-CARRIERS.md); native RTTI validation is in
[Object model](OBJECT-MODEL.md).

The ODF front is now closed to the depth the static evidence allows:
[ODF](ODF.md) carries the ParameterDB identity, the verified CRC-32 key
scheme, the three-level cache, the parser grammar, the duplicate policy, every
typed coercion and the refcounted lifetime. The same pass recovered the
engine's own source layout in [Module inventory](MODULES.md), which turns the
remaining coverage areas from descriptions into named files.

The console layer is now documented to the same boundary. [Dispatch
model](../iface/DISPATCH.md) records how an item is created and typed and how a
command name becomes a CRC branch; [per-function
reference](../iface/FUNCTIONS.md) carries one row for every registered command
name, every registrar and every function the branch bodies call: 447 names in,
269 attributed branches out. Of the other 178, 126 sit on a handler with no
recorded procedure and had their CRC compared in the span by linear
disassembly, 25 more appear as a `cmp` immediate inside their handler
function's bytes, and 27 have no compared key anywhere in `.text`. Both pages
state what a fragment or a test site does *not* prove.

Next native front: the interaction between `parameterdb.cpp` class labels and
the object model — the seven special ODF labels, the class-kind validation
messages and the mapping from `classLabel` to the 830 recovered vtables.

The multiplayer front is now opened to its evidence boundary in [Network
model](NETWORK.md) and [the networking surface](NETWORK-SURFACE.md): the
session/resync state vocabulary, the per-turn command buffer and its three
overflow guards, the join state transfer with its six CRC words, the netvar
families, and the procedures that log each failure. The page separates what a
static image proves from what a two-client run still has to establish, and
ranks the desync causes and the changes that would pay off first.

The whole-image census is now measured rather than assumed. [Byte map](BYTE-MAP.md)
assigns every file byte to exactly one class and checks the arithmetic in
`tools/verify_byte_map.py`: 5,316,976 of 5,316,976 bytes, six sections, no gap and
no double claim. Two findings came out of it that no subsystem page could state.
First, the `.text` remainder is not missing discovery -- 67% of it begins exactly
where a recorded inventory row ends, so the inventory truncates bodies at branch
boundaries and the fix is row length. Second, the image's `AddressOfEntryPoint`
is RVA `0xa973310`, inside `.bind`, where a 9,995-byte position-independent
bootstrap sits in front of 137,317 bytes of 7.998-bit payload and no bound-import
directory exists: the boot phase decrypts code, which is why a static scan of the
file and the loaded module differ. The [entry bootstrap](BOOTSTRAP.md) page then
measures that boundary against the code itself: following the entry's branches
reaches 25 instructions past the inventory's cut and ends in a return, so the
executable prefix is at least 10,097 bytes -- the cut is a lower bound, and the
first 102 bytes counted as payload are loader code. The `.data` census also settles where the class
names live -- 850 RTTI type-descriptor names, none of them in `.rdata`.

The exported-function layer is now closed to the evidence boundary. [API
reference](API-REFERENCE.md) carries one entry for each of the 412 declared
engine functions -- declaration, header comment, ordinal, VA, RVA and measured
span -- and refuses to build a row whose procedure start it cannot find. That
is 446 of 446 export rows; it says nothing about the 13,318 `FUN_` procedures
and nothing about run-time behaviour.

[Networking improvement design](NETWORK-IMPROVEMENTS.md) now carries the change
front that [Network model](NETWORK.md) only ranked: a versioned wire format, a
chunked turn channel that removes the 1,404-byte cliff, an order-independent
digest ring that localises the first divergent turn, keyframe/delta join and
resync, and a five-stage delivery plan with a rollback and an acceptance test
per stage. It is a design document; none of it has been built or measured.

Documentation coverage is now measured rather than asserted. [Coverage
ledger](COVERAGE.md) places every inventory row in exactly one of two sets:
anchored (an interface entry, a topic citation or a decoded module binding) or
gap. These are row sets: overlapping spans prevent interpreting their byte
sums as a disjoint byte partition. The generated ledger owns current counts,
including 412,863 `.text` bytes outside every inventory row.
The same pass binds 825 procedures to their source module, which
[MODULES.md](MODULES.md) previously could not do.

The new [mission-state reference](MISSION-STATE.md) adds 40 function contracts;
[GameObjectClass construction](OBJECT-CLASS-LOAD.md) and
[environment commands](ENVIRONMENT-COMMANDS.md) give bounded accounts of two
large internal bodies. That adds 42 topic-cited procedures / 39,085 span bytes
to the described set. Full-body spans are a citation measure: the two large
bodies still contain explicitly unreviewed phases. Their size is not evidence
that every instruction is understood. The geometry helper and five supporting
functions are now described in [mesh spatial data](GEOMETRY-SPATIAL.md), with
packed output layouts, bounds, split-tree storage and world-cell insertion.
Sorting/query consumers and parts of the source mesh schema still need
investigation. Separately, the generated [native leaf contracts](LEAF-CONTRACTS.md)
describes strictly recognized complete tiny bodies. These machine contracts
remain outside the authored citation percentage; unrecognized instructions
and overlapping spans are excluded.

No new game process has been launched for this pass. Historical capture
evidence is reusable but does not prove a new gameplay observation. Future
runtime questions will require an exact process/module identity and a declared
observation scope before their results can close the corresponding gaps.

The simulation layer has its first contracted file. [CraftClass
contracts](FUN3D-CRAFTCLASS.md) close all three bodies bound to
`fun3d/craftclass.cpp` -- 15,082 + 1,215 + 925 bytes -- and the module stays
open at 238 uncited procedures. The largest of the three is the `CraftClass`
construction path: an SEH frame, the documented `GameObjectClass` construction
at `0x157a45`, then 108 calls to `0x16979a` and 53 to `0x16b037` while numbered
key families (`modeText%d`, `damageEffect%d`, the `Aim12*` timings, the
`CondAddAmmo*` family) are formatted and read. The two small bodies are the
walk-cycle frame setters, and both route every table size through the
`SetNumFrames`/`SetPosition` bounds checks rather than storing directly. What
the keys mean to gameplay is not established by the constructor, and nothing
was executed.

The base-object file is contracted next. [GameObject
contracts](FUN3D-GAMEOBJECT.md) close all nine bodies bound to
`fun3d/gameobject.cpp` -- 9,109 bytes -- and `fun3d` still stays open. The save
writer names its fields one key at a time (`illumination`, `saveFlags`,
`EffectsMask`, the `*Shot`/`*Collide` attribution family, `curHealth`,
`maxHealth`, `targetHandle`, `my_DPID`, `isLocked`), while the loader refuses a
duplicate `classLabel` instead of binding the wrong class and recomputes
`isUser` from a DPID on join. `GameObject::Copy` is a live 82-byte stub that
only logs its own deprecation, and the remote ownership path is gated on the
join flag at `0x123d730`. Field meaning beyond the measured reads and writes is
not established, and nothing was executed.

The AI plan layer and the cockpit radar are now contracted to their file
boundaries. [AIP planner contracts](FUN3D-PLANNERS.md) read the plan reader:
it resolves the plan types (`BuildMinimums`, `Explorer`, `Attacker`,
`DefendArea`, `SwitchAIP`, `Deployer`, and the rest), the condition key family
(`planConditionClass`, `planConditionPath`, `planCompare`, the numbered
variants) and the operator vocabulary from `Exists` to `NotPathExists`, and it
honours a Lua plan path through `.lua`/`InitAIPLua`. The `SetPlan` export is a
gate, not a setter: an AIP lock byte at `0x13bb0b6`, the join flag at
`0x123d730` and a same-plan check can each refuse the change. [Cockpit radar
contracts](FUN3D-COCKPITRADAR.md) measure the geometry build with its
complexity cap, the submission body, and the contact loop that plays
`blip01.wav` and `warn01b.wav`. Neither page claims which plan an AIP picks at
run time or which condition fires a blip, and nothing was executed.

The selection overlay and the whole load file are contracted. [Selection
display contracts](FUN3D-SELECTIONDISPLAY.md) measure the 480-byte update
helper and the 5,150-byte draw body: the selected-object walk (`0x1b6fdf`
eight times), the position helpers, the display tables from `0x11fd1a0` to
`0x11fd674`, and the four words at `0x13dc270`-`0x13dc27c`. [Load/save game
contracts](FUN3D-LOADSAVEGAME.md) close all six bodies bound to
`loadsavegame.cpp`: `LoadGame` with its `SaveVersion too old` refusal, the
`binarySave`/`saveGame`/`saveTimestamp`/`saveConfig` inputs, the `pathing.ini`
and `clsn.odf` reload, the two `CLEANUP` switches (prompted and unprompted) and
the file loader that delegates back into the main body. The on-disk save schema
and the object fixup order remain open, and nothing was executed.

The construction rig and the engine's own audio layer are contracted.
[Construction rig contracts](FUN3D-CONSTRUCTIONRIG.md) measure the four
build-matrix bodies that share one warning and dump `Mat r`/`u`/`f`/`p`, the
parse/apply split between them, and the rig initialiser that resolves
`hp_special`, `hp_com` and the `rfoot`/`rf_cntrl`/`lfoot`/`lf_cntrl` limb
records. [audiosys contracts](FUN3D-AUDIOSYS.md) cover both backends the file
routes through: DirectSound 8 setup (with the soft `Enjoy the silence` failure
and the `setup complete` success line), XAudio2 initialisation with its
channel cap, voice and buffer creation, and the 3D update that sets pan and
volume. The file's branches are static; which backend the shipped build takes
is not established. Nothing was executed.

The particle-beam file and the template construction rig are contracted.
[dummy.cpp contracts](FUN3D-DUMMY.md) bound the `Nozzle_Beam::Get_Ring`
accessor and the mesh builder's two vertex caps (chunk and ring), and show the
three wrappers that allocate the beam block and, in the last one, call the
documented `GameObject` constructor. [constructionrigt
contracts](FUN3D-CONSTRUCTIONRIGT.md) measure the sibling of the rig file: the
same four-body shape and the same four row dumps, at its own offsets
(`0xa04`/`0xa30`) and with its own delegates. That shared shape is an inference
from the literals, not proof that both files serve one purpose; nothing was
executed.

The parameter database is contracted. [parameterdb.cpp
contracts](FUN3D-PARAMETERDB.md) follow one ODF from the open-by-name entry
point through the cache at `0xb65bd94` into the `0xc88`-byte parser, and name
every refusal the parser can emit: duplicate block, duplicate label, insert
failure, malformed ODF. The same page measures the recent-ODFs ring that backs
the `Recently opened ODFs:` dump and the typed lookup that reports a wrong
`GameObjectClass` as `WeaponClass` or `OrdnanceClass`. The cache node stride and
string offset come from the loop, not from a layout declaration; nothing was
executed.

The craft base and the walker are contracted. [craft.cpp
contracts](FUN3D-CRAFT.md) measure the constructor that binds the spray and smoke
pieces and writes `0x101` at `0x824`, and the damage path that compares the
reported health and ammo against the object and reports `Possible cheating
detected`. [walkerclass.cpp contracts](FUN3D-WALKERCLASS.md) cover the single
4,574-byte body that resolves thirty-four skeleton nodes, names both foot
refusals in the ODF's own words, and reads the ten gait tables. Neither page
decodes the gait data or proves the cheat check acts on a mismatch; nothing was
executed.

Three render-side files are contracted. [sniperinterface.cpp
contracts](FUN3D-SNIPERINTERFACE.md) measure the scope mesh build, its per-view
early-out and its vertex cap. [engineflame.cpp contracts](FUN3D-ENGINEFLAME.md)
pair the flame setup, which refuses a mesh without a material, with the release
path that reports `Could not create shared indexbuffer for EngineFlame :(`.
[sphererenderclass.cpp contracts](FUN3D-SPHERERENDERCLASS.md) measure the two
literal caps on a sphere mesh (verts and indices) and the shared buffer that
feeds it. None of the three decodes the geometry it submits; nothing was
executed.

## Further source discovery

Continue from original developer SDK/readme/network notes, maintainer guides and patch history, format-tool author repositories, released mission templates, asset-tool documentation, installed configuration/schema examples and the engine's own observable interfaces. Record unavailable sources and exact retrieval failures; search snippets or a familiar filename do not count as an archived document body.
