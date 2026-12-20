# SAIHANDOFF XVI + Addendum A results (18 December 2026)

Scope: VRV 0.5.2, source base `vrv_17.12.26-T21-48-39.zip`. No Steam
Workshop publication was performed.

## Addendum A — portable maps and cross-mod compatibility

### Implemented

- `src/shared/MapCreator.h`: map `.inf` files are stock BZCC files by default.
  VRV's sandbox/ride metadata moved to a separate `<stem>.vrvmeta` sidecar
  (`Meta`, `SavedMeta`, `SandboxMeta`); `WithoutVrvSection`/`VrvSection`/
  `VrvInf` keep stock files clean and merge metadata back only in VRV runtime.
  `StrategyInf(name, old)` preserves unknown native `.inf` fields/sections and
  adds stock strategy defaults without `ExtraOptions = "VRV"`.
  `StockCraftBzn` maps VSR-named craft ODFs (`ivtank_vsr`, `ivscout_vsr`,
  `fvscout_vsr`, `ivrecy_vsr`) to stock craft names in the BZN while keeping
  the ride hint for VRV runtime.
- `src/shared/MapCreatorHost.h`: `MissionInf()` reads `.inf` and appends the
  separate `.vrvmeta` sidecar (VFS first, then newest under profile addon).
- `src/shared/EditorSaveHost.cpp`, `EditorTerrainHost.cpp`, `MapPreparation.cpp`,
  `MyMaps.h`: Save, incremental backup, deployment, project load, alias
  companions and T-440 projection now write/read `.vrvmeta` separately; VRV
  startup projects the sidecar into the VFS `.inf` for VRV loads only, leaving
  the on-disk stock `.inf` untouched.
- `tools/vrv_portable.py` (new, stdlib only): recursive dependency resolver and
  transactional portable package exporter.
  - Classifies dependencies as Stock / VRV / VSR / third-party / map-local /
    missing / runtime / unresolved-rights across ODF inheritance, models,
    textures, animations, terrain/sky/water, sounds, FX, weapons, AI config,
    shell config, mission DLLs and metadata.
  - Converts BZN 200/mixed extension records to stock 185 via `bzn_compat`,
    projects `VrvPrepare.dll` to `Strategy02.dll` with a stock strategy `.inf`,
    moves `[VRV]`/`ExtraOptions = "VRV"` into `metadata/vrv.json` +
    `<stem>.vrvmeta`, and explains every feature/conversion in the report.
  - Copies the transitive closure of permitted non-stock dependencies while
    preserving relative paths; never copies whole mods; refuses unpermitted
    VSR/third-party assets (`MOD DEPENDENCY REQUIRED`, `UNRESOLVED_RIGHTS`);
    namespaced conflicting basenames (`vrvpm_<8hex>_<name>`) and rewrites text
    and binary BZN string references; enforces 128 MiB / 4096 files / 4096 deps
    limits; writes transactionally and self-verifies before atomic rename.
  - Status labels: `STOCK COMPATIBLE`, `PORTABLE WITH INCLUDED ASSETS`,
    `MOD DEPENDENCY REQUIRED`, `VRV RUNTIME REQUIRED`, `UNVERIFIED`.
  - Commands: `inspect`, `export`, `verify`, `semantics`, `roundtrip`.
- `tools/Test-PortableMap.ps1` (new): isolated stock/VSR/VRV mission or editor
  launcher (unique profile/config, only its own PID stopped, logs copied).
- `tools/Export-EvidenceBundle.py` (Wave VII): materialises plain-file evidence
  because `New-VrvSourcePack.ps1` excludes archive extensions and >8 MiB files.

### Verification (current tree)

- `tests/test_vrv_portable.py`: 12/12 PASS — stock map, sidecar/unknown-field
  preservation, recursive map-local assets, conflict namespacing + BZN rewrite,
  VSR permission gate, missing dependency, BZN 185 conversion + VrvPrepare
  projection, VRV-only metadata status, transactional/refuse-overwrite/tamper
  verification, no absolute-path leakage, craft portability, lossless semantic
  round trip.
- `Test-MapCreator.ps1`: 1249 checks PASS (Debug + Release; 5 maps read back as
  2.0.185 craft; worlds/fill textures stock). `Test-EditorSave.ps1`: 73 checks
  PASS. `Test-MapCompatibility.ps1`: 17 Python + 20 native BZN + 12 preparation
  shell checks PASS.
- Real saved map `vac1_1` (from the owner profile, exported from a copy):
  - Export status `STOCK COMPATIBLE`; 8 files, 5,791,656 bytes; verify OK;
    craft `ivtank_vsr` -> `ivtank`, `ride = ivtank` preserved in metadata.
  - Stock BZCC 2.0.185 (config mounts only `@mydocsdir\addon`,
    `bz2r_res`, `maps`, `bz2r_loc`; exe SHA-256
    `2319FB1CBB3A1D35E8D3FFDDB501F8B9518DB1C9EBAB893D34D7024D8535F426`):
    mission `PASS` — `Loaded from file vac1_1.bzn`, `[Mission] Entering run
    code [RUN]`, 0 load/crash errors. Editor launch `/edit` loaded the map
    but stock 2.0.185 did not report an editor run code; marked
    `UNVERIFIED_EDITOR_NOT_CONFIRMED` (no false PASS).
  - VSR (workshop 1325933293 + its assetDependencies): mission `PASS` with
    `Loaded from file` + `[RUN]`.
  - VRV (dist package + VSR + dependency packs, rebuilt current DLLs
    0.5.2+native.77ea725f82a7-dirty.20261217T214726Z): mission `PASS` and
    editor `PASS` with `[Mission] Entering run code [EDIT]`, `Edit Mode
    Entered`; VRV.log confirms sidecar consumption (`Map Creator: the player
    changes from ivtank into ivtank_vsr`, `vac1_1.bzn plays as a sandbox`).
- Conflict-isolation real package: `vac1_1` with a modified map-local
  `ivtank.odf` exported as `PORTABLE WITH INCLUDED ASSETS`; 1 conflict detected,
  asset namespaced to `vrvpm_90624160_ivtank.odf`, BZN token rewritten; loaded
  and entered `[RUN]` in stock BZCC (`receipts/stock-mission-conflict`).
- `mod/Data/Maps/Gram` (VSR map): exported status `MOD DEPENDENCY REQUIRED`
  because its `.inf` requires `mpvehiclesvsr.odf`, `stratstartingvsr.odf`,
  `STvsrcheck.odf` from VSR (not copied without permission).
- Schema round trip `mod/Data/Maps/Brave Lil Toaster`: `ok=true`, schema
  200->185->200->185 canonical hash equal, exact original restoration true.
- `tools/Export-EvidenceBundle.py`: 426 plain evidence files (14.60 MiB),
  0 excluded extension/magic/size violations in `docs/evidence/SAIHANDOFF-XV`.

### Limits / honest gaps

- No second clean BZCC installation exists; stock isolation is by launch config
  (VRV files remain on disk in the developer install but are not mounted).
- Stock/VSR editor **save** round trips and the A–L matrix entries requiring
  VSR/other-mod saves were not automated; only mission launch (stock/VSR/VRV),
  VRV editor launch, export, conversion and schema round trips were executed.
- VSR/third-party asset copying requires explicit permission; default export
  keeps such maps `MOD DEPENDENCY REQUIRED` rather than guessing a license.
- `ivtank_vsr`-style craft mapping is explicit and explained; other VSR-only
  ODFs remain dependencies.
- Engine AI RNG is not seedable through the public API (recorded in report).

## SAIHANDOFF XVI Wave I — sustained workload fixture

- New test-only hook `VrvTestSustained` in `src/shared/VrvTestHooks.h`
  (`VRV_SCENARIO=sustained`, compiled only with `VRV_TEST_HOOKS`):
  fixed map `vrv_new_blank.bzn`, fixed player pose `(0, floor, -300)` facing
  the fixed anchor `(0,0)`, deterministic slots for `VRV_SUSTAIN_OURS` and
  `VRV_SUSTAIN_THEIRS` (1..120), test-only maintenance rebuilding dead slots at
  the same coordinates, warm-up and recorded phases, per-second log of wall
  time/turns/living craft/objects/frames/hole draw ms/holes/spawns, and
  `VRV_SIGNAL_DIR/done.txt` at `VRV_SUSTAIN_TOTAL`.
- `bzea/lab/Measure-Sustained.ps1` (new, hidden window, isolated profile,
  stops only its own PID) and `tools/Summarize-Sustained.py` (new) produce phase
  FPS/quantiles and fixture validity checks.
- Test-hooks build: `build/test/Instant.dll` SHA-256
  `d87233ff8d1464063b375dfb5a090f732c6ab80611591d78748c47094a44f873`.

Runs (40 s total, 10 s warm-up, 20 TPS, hidden window, same DLL/config/settings):
| run | setup | record FPS | warmup FPS | p99 ms | counts exact | objects start/end | holes start/end | spawns | done |
|---|---|---|---|---|---|---|---|---|---|
| 20v20 A | 20/20 | 34.4 | 101.5 | 53.7 | yes | 49/201 | 336/4208 | 82 | 40 |
| 20v20 B | 20/20 | 34.1 | 116.1 | 56.2 | yes | 41/177 | 446/3838 | 77 | 40 |
| 40v40 | 40/40 | 99.87 | 167.75 | 51.0 | yes | 106/305 | 618/6278 | 141 | 40 |
| 60v60 | 60/60 | 23.33 | 48.25 | 80.1 | yes | 156/407 | 635/6695 | 194 | 40 |
| 80v80 | 80/80 | 18.53 | 34.5 | 111.9 | yes | 195/461 | 585/7109 | 239 | 40 |
| 120v120 | 120/120 | 11.37 | 21.38 | 179.6 | yes | 272/590 | 625/8347 | 332 | 40 |

- Fixture validity: 6/6 runs maintain exact requested living counts in the
  recorded phase, same anchor `[0,0]`, same DLL/config/settings hashes; no
  crashes (exit 0).
- 20v20 A/A record FPS: 34.4 vs 34.1, **-0.872%**, same fixture/DLL; warmup
  FPS differed 101.5 vs 116.1 (~14%) on the shared machine. The four larger
  sizes were single runs; 40v40's higher FPS is an unexplained environment/
  hidden-window outlier, so no monotonic scaling or performance acceptance is
  claimed. `WORKLOAD_REPRODUCIBILITY` is structural only; AI RNG is unseeded.

## Waves II–VIII status

- **Wave II (fresh profile of 162945Z)**: NOT_RUN in this pass. Prior XV
  optimization (CombatBatch 16-byte color writer + empty-Flush overflow fix)
  and its oracle remain; no new profile/optimization claim is made here.
- **Wave III (BatchPool 64/96/128 MiB)**: offline live-pool/budget tests now
  include 96 MiB alongside 16/32/64/128; `Test-CommandMarker.ps1` PASS
  627,574 checks Debug + Release (empty overflow regression, sticky overflow,
  exact vertex parity, ownership/thread-local, realloc/copied-bytes stats).
  Live WS/private/VA measurements at 64/96/128 MiB in sustained missions were
  NOT_RUN.
- **Wave IV (endurance/lifecycles)**: 30/60-min endurance and repeated
  save/load/Satellite RTS/Fog live matrices NOT_RUN; `PresentTrace` sample cap
  and shared-machine noise remain blockers; iface.dyndata repeated-startup
  investigation NOT_RUN.
- **Wave V (gameplay parity + Fog live matrix)**: `gameplay_parity=UNVERIFIED`
  fail-closed; no genuine canonical-hash gameplay oracle receipt. Fog offline
  checks PASS: 81 fog + 26 save-tail checks; Fog live matrix NOT_RUN.
- **Wave VI (MPI/customer)**: MPI_UNVERIFIED (no second Steam account/machine);
  customer 1–2 FPS incident OPEN (no customer logs/build/hardware).
- **Wave VII (evidence export)**: FIXED — plain evidence bundle exported
  (`docs/evidence/SAIHANDOFF-XV` 426 files, 14.60 MiB; `SAIHANDOFF-XVI`
  plain files), source-pack policy excludes `.zip` and >8 MiB files, and the
  audit source pack is verified below to contain the plain campaign/hunt/
  evidence files. No campaigns were rerun.
- **Wave VIII (final candidate/review)**: native fast compile of all six DLLs
  PASS (build id `0.5.2+native.77ea725f82a7-dirty.20261217T214726Z`); full
  pre-test build and fresh packaged release candidate NOT completed in this
  pass; prior final package remains `20261217T162945Z`, not re-released.

## Independent statuses (this pass)

- `OFFLINE_VERIFIED`: PASS (12 portable + 16 summarize + 11 handoff XV + 49
  identity + 1249 MapCreator + 73 EditorSave + 17/20/12 MapCompatibility + 81/26
  Fog + 627574 x2 CommandMarker).
- `BENCHMARK_PROTOCOL_VERIFIED`: PASS (prior XV 6/6 qualified A/A and ABBA).
- `SIMULATION_TELEMETRY_VERIFIED`: PASS (prior XV fixed telemetry probe).
- `WORKLOAD_REPRODUCIBILITY_VERIFIED`: PARTIAL (fixed-state fixture valid 6/6;
  20v20 A/A -0.872% record FPS; warmup variance; AI RNG unseeded; larger sizes
  single runs).
- `PERFORMANCE_VERIFIED`: NOT_VERIFIED (ABBA XV INCONCLUSIVE; sustained single
  runs noisy; no final-candidate re-run).
- `RELIABILITY_VERIFIED`: PARTIAL (all sustained/Hunt/portable runs exit 0;
  full endurance absent).
- `MEMORY_BUDGET_VERIFIED`: PARTIAL (offline BatchPool budgets 64/96/128 PASS;
  live WS/VA budget acceptance absent).
- `FULL_HUNT_WORKLOAD_VERIFIED`: PASS (XV 5/5 300 s hunts, bounded receipts).
- `ENDURANCE_VERIFIED`: NOT_VERIFIED (30/60-min not run).
- `GAMEPLAY_PARITY`: UNVERIFIED.
- `MPI_VERIFIED`: UNVERIFIED.
- `CUSTOMER_INCIDENT_STATUS`: OPEN.
- `EVIDENCE_COMPLETE`: PASS for the bounded XV/XVI evidence bundle (plain
  files, source-pack verification receipt in
  `docs/evidence/SAIHANDOFF-XVI/source-pack-verify.txt`).
- `RELEASE_CANDIDATE_STATUS`: NOT_RELEASED.

Addendum A statuses:
- `STOCK_MAP_LOAD_VERIFIED`: PASS (vac1 package + conflict package loaded in
  stock BZCC with only addon/stock mounts; logs recorded).
- `STOCK_MAP_PLAY_VERIFIED`: PASS (bounded direct launch entered [RUN] and ran
  until Instant mission ended; not a manual long play session).
- `STOCK_ROUNDTRIP_VERIFIED`: UNVERIFIED (no stock editor save round trip).
- `VSR_COMPATIBILITY_VERIFIED`: PARTIAL (VSR mission load PASS; editor/save not
  automated).
- `OTHER_MOD_COMPATIBILITY_VERIFIED`: UNVERIFIED.
- `VRV_ASSET_PORTABILITY_VERIFIED`: PARTIAL (map-local/asset inclusion and
  conflict isolation verified and loaded stock; VRV-specific transitive assets
  unit-tested only; VSR/third-party default dependence).
- `TRANSITIVE_DEPENDENCIES_VERIFIED`: PASS (resolver unit tests + real Gram and
  saved-map reports).
- `ASSET_CONFLICT_ISOLATION_VERIFIED`: PASS (unit test + real namespaced ODF
  package loaded in stock).
- `CLEAN_MACHINE_VERIFIED`: UNVERIFIED (no second clean install; stock config
  isolation only).
- `MAP_SEMANTIC_PARITY_VERIFIED`: PARTIAL (lossless 185/200 schema round trip
  and canonical semantic fingerprint; no cross-environment editor saves).
- `PORTABLE_EXPORT_VERIFIED`: PASS (transactional export, verify self-check,
  statuses, real tests).
