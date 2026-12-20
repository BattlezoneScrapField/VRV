# fun3d/gameobject.cpp contracts: construction, initialisation, save fields and the join ownership paths

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **9 / 9,109 bytes** of
them bound to `gameobject.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| gameobject.cpp | 9 | 9,109 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123d730` | 4 | `0x151e54`, `0x15270f`, `0x154cfa`, `0x1560ee` |
| `0x123d9f4` | 4 | `0x14fbd9`, `0x150a23`, `0x15270f`, `0x154cfa` |
| `0x126d8c8` | 4 | `0x14fbd9`, `0x150a23`, `0x15270f`, `0x154cfa` |
| `0x123d72c` | 3 | `0x14fbd9`, `0x150a23`, `0x154cfa` |
| `0x123d734` | 3 | `0x14fbd9`, `0x15270f`, `0x154cfa` |
| `0x126d8cc` | 3 | `0x14fbd9`, `0x150a23`, `0x154cfa` |
| `0x11fd0a0` | 2 | `0x150a23`, `0x151e54` |
| `0x123c034` | 2 | `0x150a23`, `0x1532cd` |
| `0x123d740` | 2 | `0x15270f`, `0x154cfa` |
| `0x126d8c4` | 2 | `0x14fbd9`, `0x151e54` |
| `0x129aa0e` | 2 | `0x14fbd9`, `0x150a23` |
| `0x12a23b0` | 2 | `0x151e54`, `0x1547f9` |

## Contracts

### gameobject.cpp

#### `0x14fbd9` — join_state_refresh (471 bytes)

Inventory name `FUN_00f2fbd9`; body SHA-256 `156e7ec997386a2b24630bfcf4703970c68134b55661373b4e9b26c23c773de6`;
119 decoded instructions over 471 bytes;
6 direct and 0 indirect call sites.

Direct callers: `0x14fdca` (inside `0x14fdb0`), `0x14fe47` (inside `0x14fdb0`).

A 471-byte join-state helper: it reads the global at `0x123d734` on entry (`mov eax, dword ptr
[0x123d734]`) and works on the fields at `0x4b0` and `0x4dc` of the object it is given.
It touches the DPID tables at `0x123d72c`, `0x126d8c4`, `0x126d8c8`, `0x126d8cc` and
`0x123d9f4`, the flag word at `0xb65bd60` and the record at `0x129aa0e`, and calls `0xfb36d7` once,
so the measured effect is join and DPID bookkeeping, not object behaviour.
The only other work is a two-line diagnostic through `0x110d6a8` and `0x110d53a`, prepared with the
source globals at `0xb642058`, `0xb64205c`, `0xb642060`, `0xb642064` and `0xb642069`.
Two call sites reach it, both inside `0x14fdb0`; it returns with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x14fc30` | `0x22f302` | FUN_0100f302 | [T-335-0x22f302-FUN_0100f302.md](T-335-0x22f302-FUN_0100f302.md) |
| `0x14fcc8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x14fcd7` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x14fd0a` | `0x1d36d7` | FUN_00fb36d7 | [T-496-0x1d36d7-FUN_00fb36d7.md](T-496-0x1d36d7-FUN_00fb36d7.md) |
| `0x14fd90` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x14fd9f` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\gameobject.cpp` at `0x119ef68`
- `Sun May  5 20:42:10 2019` at `0x119ef94`

#### `0x150a23` — load_objects (2,864 bytes)

Inventory name `FUN_00f30a23`; body SHA-256 `ade9534275891faaba761bfcb81d2e3f9b2bb25545b494f318ac02e6ddfa0b80`;
700 decoded instructions over 2,864 bytes;
37 direct and 31 indirect call sites.

Direct callers: `0x21c273` (inside `0x21b9ad`).

The `LoadObjects` side of the save and join path: its first literal is `LoadObjects`, and the
record name it logs under is `[GameObject]` (`0x119f0f4`).
It validates what it reads. A bad matrix is reported with the two warnings at `0x119f138` and
`0x119f180` (invalid matrix for obj seqNo), and a failed or truncated read with the serializing
refusal at `0x119f2c8`.
Two class-identity guards are measured here: the duplicate `classLabel` error at `0x119f1c8` and
its consequence at `0x119f1fc` (savegame load and MP joins will crash, must rename), so a name
collision is refused rather than bound to the wrong class.
The JOIN path recomputes ownership: `JOIN, recompute isUser=%d from id 0x%08X local`
(`0x119f104`) and the team/ID line at `0x119f238`, with `NULL` (`0x119f2c0`) as the empty-name
sentinel and `[ScrapObject]` (`0x119f304`) a class tag it recognises.
It reads the byte fields at `0x56`, `0x6b`, `0x6e`, `0x6f`, `0x73`, `0x79`, `0x7a` and `0x7b`
and the dword fields at `0x7c`, `0x94`, `0x9c`, `0xa0`, `0xa4`, `0xa8`, `0xac`, `0xbc`, `0xd0`,
`0xd4`, `0xd8` and `0xdc`; one caller is recorded, inside `0x21b9ad`, and it ends with `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x150a41` | `0x156fa3` | FUN_00f36fa3 | [T-252-0x156fa3-FUN_00f36fa3.md](T-252-0x156fa3-FUN_00f36fa3.md) |
| `0x150a6a` | `0x1a633c` | FUN_00f8633c | [T-321-0x1a633c-FUN_00f8633c.md](T-321-0x1a633c-FUN_00f8633c.md) |
| `0x150a75` | `0x1a63c7` | FUN_00f863c7 | [T-511-0x1a63c7-FUN_00f863c7.md](T-511-0x1a63c7-FUN_00f863c7.md) |
| `0x150aa3` | `0x7458d` | memset | — |
| `0x150af4` | `0x21ae44` | FUN_00ffae44 | [T-205-0x21ae44-FUN_00ffae44.md](T-205-0x21ae44-FUN_00ffae44.md) |
| `0x150b45` | `0x151b3c` | FUN_00f31b3c | [T-256-0x151b3c-FUN_00f31b3c.md](T-256-0x151b3c-FUN_00f31b3c.md) |
| `0x150b56` | `0x151774` | FUN_00f31774 | [T-256-0x151774-FUN_00f31774.md](T-256-0x151774-FUN_00f31774.md) |
| `0x150b67` | `0x1519cb` | FUN_00f319cb | [T-256-0x1519cb-FUN_00f319cb.md](T-256-0x1519cb-FUN_00f319cb.md) |
| `0x150dae` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x150df3` | `0x3365b0` | FUN_011165b0 | [T-335-0x3365b0-FUN_011165b0.md](T-335-0x3365b0-FUN_011165b0.md) |
| `0x150e13` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x150e28` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x150f58` | `0x21e35d` | FUN_00ffe35d | [T-479-0x21e35d-FUN_00ffe35d.md](T-479-0x21e35d-FUN_00ffe35d.md) |
| `0x15103e` | `0xcc6b` | FUN_00decc6b | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x151079` | `0x15cce7` | FUN_00f3cce7 | [T-465-0x15cce7-FUN_00f3cce7.md](T-465-0x15cce7-FUN_00f3cce7.md) |
| `0x1510b7` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x1510c6` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x151127` | `0xcc6b` | FUN_00decc6b | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x15114c` | `0x2b75e0` | FUN_010975e0 | [T-608-0x2b75e0-FUN_010975e0.md](T-608-0x2b75e0-FUN_010975e0.md) |
| `0x1511a5` | `0x1d36d7` | FUN_00fb36d7 | [T-496-0x1d36d7-FUN_00fb36d7.md](T-496-0x1d36d7-FUN_00fb36d7.md) |
| `0x1511c6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1511e4` | `0x1ef645` | FUN_00fcf645 | [T-535-0x1ef645-FUN_00fcf645.md](T-535-0x1ef645-FUN_00fcf645.md) |
| `0x1511f3` | `0x1551ab` | FUN_00f351ab | [T-252-0x1551ab-FUN_00f351ab.md](T-252-0x1551ab-FUN_00f351ab.md) |
| `0x151225` | `0x1ef674` | FUN_00fcf674 | [T-641-0x1ef674-FUN_00fcf674.md](T-641-0x1ef674-FUN_00fcf674.md) |
| `0x151250` | `0x15cd81` | FUN_00f3cd81 | [T-476-0x15cd81-FUN_00f3cd81.md](T-476-0x15cd81-FUN_00f3cd81.md) |
| `0x1512b3` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1512cd` | `0x1ef645` | FUN_00fcf645 | [T-535-0x1ef645-FUN_00fcf645.md](T-535-0x1ef645-FUN_00fcf645.md) |
| `0x1512f8` | `0x1a63c7` | FUN_00f863c7 | [T-511-0x1a63c7-FUN_00f863c7.md](T-511-0x1a63c7-FUN_00f863c7.md) |
| `0x15135e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1513aa` | `0x1df39d` | FUN_00fbf39d | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x1513b3` | `0x1cfb15` | FUN_00fafb15 | [NETWORK-PACKETS.md](NETWORK-PACKETS.md) |
| `0x151433` | `0x7458d` | memset | — |
| `0x151455` | `0x21ae44` | FUN_00ffae44 | [T-205-0x21ae44-FUN_00ffae44.md](T-205-0x21ae44-FUN_00ffae44.md) |
| `0x1514a8` | `0xcc6b` | FUN_00decc6b | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x1514d3` | `0x15cce7` | FUN_00f3cce7 | [T-465-0x15cce7-FUN_00f3cce7.md](T-465-0x15cce7-FUN_00f3cce7.md) |
| `0x151533` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x15154a` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\gameobject.cpp` at `0x119ef68`
- `Sun May  5 20:42:10 2019` at `0x119ef94`
- `LoadObjects` at `0x119f0e8`
- `[GameObject]` at `0x119f0f4`
- `JOIN, recompute isUser=%d from id 0x%08X local %08X` at `0x119f104`
- `WARN: read invalid matrix for obj seqNo %d, class '%s'. Resetting.` at `0x119f138`
- `WARN: read invalid matrix for obj seqNo %d, classInfo NULL. Resetting.` at `0x119f180`
- `ERROR: "%s.odf" has same name as classLabel line.` at `0x119f1c8`
- `Savegame load/MP Joins will crash, must rename this file` at `0x119f1fc`
- `JOIN, obj has id 0x%08X team %d, and local id 0x%08X team %d` at `0x119f238`
- `JOIN, object team %d cfg %s has ID 0x%08X, but player flags incorrect!` at `0x119f278`
- `NULL` at `0x119f2c0`
- `There was an issue serializing in '%s', SeqNo %lX (%s.odf)` at `0x119f2c8`
- `[ScrapObject]` at `0x119f304`

#### `0x151e54` — game_object_construct (1,865 bytes)

Inventory name `FUN_00f31e54`; body SHA-256 `7df281264c36718ff3f281bca890b78a270983dc379236a1f9311d7ebec051f3`;
454 decoded instructions over 1,865 bytes;
23 direct and 1 indirect call sites.

Direct callers: `0x1314a5` (inside `0x13148f`), `0x13d970` (inside `0x13d950`), `0x14a47b` (inside `0x14a466`), `0x156f02`, `0x1688d8` (inside `0x1688c4`), `0x174673` (inside `0x17465e`), `0x17c178` (inside `0x17c15d`), `0x2498e4` (inside `0x2498cf`).

The `GameObject` constructor: an SEH frame with scope table `0x112193f` (`push 0x18`, `mov eax,
0x112193f`, `call 0xe53a29`), the base construction through `0x1f0dc4`, the obj76 helper
`0x1f10e7` and a vector constructor.
It enforces a buffer bound and names it: `ERROR: entity '%s' larger than buffer: %d > %d`
(`0x11879b4`).
A turret reference is validated with the warning at `0x119efb0`, so an invalid `turretObj`
degrades instead of crashing.
The fields it initialises are the slots at `0x198` through `0x1b4`, the second group at `0x288`
through `0x2a0`, the range `0x43c` through `0x478`, and `0x4dc` and `0x57c`; three calls to
`0x1f17da` and two to `0xded32a` carry most of the setup.
Eight call sites reach it, including `0x13148f`, `0x1688c4` and `0x2498cf`; it returns with
`ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x151e5b` | `0x73a29` | __EH_prolog3_GS | — |
| `0x151e77` | `0x1f10e7` | FUN_00fd10e7 | [CORE-OBJ76.md](CORE-OBJ76.md) |
| `0x151ed2` | `0x735f8` | `eh_vector_constructor_iterator' | [T-375-0x735f8-_eh_vector_constructor_iterator_.md](T-375-0x735f8-_eh_vector_constructor_iterator_.md) |
| `0x151f41` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x151f53` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x151fd2` | `0x1ef5f2` | FUN_00fcf5f2 | [T-336-0x1ef5f2-FUN_00fcf5f2.md](T-336-0x1ef5f2-FUN_00fcf5f2.md) |
| `0x152089` | `0x1f17da` | FUN_00fd17da | [T-502-0x1f17da-FUN_00fd17da.md](T-502-0x1f17da-FUN_00fd17da.md) |
| `0x1520a5` | `0x1f17da` | FUN_00fd17da | [T-502-0x1f17da-FUN_00fd17da.md](T-502-0x1f17da-FUN_00fd17da.md) |
| `0x1520d7` | `0x1f17da` | FUN_00fd17da | [T-502-0x1f17da-FUN_00fd17da.md](T-502-0x1f17da-FUN_00fd17da.md) |
| `0x152146` | `0x1f0dc4` | FUN_00fd0dc4 | [T-336-0x1f0dc4-FUN_00fd0dc4.md](T-336-0x1f0dc4-FUN_00fd0dc4.md) |
| `0x1521c5` | `0x10a9e` | FUN_00df0a9e | [T-335-0x10a9e-FUN_00df0a9e.md](T-335-0x10a9e-FUN_00df0a9e.md) |
| `0x1521cc` | `0x14fb45` | FUN_00f2fb45 | [T-622-0x14fb45-FUN_00f2fb45.md](T-622-0x14fb45-FUN_00f2fb45.md) |
| `0x152200` | `0x14fa86` | FUN_00f2fa86 | [T-332-0x14fa86-FUN_00f2fa86.md](T-332-0x14fa86-FUN_00f2fa86.md) |
| `0x15226d` | `0x32f663` | FUN_0110f663 | [T-337-0x32f663-FUN_0110f663.md](T-337-0x32f663-FUN_0110f663.md) |
| `0x15229c` | `0xd32a` | FUN_00ded32a | [T-495-0xd32a-FUN_00ded32a.md](T-495-0xd32a-FUN_00ded32a.md) |
| `0x1522ea` | `0x15cc05` | FUN_00f3cc05 | [T-335-0x15cc05-FUN_00f3cc05.md](T-335-0x15cc05-FUN_00f3cc05.md) |
| `0x15230e` | `0xd32a` | FUN_00ded32a | [T-495-0xd32a-FUN_00ded32a.md](T-495-0xd32a-FUN_00ded32a.md) |
| `0x152351` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x152387` | `0x1f3255` | FUN_00fd3255 | [T-494-0x1f3255-FUN_00fd3255.md](T-494-0x1f3255-FUN_00fd3255.md) |
| `0x1523b6` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x15257e` | `0xe39f` | FUN_00dee39f | [T-597-0xe39f-FUN_00dee39f.md](T-597-0xe39f-FUN_00dee39f.md) |
| `0x15258e` | `0xf8a5d` | FUN_00ed8a5d | [T-558-0xf8a5d-FUN_00ed8a5d.md](T-558-0xf8a5d-FUN_00ed8a5d.md) |
| `0x152595` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `ERROR: entity '%s' larger than buffer: %d > %d` at `0x11879b4`
- `e:\bigboat\bz2\source\fun3d\gameobject.cpp` at `0x119ef68`
- `Sun May  5 20:42:10 2019` at `0x119ef94`
- `WARNING: GameObject "%s" has invalid turretObj referenced by turretName%d` at `0x119efb0`

#### `0x15270f` — game_object_init (1,336 bytes)

Inventory name `FUN_00f3270f`; body SHA-256 `d19431c164844a1b98e119ceee5531f266eb9918fe7d0fe55bff16782b729b65`;
360 decoded instructions over 1,336 bytes;
40 direct and 3 indirect call sites.

Direct callers: `0x13177b` (inside `0x1315c1`), `0x13e167` (inside `0x13e154`), `0x14a2b5` (inside `0x14a2a9`), `0x1687fe` (inside `0x1687f7`), `0x17475f` (inside `0x174754`), `0x2498b6` (inside `0x2498b3`).

`GameObject::Init`, named by its own literals: `JOIN, GO::Init change ID 0x%08X to local DPID`
(`0x119effc`) and `JOIN, GO::Init not user change ID 0x%08X to UN` (`0x119f034`).
It resolves the hit-point record `hp_com` (`0x11883c4`) and copies the per-class damage fields
at `0x1424` and `0x14a4` before instance state is written.
The per-object tables it re-points are `0x11fd04c` and `0x11fd218`; instance fields at `0x27c`,
`0x24c`, `0x258`, `0x2e8`, `0x420`, `0x46c`, `0x49c`, `0x4b8`, `0x51c`, `0x528`, `0x66c`,
`0x7e0`, `0x7f4`, `0x934` and `0xa74` are set through `0x1f3255` (five calls) and
`0x21af2d` (three calls).
Six call sites reach it, including `0x1315c1`, `0x13e154` and `0x2498b3`; it ends with `leave`
and `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x15271b` | `0x219645` | FUN_00ff9645 | [T-335-0x219645-FUN_00ff9645.md](T-335-0x219645-FUN_00ff9645.md) |
| `0x152736` | `0x2b9c50` | FUN_01099c50 | [T-335-0x2b9c50-FUN_01099c50.md](T-335-0x2b9c50-FUN_01099c50.md) |
| `0x15277a` | `0x1ef645` | FUN_00fcf645 | [T-535-0x1ef645-FUN_00fcf645.md](T-535-0x1ef645-FUN_00fcf645.md) |
| `0x152785` | `0x21af2d` | FUN_00ffaf2d | [T-427-0x21af2d-FUN_00ffaf2d.md](T-427-0x21af2d-FUN_00ffaf2d.md) |
| `0x1527df` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1527e9` | `0x21af2d` | FUN_00ffaf2d | [T-427-0x21af2d-FUN_00ffaf2d.md](T-427-0x21af2d-FUN_00ffaf2d.md) |
| `0x15283b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x152849` | `0x151e3c` | FUN_00f31e3c | [T-512-0x151e3c-FUN_00f31e3c.md](T-512-0x151e3c-FUN_00f31e3c.md) |
| `0x152898` | `0x1822cc` | FUN_00f622cc | [T-337-0x1822cc-FUN_00f622cc.md](T-337-0x1822cc-FUN_00f622cc.md) |
| `0x1528df` | `0x15cbd9` | FUN_00f3cbd9 | [T-336-0x15cbd9-FUN_00f3cbd9.md](T-336-0x15cbd9-FUN_00f3cbd9.md) |
| `0x15291d` | `0x156f4e` | FUN_00f36f4e | [T-426-0x156f4e-FUN_00f36f4e.md](T-426-0x156f4e-FUN_00f36f4e.md) |
| `0x15295b` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x15296f` | `0x7458d` | memset | — |
| `0x15297b` | `0x1343b6` | FUN_00f143b6 | [T-302-0x1343b6-FUN_00f143b6.md](T-302-0x1343b6-FUN_00f143b6.md) |
| `0x152991` | `0x1f3255` | FUN_00fd3255 | [T-494-0x1f3255-FUN_00fd3255.md](T-494-0x1f3255-FUN_00fd3255.md) |
| `0x1529a1` | `0x133dd1` | FUN_00f13dd1 | [T-639-0x133dd1-FUN_00f13dd1.md](T-639-0x133dd1-FUN_00f13dd1.md) |
| `0x1529b2` | `0x1f3255` | FUN_00fd3255 | [T-494-0x1f3255-FUN_00fd3255.md](T-494-0x1f3255-FUN_00fd3255.md) |
| `0x1529d3` | `0x1f3255` | FUN_00fd3255 | [T-494-0x1f3255-FUN_00fd3255.md](T-494-0x1f3255-FUN_00fd3255.md) |
| `0x1529e5` | `0x133d27` | FUN_00f13d27 | [T-328-0x133d27-FUN_00f13d27.md](T-328-0x133d27-FUN_00f13d27.md) |
| `0x152a0d` | `0x1f3255` | FUN_00fd3255 | [T-494-0x1f3255-FUN_00fd3255.md](T-494-0x1f3255-FUN_00fd3255.md) |
| `0x152a1f` | `0x133c9c` | FUN_00f13c9c | [T-323-0x133c9c-FUN_00f13c9c.md](T-323-0x133c9c-FUN_00f13c9c.md) |
| `0x152a36` | `0x21af2d` | FUN_00ffaf2d | [T-427-0x21af2d-FUN_00ffaf2d.md](T-427-0x21af2d-FUN_00ffaf2d.md) |
| `0x152a66` | `0x20537f` | FUN_00fe537f | [T-226-0x20537f-FUN_00fe537f.md](T-226-0x20537f-FUN_00fe537f.md) |
| `0x152a78` | `0x133beb` | FUN_00f13beb | [T-335-0x133beb-FUN_00f13beb.md](T-335-0x133beb-FUN_00f13beb.md) |
| `0x152ad1` | `0x13385a` | FUN_00f1385a | [T-302-0x13385a-FUN_00f1385a.md](T-302-0x13385a-FUN_00f1385a.md) |
| `0x152ade` | `0x133b67` | FUN_00f13b67 | [T-335-0x133b67-FUN_00f13b67.md](T-335-0x133b67-FUN_00f13b67.md) |
| `0x152aeb` | `0x133a6b` | FUN_00f13a6b | [T-328-0x133a6b-FUN_00f13a6b.md](T-328-0x133a6b-FUN_00f13a6b.md) |
| `0x152af2` | `0x1516b6` | FUN_00f316b6 | [T-336-0x1516b6-FUN_00f316b6.md](T-336-0x1516b6-FUN_00f316b6.md) |
| `0x152afb` | `0x156b4d` | FUN_00f36b4d | [T-252-0x156b4d-FUN_00f36b4d.md](T-252-0x156b4d-FUN_00f36b4d.md) |
| `0x152b25` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x152b38` | `0x1f3255` | FUN_00fd3255 | [T-494-0x1f3255-FUN_00fd3255.md](T-494-0x1f3255-FUN_00fd3255.md) |
| `0x152b71` | `0xe39f` | FUN_00dee39f | [T-597-0xe39f-FUN_00dee39f.md](T-597-0xe39f-FUN_00dee39f.md) |
| `0x152b9f` | `0xf8906` | FUN_00ed8906 | [T-414-0xf8906-FUN_00ed8906.md](T-414-0xf8906-FUN_00ed8906.md) |
| `0x152ba6` | `0x1f04eb` | FUN_00fd04eb | [T-335-0x1f04eb-FUN_00fd04eb.md](T-335-0x1f04eb-FUN_00fd04eb.md) |
| `0x152bb4` | `0x1f3296` | FUN_00fd3296 | [T-335-0x1f3296-FUN_00fd3296.md](T-335-0x1f3296-FUN_00fd3296.md) |
| `0x152bc6` | `0x15156c` | FUN_00f3156c | [T-391-0x15156c-FUN_00f3156c.md](T-391-0x15156c-FUN_00f3156c.md) |
| `0x152c10` | `0x1554b3` | FUN_00f354b3 | [T-427-0x1554b3-FUN_00f354b3.md](T-427-0x1554b3-FUN_00f354b3.md) |
| `0x152c26` | `0x156b4d` | FUN_00f36b4d | [T-252-0x156b4d-FUN_00f36b4d.md](T-252-0x156b4d-FUN_00f36b4d.md) |
| `0x152c36` | `0x15cd81` | FUN_00f3cd81 | [T-476-0x15cd81-FUN_00f3cd81.md](T-476-0x15cd81-FUN_00f3cd81.md) |
| `0x152c3d` | `0xa05c7` | FUN_00e805c7 | [T-327-0xa05c7-FUN_00e805c7.md](T-327-0xa05c7-FUN_00e805c7.md) |

Referenced strings (exact):

- `hp_com` at `0x11883c4`
- `e:\bigboat\bz2\source\fun3d\gameobject.cpp` at `0x119ef68`
- `Sun May  5 20:42:10 2019` at `0x119ef94`
- `JOIN, GO::Init change ID 0x%08X to local DPID 0x%08X` at `0x119effc`
- `JOIN, GO::Init not user change ID 0x%08X to UNKNOWN` at `0x119f034`

#### `0x1532cd` — save_state_fields (1,270 bytes)

Inventory name `FUN_00f332cd`; body SHA-256 `0ae62e5302c2291f2c1a431563263a8659d570437e638d9764fb835f440d5fbb`;
421 decoded instructions over 1,270 bytes;
10 direct and 40 indirect call sites.

Direct callers: `0x131dca` (inside `0x131d2d`), `0x13f244` (inside `0x13efbc`), `0x168697` (inside `0x168663`), `0x17490d` (inside `0x1748a6`), `0x17c0f8` (inside `0x17c0bb`), `0x2489f9` (inside `0x2489d7`).

The save-field writer: it carries the save-key literals and writes each through a named key.
Among them are the render and identity keys `illumination` (`0x119f3e8`), `euler` (`0x119b82c`),
`name` (`0x119e2c4`), `msgString` (`0x119f3f8`), `saveFlags` (`0x119f404`), `isVisible`
(`0x119f410`), `animStart` (`0x119e544`), `isPinged` (`0x119f41c`), `isObjective`
(`0x119f428`), `EffectsMask` (`0x119f434`) and `isSeen` (`0x119f440`).
Damage attribution is written key by key: `playerShot` (`0x119f4a0`), `playerCollide`,
`friendShot`, `friendCollide`, `enemyShot`, `groundCollide`, `who_shot_me` and
`team_who_shot_me` (`0x119f500`).
Lifetime and health follow -- `remainingLifespan` (`0x119f514`), `lockdownCooldown`,
`curHealth`, `maxHealth`, `addHealth` (`0x119f554`) -- then the identity keys `undefaicmd`
(`0x119f560`), `aiProcess`, `independence`, `gFlags`, `targetHandle` (`0x1186090`),
`birthTime`, `parentHandle`, `my_DPID` (`0x119f59c`) and `isLocked` (`0x119f5a4`).
One key is bounds-checked before it is written: the group warning at `0x119f448`, with
`groupNumber` (`0x119f488`) written next to `allyNumber` (`0x119f494`).
The body is 1,270 bytes with a stack cookie (`__security_check_cookie` through `0x72e4c`); six
call sites reach it, including `0x131d2d`, `0x168663` and `0x2489d7`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x153368` | `0x14faf2` | FUN_00f2faf2 | [T-654-0x14faf2-FUN_00f2faf2.md](T-654-0x14faf2-FUN_00f2faf2.md) |
| `0x15337a` | `0x14fa3b` | FUN_00f2fa3b | [T-656-0x14fa3b-FUN_00f2fa3b.md](T-656-0x14fa3b-FUN_00f2fa3b.md) |
| `0x1533a3` | `0xa64ee` | FUN_00e864ee | [T-621-0xa64ee-FUN_00e864ee.md](T-621-0xa64ee-FUN_00e864ee.md) |
| `0x1533bb` | `0xa64ee` | FUN_00e864ee | [T-621-0xa64ee-FUN_00e864ee.md](T-621-0xa64ee-FUN_00e864ee.md) |
| `0x1534b4` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x153512` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x1536d9` | `0xbee3` | FUN_00debee3 | [T-220-0xbee3-FUN_00debee3.md](T-220-0xbee3-FUN_00debee3.md) |
| `0x153753` | `0x204a4e` | FUN_00fe4a4e | [T-279-0x204a4e-FUN_00fe4a4e.md](T-279-0x204a4e-FUN_00fe4a4e.md) |
| `0x15375c` | `0x1f005c` | FUN_00fd005c | [T-149-0x1f005c-FUN_00fd005c.md](T-149-0x1f005c-FUN_00fd005c.md) |
| `0x1537ba` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `targetHandle` at `0x1186090`
- `independence` at `0x118ebf0`
- `euler` at `0x119b82c`
- `name` at `0x119e2c4`
- `animStart` at `0x119e544`
- `e:\bigboat\bz2\source\fun3d\gameobject.cpp` at `0x119ef68`
- `Sun May  5 20:42:10 2019` at `0x119ef94`
- `illumination` at `0x119f3e8`
- `msgString` at `0x119f3f8`
- `saveFlags` at `0x119f404`
- `isVisible` at `0x119f410`
- `isPinged` at `0x119f41c`
- `isObjective` at `0x119f428`
- `EffectsMask` at `0x119f434`
- `isSeen` at `0x119f440`
- `Group number (%d) out of range. Won't be properly loaded/saved` at `0x119f448`
- `groupNumber` at `0x119f488`
- `allyNumber` at `0x119f494`
- `playerShot` at `0x119f4a0`
- `playerCollide` at `0x119f4ac`
- `friendShot` at `0x119f4bc`
- `friendCollide` at `0x119f4c8`
- `enemyShot` at `0x119f4d8`
- `groundCollide` at `0x119f4e4`
- `who_shot_me` at `0x119f4f4`
- `team_who_shot_me` at `0x119f500`
- `remainingLifespan` at `0x119f514`
- `lockdownCooldown` at `0x119f528`
- `curHealth` at `0x119f53c`
- `maxHealth` at `0x119f548`
- `addHealth` at `0x119f554`
- `undefaicmd` at `0x119f560`
- `aiProcess` at `0x119f56c`
- `gFlags` at `0x119f578`
- `birthTime` at `0x119f580`
- `parentHandle` at `0x119f58c`
- `my_DPID` at `0x119f59c`
- `isLocked` at `0x119f5a4`

#### `0x1547f9` — entity_list_init (274 bytes)

Inventory name `FUN_00f347f9`; body SHA-256 `088dde5570b4b420ff63d09174c184011cff188b4709bf230eccca06011813f8`;
59 decoded instructions over 274 bytes;
6 direct and 0 indirect call sites.

Direct callers: `0x1312f3` (inside `0x1312e1`), `0x13f9c4` (inside `0x13f9b2`), `0x14a1ad` (inside `0x14a1a2`), `0x1502b3`, `0x1685d5` (inside `0x1685ca`), `0x174363` (inside `0x174358`), `0x17bef1` (inside `0x17bee6`).

A 274-byte initialiser for the object's entity list: it opens with `__EH_prolog3` (`0x739f5`)
and a vector constructor through `0x735f8`, then reserves the slots at `0x43c` through `0x468`
and `0x57c` through `0x588`.
It shares the constructor's size refusal (`0x11879b4`), checked after the obj76 helper
`0x1ef68d` and before the records at `0x4dc` and `0x478` are written.
Seven call sites reach it, including `0x1312e1`, `0x1685ca` and `0x17bee6`; it returns with
`ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x154800` | `0x739f5` | __EH_prolog3 | — |
| `0x15480b` | `0x1ef68d` | FUN_00fcf68d | [CORE-OBJ76.md](CORE-OBJ76.md) |
| `0x154878` | `0x735f8` | `eh_vector_constructor_iterator' | [T-375-0x735f8-_eh_vector_constructor_iterator_.md](T-375-0x735f8-_eh_vector_constructor_iterator_.md) |
| `0x1548ed` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1548fc` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x154903` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `ERROR: entity '%s' larger than buffer: %d > %d` at `0x11879b4`
- `e:\bigboat\bz2\source\fun3d\gameobject.cpp` at `0x119ef68`
- `Sun May  5 20:42:10 2019` at `0x119ef94`

#### `0x15490b` — copy_deprecated (82 bytes)

Inventory name `FUN_00f3490b`; body SHA-256 `ab62c6ec5c518334db67525a58b718b90570bb815357deeac88a696364979cc0`;
17 decoded instructions over 82 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x13fa27` (inside `0x13fa1b`), `0x1750d0` (inside `0x1750c7`), `0x19126a` (inside `0x191261`).

The deprecated copy entry: 82 bytes that write only a diagnostic, never a copy.
It sets the source globals at `0xb642058` and `0xb642060`, the line `0x1389` (5001) at
`0xb64205c` and severity `1` at `0xb642064`, then logs `GameObject::Copy deprecated`
(`0x119f5c8`) through `0x110d6a8` and `0x110d53a`.
No data field is touched and no other function is called; it returns the object in `eax` with
`ret 4`. Three call sites still reach it (`0x13fa1b`, `0x1750c7`, `0x191261`), so the deprecated
path is live code, not dead.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x154946` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x154954` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\gameobject.cpp` at `0x119ef68`
- `Sun May  5 20:42:10 2019` at `0x119ef94`
- `GameObject::Copy deprecated` at `0x119f5c8`

#### `0x154cfa` — set_as_user (563 bytes)

Inventory name `FUN_00f34cfa`; body SHA-256 `1edd751d4af77a8a64f070d8dc5e3f7dbc6ab395d72d149277d6874b8c084be9`;
157 decoded instructions over 563 bytes;
20 direct and 3 indirect call sites.

Direct callers: `0x13e2cc` (inside `0x13e2c9`).

`GameObject::SetAsUser`, named by `JOIN, GO::SetAsUser change ID 0x%08X to local` (`0x119f074`).
It reads the join flag at `0x123d730` and the DPID tables at `0x123d72c`, `0x123d734`,
`0x126d8c8`, `0x126d8cc` and `0x123d9f4`.
The ownership switch writes `0x420`, `0x47c`, `0x498` and `0x49c` and re-points the per-object
tables through `0xef75c4` (four calls) and `0xf62474` (three calls), with the shared remote path
`0xf9bd88`, the DPID helper `0xf351ab` and `0xf36c0e`/`0xf3694b` on the way.
One caller is recorded, inside `0x13e2c9`; the body ends with `leave` and `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x154d0d` | `0x1bbd88` | FUN_00f9bd88 | [T-534-0x1bbd88-FUN_00f9bd88.md](T-534-0x1bbd88-FUN_00f9bd88.md) |
| `0x154d38` | `0x1175c4` | FUN_00ef75c4 | [T-488-0x1175c4-FUN_00ef75c4.md](T-488-0x1175c4-FUN_00ef75c4.md) |
| `0x154d42` | `0x1175c4` | FUN_00ef75c4 | [T-488-0x1175c4-FUN_00ef75c4.md](T-488-0x1175c4-FUN_00ef75c4.md) |
| `0x154d94` | `0x182474` | FUN_00f62474 | [T-499-0x182474-FUN_00f62474.md](T-499-0x182474-FUN_00f62474.md) |
| `0x154da4` | `0x182474` | FUN_00f62474 | [T-499-0x182474-FUN_00f62474.md](T-499-0x182474-FUN_00f62474.md) |
| `0x154dc2` | `0x182474` | FUN_00f62474 | [T-499-0x182474-FUN_00f62474.md](T-499-0x182474-FUN_00f62474.md) |
| `0x154dd7` | `0x1551ab` | FUN_00f351ab | [T-252-0x1551ab-FUN_00f351ab.md](T-252-0x1551ab-FUN_00f351ab.md) |
| `0x154df9` | `0x1ef645` | FUN_00fcf645 | [T-535-0x1ef645-FUN_00fcf645.md](T-535-0x1ef645-FUN_00fcf645.md) |
| `0x154e00` | `0x156c0e` | FUN_00f36c0e | [T-238-0x156c0e-FUN_00f36c0e.md](T-238-0x156c0e-FUN_00f36c0e.md) |
| `0x154e09` | `0x15694b` | FUN_00f3694b | [T-490-0x15694b-FUN_00f3694b.md](T-490-0x15694b-FUN_00f3694b.md) |
| `0x154e1e` | `0x21af2d` | FUN_00ffaf2d | [T-427-0x21af2d-FUN_00ffaf2d.md](T-427-0x21af2d-FUN_00ffaf2d.md) |
| `0x154e6f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x154e7d` | `0x151e3c` | FUN_00f31e3c | [T-512-0x151e3c-FUN_00f31e3c.md](T-512-0x151e3c-FUN_00f31e3c.md) |
| `0x154ea6` | `0xa0621` | FUN_00e80621 | [T-218-0xa0621-FUN_00e80621.md](T-218-0xa0621-FUN_00e80621.md) |
| `0x154ed5` | `0x1175c4` | FUN_00ef75c4 | [T-488-0x1175c4-FUN_00ef75c4.md](T-488-0x1175c4-FUN_00ef75c4.md) |
| `0x154edf` | `0x1175c4` | FUN_00ef75c4 | [T-488-0x1175c4-FUN_00ef75c4.md](T-488-0x1175c4-FUN_00ef75c4.md) |
| `0x154ef6` | `0x15cd81` | FUN_00f3cd81 | [T-476-0x15cd81-FUN_00f3cd81.md](T-476-0x15cd81-FUN_00f3cd81.md) |
| `0x154f17` | `0x1ab552` | FUN_00f8b552 | [T-288-0x1ab552-FUN_00f8b552.md](T-288-0x1ab552-FUN_00f8b552.md) |
| `0x154f1c` | `0x197375` | FUN_00f77375 | [T-285-0x197375-FUN_00f77375.md](T-285-0x197375-FUN_00f77375.md) |
| `0x154f23` | `0x14f616` | FUN_00f2f616 | [T-566-0x14f616-FUN_00f2f616.md](T-566-0x14f616-FUN_00f2f616.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\gameobject.cpp` at `0x119ef68`
- `Sun May  5 20:42:10 2019` at `0x119ef94`
- `JOIN, GO::SetAsUser change ID 0x%08X to local DPID 0x%08X` at `0x119f074`

#### `0x1560ee` — set_as_remote (384 bytes)

Inventory name `FUN_00f360ee`; body SHA-256 `4eca6bd7a9fa9f95a806e0f4dfb0e2852c83e210c5f0a99b377858c2e1e87726`;
109 decoded instructions over 384 bytes;
15 direct and 3 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

`GameObject::SetAsRemote`, named by `JOIN, GO::SetAsRemote user change ID 0x%08X ->`
(`0x119f0b0`).
It opens with `cmp dword ptr [0x123d730], 0` and branches to `0xf36103` when the join flag is
set, so the remote ownership path is gated on that flag.
It writes the same ownership fields as the user path -- `0x420`, `0x47c`, `0x498`, `0x49c` --
and re-points the tables through `0xf62474`, `0xf62513`, `0xf36c0e` and `0xf3694b`, calling
`0xfb36d7`, `0x1ef674` and `0xffaf2d` on the way.
No direct caller is recorded, so it is reached through a stored pointer; it returns with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1560fe` | `0x1bbd88` | FUN_00f9bd88 | [T-534-0x1bbd88-FUN_00f9bd88.md](T-534-0x1bbd88-FUN_00f9bd88.md) |
| `0x156103` | `0x21af2d` | FUN_00ffaf2d | [T-427-0x21af2d-FUN_00ffaf2d.md](T-427-0x21af2d-FUN_00ffaf2d.md) |
| `0x156144` | `0x1d36d7` | FUN_00fb36d7 | [T-496-0x1d36d7-FUN_00fb36d7.md](T-496-0x1d36d7-FUN_00fb36d7.md) |
| `0x156179` | `0x182474` | FUN_00f62474 | [T-499-0x182474-FUN_00f62474.md](T-499-0x182474-FUN_00f62474.md) |
| `0x156192` | `0x182474` | FUN_00f62474 | [T-499-0x182474-FUN_00f62474.md](T-499-0x182474-FUN_00f62474.md) |
| `0x156199` | `0x1ef674` | FUN_00fcf674 | [T-641-0x1ef674-FUN_00fcf674.md](T-641-0x1ef674-FUN_00fcf674.md) |
| `0x1561a0` | `0x156c0e` | FUN_00f36c0e | [T-238-0x156c0e-FUN_00f36c0e.md](T-238-0x156c0e-FUN_00f36c0e.md) |
| `0x1561a9` | `0x15694b` | FUN_00f3694b | [T-490-0x15694b-FUN_00f3694b.md](T-490-0x15694b-FUN_00f3694b.md) |
| `0x1561c5` | `0x182513` | FUN_00f62513 | [T-327-0x182513-FUN_00f62513.md](T-327-0x182513-FUN_00f62513.md) |
| `0x1561ca` | `0x21af2d` | FUN_00ffaf2d | [T-427-0x21af2d-FUN_00ffaf2d.md](T-427-0x21af2d-FUN_00ffaf2d.md) |
| `0x15621c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x156227` | `0x151e3c` | FUN_00f31e3c | [T-512-0x151e3c-FUN_00f31e3c.md](T-512-0x151e3c-FUN_00f31e3c.md) |
| `0x15623f` | `0xa0621` | FUN_00e80621 | [T-218-0xa0621-FUN_00e80621.md](T-218-0xa0621-FUN_00e80621.md) |
| `0x156249` | `0x15cd81` | FUN_00f3cd81 | [T-476-0x15cd81-FUN_00f3cd81.md](T-476-0x15cd81-FUN_00f3cd81.md) |
| `0x156262` | `0x14f616` | FUN_00f2f616 | [T-566-0x14f616-FUN_00f2f616.md](T-566-0x14f616-FUN_00f2f616.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\gameobject.cpp` at `0x119ef68`
- `Sun May  5 20:42:10 2019` at `0x119ef94`
- `JOIN, GO::SetAsRemote user change ID 0x%08X -> 0x%08X` at `0x119f0b0`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The nine bodies are the ones whose measured module binding is gameobject.cpp; base-object code that references another file's literal is outside this scope.
- Save-key literals prove which names the writer emits, not their on-disk order or the consumer's reading order.
- No body was executed; field offsets are read or written by measured instructions, but struct meaning and lifetime are not established here.

<!-- procedure-contracts:0x14fbd9 0x150a23 0x151e54 0x15270f 0x1532cd 0x1547f9 0x15490b 0x154cfa 0x1560ee -->
