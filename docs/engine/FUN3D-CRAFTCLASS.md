# fun3d/craftclass.cpp contracts: the CraftClass construction and the two cycle-frame setters

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **3 / 17,222 bytes** of
them bound to `craftclass.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| craftclass.cpp | 3 | 17,222 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x11fd27c` | 3 | `0x141e04`, `0x1422c3`, `0x142e51` |
| `0x11fd7c8` | 2 | `0x141e04`, `0x1422c3` |

## Contracts

### craftclass.cpp

#### `0x141e04` — walk_cycle_frames (1,215 bytes)

Inventory name `FUN_00f21e04`; body SHA-256 `641725782b4fa516d93cfbfbef333b62021ba9d4bee913b27995e975792f8348`;
298 decoded instructions over 1,215 bytes;
33 direct and 0 indirect call sites.

Direct callers: `0x13b80e` (inside `0x13b360`), `0x16491e` (inside `0x164180`), `0x190787` (inside `0x18fdbd`).

The walk-cycle frame setter: it pushes the `walk` literal at `0x11860b4` into `0x110dd81` at
`0x141e1e`, then takes the animation object at `[esi + 0x19c]`, offsets it by `0x284` and calls
`0xdf8ebf`.
The body sizes three frame tables through bounds-checked setters rather than direct stores:
`0x211917` (the `SetNumFrames` guard) is called three times, `0x21198f` (the
`TRANSLATION_TABLE::SetPosition` guard) seven times and `0x211a10` (its `GetPosition` twin) six
times.
The refusal path sets the four log globals at `0xb642058`, `0xb64205c`, `0xb642060`, `0xb642064`
and `0xb642069` and calls `0x110d6a8` and `0x110d53a` for
`For CraftClass [%s], Frame_Count is too high for walk cycle: %d, max = %d`.
The frame counters it touches are `0x610` and `0x918`; it also carries the table stride `0x308`.
Three call sites reach it, inside `0x13b360`, `0x164180` and `0x18fdbd`; it returns with `ret 0xc`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x141e1e` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x141e32` | `0x18ebf` | FUN_00df8ebf | [T-426-0x18ebf-FUN_00df8ebf.md](T-426-0x18ebf-FUN_00df8ebf.md) |
| `0x141e91` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x141ea3` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x141eeb` | `0x18f32` | FUN_00df8f32 | [T-292-0x18f32-FUN_00df8f32.md](T-292-0x18f32-FUN_00df8f32.md) |
| `0x141efe` | `0x2b75e0` | FUN_010975e0 | [T-608-0x2b75e0-FUN_010975e0.md](T-608-0x2b75e0-FUN_010975e0.md) |
| `0x141f22` | `0x2b7b00` | FUN_01097b00 | [T-444-0x2b7b00-FUN_01097b00.md](T-444-0x2b7b00-FUN_01097b00.md) |
| `0x141f46` | `0x2b7b00` | FUN_01097b00 | [T-444-0x2b7b00-FUN_01097b00.md](T-444-0x2b7b00-FUN_01097b00.md) |
| `0x141fc8` | `0x211917` | FUN_00ff1917 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x141fda` | `0x211917` | FUN_00ff1917 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x141fec` | `0x211917` | FUN_00ff1917 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x141ffb` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x14202b` | `0x18f32` | FUN_00df8f32 | [T-292-0x18f32-FUN_00df8f32.md](T-292-0x18f32-FUN_00df8f32.md) |
| `0x14203e` | `0x2b75e0` | FUN_010975e0 | [T-608-0x2b75e0-FUN_010975e0.md](T-608-0x2b75e0-FUN_010975e0.md) |
| `0x142065` | `0x2b7b00` | FUN_01097b00 | [T-444-0x2b7b00-FUN_01097b00.md](T-444-0x2b7b00-FUN_01097b00.md) |
| `0x14208c` | `0x2b7b00` | FUN_01097b00 | [T-444-0x2b7b00-FUN_01097b00.md](T-444-0x2b7b00-FUN_01097b00.md) |
| `0x1420fd` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x14210a` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142158` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142197` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x1421c0` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142211` | `0x211a10` | FUN_00ff1a10 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142224` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x14222e` | `0x211a10` | FUN_00ff1a10 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142244` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x14224e` | `0x211a10` | FUN_00ff1a10 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x14225e` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142268` | `0x211a10` | FUN_00ff1a10 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142275` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x14227f` | `0x211a10` | FUN_00ff1a10 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x14228c` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142296` | `0x211a10` | FUN_00ff1a10 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x1422a7` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |

Referenced strings (exact):

- `walk` at `0x11860b4`
- `Sun Apr 28 18:24:56 2019` at `0x119c9cc`
- `e:\bigboat\bz2\source\fun3d\craftclass.cpp` at `0x119d0d8`
- `For CraftClass [%s], Frame_Count is too high for walk cycle: %d, max = %d` at `0x119d1d0`

#### `0x1422c3` — run_cycle_frames (925 bytes)

Inventory name `FUN_00f222c3`; body SHA-256 `321daf58509296018c3092a2d628e11d12822923784f73f75d687625b4ca3aa8`;
233 decoded instructions over 925 bytes;
19 direct and 0 indirect call sites.

Direct callers: `0x13b81e` (inside `0x13b360`), `0x16492e` (inside `0x164180`), `0x190799` (inside `0x18fdbd`).

The run-cycle setter: the body immediately before it in the file is the walk-cycle twin, and
this one pushes `0x11860c4` at `0x1422d4` instead of that twin's literal.
Both addresses sit in one animation-name block whose entries read, in order, idle, walk,
curious, run and attack, so the pair is the walk and run cycle setters and not a second copy
of one body.
It bounds one table through `0x211917` (`0x142476`) and the translation tables through `0x21198f`
and `0x211a10`, then emits the same `For CraftClass [%s], Frame_Count is too high for walk cycle:
%d, max = %d` diagnostic through `0x110d6a8` and `0x110d53a`.
The same three call sites reach it -- inside `0x13b360`, `0x164180` and `0x18fdbd` -- and it
returns with `ret 0xc`, so the pair is called together from the class construction path.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1422d9` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1422ed` | `0x18ebf` | FUN_00df8ebf | [T-426-0x18ebf-FUN_00df8ebf.md](T-426-0x18ebf-FUN_00df8ebf.md) |
| `0x142352` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x142364` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1423a5` | `0x18f32` | FUN_00df8f32 | [T-292-0x18f32-FUN_00df8f32.md](T-292-0x18f32-FUN_00df8f32.md) |
| `0x1423b8` | `0x2b75e0` | FUN_010975e0 | [T-608-0x2b75e0-FUN_010975e0.md](T-608-0x2b75e0-FUN_010975e0.md) |
| `0x1423dc` | `0x2b7b00` | FUN_01097b00 | [T-444-0x2b7b00-FUN_01097b00.md](T-444-0x2b7b00-FUN_01097b00.md) |
| `0x142400` | `0x2b7b00` | FUN_01097b00 | [T-444-0x2b7b00-FUN_01097b00.md](T-444-0x2b7b00-FUN_01097b00.md) |
| `0x142476` | `0x211917` | FUN_00ff1917 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142482` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x1424ab` | `0x18f32` | FUN_00df8f32 | [T-292-0x18f32-FUN_00df8f32.md](T-292-0x18f32-FUN_00df8f32.md) |
| `0x1424be` | `0x2b75e0` | FUN_010975e0 | [T-608-0x2b75e0-FUN_010975e0.md](T-608-0x2b75e0-FUN_010975e0.md) |
| `0x1424e5` | `0x2b7b00` | FUN_01097b00 | [T-444-0x2b7b00-FUN_01097b00.md](T-444-0x2b7b00-FUN_01097b00.md) |
| `0x14250c` | `0x2b7b00` | FUN_01097b00 | [T-444-0x2b7b00-FUN_01097b00.md](T-444-0x2b7b00-FUN_01097b00.md) |
| `0x1425d3` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x14261d` | `0x211a10` | FUN_00ff1a10 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142631` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x142639` | `0x211a10` | FUN_00ff1a10 | [CORE-UTILITY.md](CORE-UTILITY.md) |
| `0x14264d` | `0x21198f` | FUN_00ff198f | [CORE-UTILITY.md](CORE-UTILITY.md) |

Referenced strings (exact):

- `Sun Apr 28 18:24:56 2019` at `0x119c9cc`
- `e:\bigboat\bz2\source\fun3d\craftclass.cpp` at `0x119d0d8`
- `For CraftClass [%s], Frame_Count is too high for walk cycle: %d, max = %d` at `0x119d1d0`

#### `0x142e51` — craft_class_construct (15,082 bytes)

Inventory name `FUN_00f22e51`; body SHA-256 `91f794b3582810d6d45f2cfc4a883eb6e4ce528d6bbc7b1af8dbac1b220e9a19`;
3894 decoded instructions over 15,082 bytes;
272 direct and 113 indirect call sites.

Direct callers: `0x12792d` (inside `0x127915`), `0x12f097` (inside `0x12f085`), `0x141db0`, `0x1613bb` (inside `0x1613a3`), `0x16419f` (inside `0x164180`), `0x16dd46` (inside `0x16dd27`), `0x1879ee` (inside `0x1879d7`), `0x18b08b` (inside `0x18b06c`), `0x18fdd5` (inside `0x18fdbd`).

The `CraftClass` construction path: an SEH frame of `0x2cc` bytes (`push 0x2cc`, scope table
`0x112124b`) wraps a base-class construction at `0x157a45` -- the documented `GameObjectClass`
construction -- a `memset` at `0x142edc` and a vector constructor, then all of the ODF field work.
Two getters carry that work: `0x16979a` is called 108 times and `0x16b037` 53 times, each after a
format literal is turned into a numbered key. The first families are `modeText%d` at `0x14376d`,
`damageEffect%d` at `0x143fac`, `dmgvhcl%d` at `0x14403b`, `chunkEffect%d` at `0x144183`,
`chunkScale%d` at `0x1441cb`, `SeparateChunkEffect%d` at `0x14430c` and
`SeparateChunkScale%d` at `0x144354`, with the sentinel `null` read at `0x14401c`.
The aim and attack timings follow the same pattern between `0x1455c1` and `0x145889`:
`StrafeTimeBase%d`, `StrafeTimeRandom%d`, `Aim12Delay%d`, `HoverAim12Delay%d`,
`AssaultAim12Delay%d`, `Aim12CannonError%d`, `AttackTaskAttackTimeout%d`,
`AttackTaskFleeTimeout%d`, `AttackTaskStrafeAfterFlee%d` and `AttackTaskStrafeToFleeTimeout%d`.
The chunk count and the conditional-ammo family close the field work: `NumChunks%d` at
`0x1461fe`, then `CondAddAmmoMinRatio%d`, `CondAddAmmoMaxRatio%d`, `CondAddAmmoValue%d` and
`CondAddAmmoFlags%d` at `0x1464f1`, `0x14652f`, `0x146579` and `0x1465b9`.
`NavConfig` is validated against `ibnav.odf` and `ibnav` (`0x146084`, `0x146097`); an item that
does not resolve is reported through the source globals at `0x14601c` and `0x146031` with
`%s::[CraftClass]::NavConfig points to an invalid item, '%s'. Pretending it's blank for safety`,
so a bad reference degrades to blank instead of failing the class.
`ExplosionClass` is looked up three times (`0x144583`, `0x1445e3`, `0x144643`) and `xsnipe`
once (`0x1444fd`). The body also calls the mesh-open path `0x2eaca0` three times and the
object-state helper `0x15cc6c` twice.
It finishes by scaling `[esi + 0x2d8]` by `xmm1`, adding `[esi + 0x2f8]` and calling `0xdfa550`
before `call 0xe539d3` and `ret 8`. Nine call sites reach it, including `0x141db0` and `0x164180`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x142e5b` | `0x73a29` | __EH_prolog3_GS | — |
| `0x142e88` | `0x157a45` | FUN_00f37a45 | [OBJECT-CLASS-LOAD.md](OBJECT-CLASS-LOAD.md) |
| `0x142ec5` | `0x735f8` | `eh_vector_constructor_iterator' | [T-375-0x735f8-_eh_vector_constructor_iterator_.md](T-375-0x735f8-_eh_vector_constructor_iterator_.md) |
| `0x142edc` | `0x7458d` | memset | — |
| `0x142f04` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x142f54` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x142fa4` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x142ff0` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143040` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143090` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1430e0` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143130` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143180` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1431d0` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143220` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143270` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1432c0` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143310` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143360` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1433b0` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143400` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143450` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1434a0` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1434f0` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143540` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143590` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1435e0` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143630` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143680` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1436e9` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x143773` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x143795` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1437a4` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1437c3` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x143803` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143853` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1438a3` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1438f3` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143943` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143993` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1439e3` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143a33` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143a83` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143ad3` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143b23` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143b73` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143bc3` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143c13` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143c63` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143cb3` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143cff` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x143d21` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x143d43` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x143d65` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x143d8a` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x143dac` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x143dcd` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143df1` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143e15` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143e39` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143e5d` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143e81` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143ea5` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143ec9` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143eed` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143f11` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143f65` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143fb2` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x143fc9` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x143fd8` | `0x16af4f` | FUN_00f4af4f | [ODF-EFFECTCLASS-0x16af4f.md](ODF-EFFECTCLASS-0x16af4f.md) |
| `0x144002` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144011` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x144041` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x14404f` | `0x22f3a2` | FUN_0100f3a2 | [T-335-0x22f3a2-FUN_0100f3a2.md](T-335-0x22f3a2-FUN_0100f3a2.md) |
| `0x144090` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1440b2` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1440e6` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x144109` | `0x3339d5` | FUN_011139d5 | [VARITEM-FLOAT-SET-TAIL-0x3339d5.md](VARITEM-FLOAT-SET-TAIL-0x3339d5.md) |
| `0x14412e` | `0x2eaca0` | FUN_010caca0 | [CORE-MESH-OPEN.md](CORE-MESH-OPEN.md) |
| `0x144143` | `0x3339d5` | FUN_011139d5 | [VARITEM-FLOAT-SET-TAIL-0x3339d5.md](VARITEM-FLOAT-SET-TAIL-0x3339d5.md) |
| `0x144189` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1441a8` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1441b7` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1441d1` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1441f5` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x144214` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x144237` | `0x3339d5` | FUN_011139d5 | [VARITEM-FLOAT-SET-TAIL-0x3339d5.md](VARITEM-FLOAT-SET-TAIL-0x3339d5.md) |
| `0x14425c` | `0x2eaca0` | FUN_010caca0 | [CORE-MESH-OPEN.md](CORE-MESH-OPEN.md) |
| `0x144271` | `0x3339d5` | FUN_011139d5 | [VARITEM-FLOAT-SET-TAIL-0x3339d5.md](VARITEM-FLOAT-SET-TAIL-0x3339d5.md) |
| `0x1442d0` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144312` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x144331` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144340` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x14435a` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x14437e` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x14439d` | `0x333945` | FUN_01113945 | [VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md](VARITEM-FLOAT-VALUE-GET-TWIN-0x333945.md) |
| `0x1443c0` | `0x3339d5` | FUN_011139d5 | [VARITEM-FLOAT-SET-TAIL-0x3339d5.md](VARITEM-FLOAT-SET-TAIL-0x3339d5.md) |
| `0x1443e5` | `0x2eaca0` | FUN_010caca0 | [CORE-MESH-OPEN.md](CORE-MESH-OPEN.md) |
| `0x1443fa` | `0x3339d5` | FUN_011139d5 | [VARITEM-FLOAT-SET-TAIL-0x3339d5.md](VARITEM-FLOAT-SET-TAIL-0x3339d5.md) |
| `0x144483` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1444d3` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144502` | `0x238a36` | FUN_01018a36 | [T-325-0x238a36-FUN_01018a36.md](T-325-0x238a36-FUN_01018a36.md) |
| `0x14451f` | `0x238ab1` | FUN_01018ab1 | [T-297-0x238ab1-FUN_01018ab1.md](T-297-0x238ab1-FUN_01018ab1.md) |
| `0x144532` | `0x238ab1` | FUN_01018ab1 | [T-297-0x238ab1-FUN_01018ab1.md](T-297-0x238ab1-FUN_01018ab1.md) |
| `0x144561` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x14458d` | `0x1e4dd` | FUN_00dfe4dd | [T-304-0x1e4dd-FUN_00dfe4dd.md](T-304-0x1e4dd-FUN_00dfe4dd.md) |
| `0x1445c9` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1445ed` | `0x1e4dd` | FUN_00dfe4dd | [T-304-0x1e4dd-FUN_00dfe4dd.md](T-304-0x1e4dd-FUN_00dfe4dd.md) |
| `0x144629` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x14464d` | `0x1e4dd` | FUN_00dfe4dd | [T-304-0x1e4dd-FUN_00dfe4dd.md](T-304-0x1e4dd-FUN_00dfe4dd.md) |
| `0x144685` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1446a7` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1446c9` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1446ee` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x14471c` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x14474c` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x14475f` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144779` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144793` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1447a7` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1447be` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1447cc` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1447ff` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144844` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144872` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1448c2` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144912` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144962` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1449b2` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144a02` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144a52` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144aa2` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144af2` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144b3e` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144b8e` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144be2` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144c32` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144c82` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144cd2` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144d22` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144d72` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144dc2` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144e12` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144e62` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144eb2` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144f02` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144f52` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144fa2` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x144feb` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145019` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145069` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1450b9` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145109` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145159` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1451a9` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1451f9` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145249` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145299` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1452e9` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145339` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145389` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1453d2` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145400` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145450` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1454a0` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1454eb` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x14550f` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145533` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145561` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1455c7` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1455f2` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x145609` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x145634` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x14564c` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x145673` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x14569d` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1456c8` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x1456f7` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x145721` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x145751` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x14577b` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x14578d` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1457b7` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x1457c9` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1457ec` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1457f9` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145837` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x145869` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145878` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x14588f` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1458b2` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1458bf` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145934` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145958` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x14598a` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1459d5` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1459f9` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145a1d` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145a47` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145a9a` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145acb` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145b15` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145b39` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145b67` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145bb0` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145bda` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145c28` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145c72` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145cbc` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145d06` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145d50` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145d9a` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145dee` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145e37` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145e65` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145ec0` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145ee4` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145f08` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145f2c` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145f50` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145f74` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145f98` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145fc0` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x145fc8` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x145fde` | `0x7458d` | memset | — |
| `0x146000` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x14600f` | `0x15cc6c` | FUN_00f3cc6c | [OBJECT-STATE.md](OBJECT-STATE.md) |
| `0x146056` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1460b4` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x1460d5` | `0x15cc6c` | FUN_00f3cc6c | [OBJECT-STATE.md](OBJECT-STATE.md) |
| `0x1460e9` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x146115` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x146139` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x146167` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1461b3` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x146204` | `0x15f25` | FUN_00df5f25 | [T-335-0x15f25-FUN_00df5f25.md](T-335-0x15f25-FUN_00df5f25.md) |
| `0x146227` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x146234` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1462a7` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1462cb` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1462ef` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x146313` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x146337` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x14635b` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x14637f` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1463a3` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1463c7` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1463eb` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x14640f` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x146433` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x146457` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x14647b` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x14649f` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1464c3` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1464f7` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x146523` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x146535` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x14655c` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x146583` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1465ad` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x1465bf` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1465e1` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1465ee` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x146678` | `0x1f3204` | FUN_00fd3204 | [T-211-0x1f3204-FUN_00fd3204.md](T-211-0x1f3204-FUN_00fd3204.md) |
| `0x146696` | `0x1a54a` | FUN_00dfa54a | [T-639-0x1a54a-FUN_00dfa54a.md](T-639-0x1a54a-FUN_00dfa54a.md) |
| `0x14670c` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x146776` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x1467e7` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x14684c` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x1468c2` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x14692c` | `0x1a550` | FUN_00dfa550 | [T-336-0x1a550-FUN_00dfa550.md](T-336-0x1a550-FUN_00dfa550.md) |
| `0x146933` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `ibnav.odf` at `0x118f804`
- `ibnav` at `0x118f810`
- `Sun Apr 28 18:24:56 2019` at `0x119c9cc`
- `modeText%d` at `0x119cf6c`
- `damageEffect%d` at `0x119cf78`
- `null` at `0x119cf88`
- `dmgvhcl%d` at `0x119cf90`
- `chunkEffect%d` at `0x119cf9c`
- `chunkScale%d` at `0x119cfac`
- `SeparateChunkEffect%d` at `0x119cfbc`
- `SeparateChunkScale%d` at `0x119cfd4`
- `xsnipe` at `0x119cfec`
- `StrafeTimeBase%d` at `0x119cff4`
- `StrafeTimeRandom%d` at `0x119d008`
- `Aim12Delay%d` at `0x119d01c`
- `HoverAim12Delay%d` at `0x119d02c`
- `AssaultAim12Delay%d` at `0x119d040`
- `Aim12CannonError%d` at `0x119d054`
- `AttackTaskAttackTimeout%d` at `0x119d068`
- `AttackTaskFleeTimeout%d` at `0x119d084`
- `AttackTaskStrafeAfterFlee%d` at `0x119d09c`
- `AttackTaskStrafeToFleeTimeout%d` at `0x119d0b8`
- `e:\bigboat\bz2\source\fun3d\craftclass.cpp` at `0x119d0d8`
- `%s::[CraftClass]::NavConfig points to an invalid item, '%s'. Pretending it's blank for safety` at `0x119d108`
- `NumChunks%d` at `0x119d168`
- `CondAddAmmoMinRatio%d` at `0x119d174`
- `CondAddAmmoMaxRatio%d` at `0x119d18c`
- `CondAddAmmoValue%d` at `0x119d1a4`
- `CondAddAmmoFlags%d` at `0x119d1b8`
- `ExplosionClass` at `0x11a21a4`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the other 241 procedures bound to its remaining files.
- The three bodies are the ones whose measured module binding is craftclass.cpp; a craft body with no craftclass.cpp reference is outside this scope.
- Key names are quoted exactly as the format literals; what each key means to gameplay is not established by the constructor alone.
- No body was executed; the frame-table sizes, the declaration order and the NavConfig fallback are static readings.

<!-- procedure-contracts:0x141e04 0x1422c3 0x142e51 -->
