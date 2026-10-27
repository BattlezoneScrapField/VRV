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
| Target/build/carrier identity | Vetted in [Binary carriers](BINARY-CARRIERS.md): both carriers' identities, relocation check, per-section comparison and the RVA-plus-carrier convention | Bind every remaining native result to a carrier; the cause of the protected-code difference stays unattributed |
| Exported API versus internal code | [Export surface](EXPORTS.md): all 892 export rows assigned to owners; the 412-name engine API is fully declared; 14,122-procedure internal inventory | Name internal subsystems (ODF, AI, resource, render) and give each a bounded, call-path-backed account |
| Internal module structure | [Module inventory](MODULES.md): 318 source paths in 12 modules recovered from debug `__FILE__` literals, 74 build stamps, coverage map to named files | Bind files to RVAs; every module but `parameterdb.cpp` is inventoried, not located |
| Mission SDK ABI and callbacks | Installed header/library, LuaMission imports, clean native bridge entry | Complete field offsets/prototypes, exact linkage and cross-version callback matrix |
| Object model and lifecycle | [Object model](OBJECT-MODEL.md): 811 classes, 830 locators/vftables, 651/651 historical tables revalidated, family and hierarchy observations | Data layout, member offsets, lifecycle paths, virtual-slot signatures and the ODF `classLabel` mapping |
| Resource filesystem and lookup | Installed root CFG, Workshop docs, existing IFACE resource notes | Trace filename normalization, lookup priority, archive/file indexing, cache lifetime and invalidation |
| ODF parser and typed properties | [ODF reference](ODF.md): all 17 exports accounted for, ParameterDB identified, case-folded CRC-32 keys verified, three-level cache, recovered grammar, duplicate diagnostics, per-type coercion, 15/32-byte inline truncation, `%n` hardening, reference-counted lifetime | Long-value path, the 32-bit record companion, severity semantics, class-validation trigger sites, the post-open calls on the already-open path |
| CFG, VarSys and IFace | Existing broad [IFACE documentation](../IFACE_REFERENCE.md) | Its [explicit open questions](../iface/SOURCES.md#open-questions-and-honest-limits): dynamic registry, argument grammars, unresolved commands and state-dependent behavior |
| Simulation/world scheduler | Existing motion, input and public185 adapter findings | Native timestep/world transitions, prediction/replay ordering, determinism and scheduler call paths |
| Physics, collision and locomotion | Existing hover/jet/object traces and declared ODF parameters | Collision shapes, contact resolution, movement integration, terrain interaction and verified numerical contracts |
| Orders, AI tasks, AIPs and paths | Complete AIP guide, installed AIPs, existing AI tactics and order code | Native task state machines, plan dispatch, navigation/path search and scheduling relationships |
| Economy, construction and teams | ODF/AIP interfaces and mission SDK declarations | Native ownership, alliances, resource accounting, production queues and state transitions |
| Weapons, damage and effects | ODF/render guides, existing public185 damage/bullet adapter findings | Native projectile/beam/hit resolution, damage scaling/order, effect lifetime and attribution |
| Rendering, terrain, models and animation | Author model/material tutorials, installed resources and imports | Submission pipeline, terrain LOD, visibility/culling, material/shader selection, animation data and engine invariants |
| Binary resource formats | BZN tools, installed signatures and existing map conversion proofs | Version-specific TER/SKY/WAT/MSH/MSHA/BMF/BM2/PAK layouts; independent parse/roundtrip validation |
| Save/load and serialization | BZN compatibility docs, mission callbacks and project save-shape tests | Full game-save schema, object fixups, handle persistence, load ordering and resync differences |
| Networking and multiplayer | RakNet-named exports/imports, existing MPI reports | Protocol/message schemas, lockstep transport, command history, late join, resync and failure recovery |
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

Next native front: the interaction between `parameterdb.cpp` class labels and
the object model — the seven special ODF labels, the class-kind validation
messages and the mapping from `classLabel` to the 830 recovered vtables.

No new game process has been launched for this pass. Historical capture
evidence is reusable but does not prove a new gameplay observation. Future
runtime questions will require an exact process/module identity and a declared
observation scope before their results can close the corresponding gaps.

## Further source discovery

Continue from original developer SDK/readme/network notes, maintainer guides and patch history, format-tool author repositories, released mission templates, asset-tool documentation, installed configuration/schema examples and the engine's own observable interfaces. Record unavailable sources and exact retrieval failures; search snippets or a familiar filename do not count as an archived document body.
