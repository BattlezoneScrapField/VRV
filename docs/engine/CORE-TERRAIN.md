# Terrain module contracts: clusters, sky, grid and water

The [coverage ledger](COVERAGE.md) attributes a procedure to `terrain` when one of its instructions
references a `terrain` `__FILE__` string. The module has
**10 procedures / 23,819 bytes** and this page
contracts **all 10 / 23,819 bytes** of them, so the
module closes at its binding lower bound with `0` procedures left.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| mapcluster.cpp | 2 | 2,502 |
| rain.cpp | 2 | 1,898 |
| skypoints.cpp | 1 | 3,279 |
| skysprites.cpp | 1 | 2,299 |
| terrain.cpp | 3 | 11,793 |
| waterlayer.cpp | 1 | 2,048 |

## State shared between bodies

Globals referenced by more than one contracted body, measured from their instructions. The five
log-record slots are excluded because every reporting body in the engine uses them.

| global | bodies | procedure |
|---|---|---|
| `0x11335f0` | 4 | `2514560`, `2539231`, `2539386`, `2587817` |
| `0x1133900` | 4 | `2514560`, `2539231`, `2539386`, `2587817` |
| `0x1133958` | 4 | `2514560`, `2539231`, `2539386`, `2587817` |
| `0x11fd1d4` | 3 | `2516525`, `2536256`, `2587817` |
| `0x11fd27c` | 3 | `2516525`, `2539386`, `2587817` |
| `0x11ff180` | 3 | `2516525`, `2521583`, `2539386` |
| `0x123c034` | 3 | `2514560`, `2539386`, `2587817` |
| `0x12facc4` | 3 | `2536256`, `2539386`, `2587817` |
| `0x12facc8` | 3 | `2536256`, `2539386`, `2587817` |
| `0x12faccc` | 3 | `2536256`, `2539386`, `2587817` |
| `0x12facd0` | 3 | `2536256`, `2539386`, `2587817` |
| `0x11fd04c` | 2 | `2514560`, `2539386` |
| `0x11fd100` | 2 | `2516525`, `2521583` |
| `0x1244e24` | 2 | `2516525`, `2539386` |
| `0x1244e28` | 2 | `2516525`, `2539386` |
| `0x1244e2c` | 2 | `2521583`, `2539386` |
| `0x1244e6c` | 2 | `2521583`, `2539386` |
| `0x1246530` | 2 | `2536256`, `2539386` |
| `0x1246538` | 2 | `2536256`, `2539386` |
| `0x12f8d86` | 2 | `2516525`, `2539386` |
| `0x12fa7dc` | 2 | `2516525`, `2539386` |
| `0x12fa7e0` | 2 | `2516525`, `2539386` |
| `0x12fa7e4` | 2 | `2521583`, `2539386` |
| `0x12fa7e8` | 2 | `2521583`, `2539386` |
| `0x12facb0` | 2 | `2539386`, `2587817` |
| `0x12facd4` | 2 | `2536256`, `2539386` |
| `0x12facd8` | 2 | `2536256`, `2539386` |
| `0x629f58c` | 2 | `2514560`, `2521583` |

## Contracts

### mapcluster.cpp

#### `0x2615f0` — build_map_cluster (1,926 bytes)

Inventory name `FUN_010415f0`; body SHA-256 `1e98bef190956460a707933639f019fed74e1cc177e400ea582addf77330a81a`;
592 decoded instructions over 1,926 bytes;
42 direct and 0 indirect call sites.

Direct callers: `0x260e2c` (inside `0x260dd0`).

Builds a MapCluster record: `push 0x24` reserves 36 bytes before `call 0xe539f5`, and the fixed slot
bases `0x12f9a50`, `0x12f9750`, `0x12f9690`, `0x12f9610` and `0x12fa650` are written for the cluster
grid. The class literal carried in the body is `MapCluster`.
The body calls `0x261d80` once per cluster slot -- the same target recurs through the listing -- and then
`0x32d53a`, `0x32d6a8` and `0x72e9b`. Buffer work goes through `0x2cd170`, `0x2cd1e0` and `0x32c613`,
and the failure literal is `Could not create shared indexbuffer for terrain :(`.
It reports through the engine log record: `0xb642058`, `0xb64205c`, `0xb642060`, `0xb642064` and
`0xb642069` are all written, the same five-global idiom `MODULES.md` decoded in another module. The only
recorded caller is a site inside `0x260dd0`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2615f7` | `0x739f5` | __EH_prolog3 | — |
| `0x261814` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x26181e` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x261828` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x261834` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x26185b` | `0x2cd1e0` | FUN_010ad1e0 | [T-175-0x2cd1e0-FUN_010ad1e0.md](T-175-0x2cd1e0-FUN_010ad1e0.md) |
| `0x2618ab` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2618b9` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2618d0` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x2618e3` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x2618f6` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x261909` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x26191c` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x26192f` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x261942` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x261960` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x261aa3` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x261ab7` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x261ac8` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x261ad9` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x261aea` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x261afb` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x261b0c` | `0x261d80` | FUN_01041d80 | [T-490-0x261d80-FUN_01041d80.md](T-490-0x261d80-FUN_01041d80.md) |
| `0x261b2d` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x261b3a` | `0x2cd270` | FUN_010ad270 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x261b7d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x261b8b` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x261b97` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x261bc2` | `0x2cd1e0` | FUN_010ad1e0 | [T-175-0x2cd1e0-FUN_010ad1e0.md](T-175-0x2cd1e0-FUN_010ad1e0.md) |
| `0x261c0d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x261c1b` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x261c31` | `0x2cd270` | FUN_010ad270 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x261c6f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x261c7d` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x261c89` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x261cb3` | `0x2cd1e0` | FUN_010ad1e0 | [T-175-0x2cd1e0-FUN_010ad1e0.md](T-175-0x2cd1e0-FUN_010ad1e0.md) |
| `0x261cfd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x261d0b` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x261d1f` | `0x2cd270` | FUN_010ad270 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x261d5d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x261d6b` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x261d70` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `MapCluster` at `0x1196900`
- `e:\bigboat\bz2\source\terrain\mapcluster.cpp` at `0x11c48b4`
- `Could not create shared indexbuffer for terrain :(` at `0x11c48e4`

#### `0x263910` — create_cluster_from_source (576 bytes)

Inventory name `FUN_01043910`; body SHA-256 `b3facde8d9968a866e2e42a0facdf124d676a548527e8b5218b634a5da381c1f`;
141 decoded instructions over 576 bytes;
7 direct and 0 indirect call sites.

Direct callers: `0x275d98` (inside `0x275cb3`).

The guarded cluster factory. It enters with `mov ebx, ecx`, marks the new object live by storing 1 at
`[ebx + 4]`, and takes the reject path when the source pointer is null: `Trying to create from NULL
cluster` is logged with line `0x410` and, on the alternate branch, `0x411`.
Construction runs through `0x1d372` twice and `0x3f598`, with `0x739be` formatting the diagnostic;
`ret 4` cleans one stack argument. Outside the log record the only state it touches is `0x1855dd0` and
`0x1855dd4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x263917` | `0x739f5` | __EH_prolog3 | — |
| `0x26397d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x26398b` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2639db` | `0x1d372` | FUN_00dfd372 | [T-529-0x1d372-FUN_00dfd372.md](T-529-0x1d372-FUN_00dfd372.md) |
| `0x2639f0` | `0x1d372` | FUN_00dfd372 | [T-529-0x1d372-FUN_00dfd372.md](T-529-0x1d372-FUN_00dfd372.md) |
| `0x263b41` | `0x3f598` | FUN_00e1f598 | [T-311-0x3f598-FUN_00e1f598.md](T-311-0x3f598-FUN_00e1f598.md) |
| `0x263b48` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `Trying to create from NULL cluster` at `0x11c4890`
- `e:\bigboat\bz2\source\terrain\mapcluster.cpp` at `0x11c48b4`

### rain.cpp

#### `0x264ea0` — create_rain_singleton (311 bytes)

Inventory name `FUN_01044ea0`; body SHA-256 `76846a6c6840fda967dbcef64a46c43b36ae1cbea0c56f24ef23f8851c1a4a9a`;
79 decoded instructions over 311 bytes;
12 direct and 0 indirect call sites.

Direct callers: `0x2658de` (inside `0x2658d0`).

Creates the Rain singleton held at `0x12fa6ac`. The body tests that global first, creates the object
through `0x2cd1e0` with `0x2cd270` for the release path, then calls `0x2664c0` twice.
The object literal is `Rain`; the buffer failure is reported with `Could not create indexbuffer for
RainClass :(` at line `0x178`. `0x1fde0` is its largest plain immediate. The single recorded caller is a
site inside `0x2658d0`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x264ea7` | `0x739f5` | __EH_prolog3 | — |
| `0x264ec6` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x264eed` | `0x2cd1e0` | FUN_010ad1e0 | [T-175-0x2cd1e0-FUN_010ad1e0.md](T-175-0x2cd1e0-FUN_010ad1e0.md) |
| `0x264f3c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x264f43` | `0x2664c0` | FUN_010464c0 | [ENVCMD-PARAM-OBJECT-DESTROY-0x2664c0.md](ENVCMD-PARAM-OBJECT-DESTROY-0x2664c0.md) |
| `0x264f52` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x264f73` | `0x2cd270` | FUN_010ad270 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x264fb5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x264fba` | `0x2664c0` | FUN_010464c0 | [ENVCMD-PARAM-OBJECT-DESTROY-0x2664c0.md](ENVCMD-PARAM-OBJECT-DESTROY-0x2664c0.md) |
| `0x264fc0` | `0x72ea4` | free | — |
| `0x264fcb` | `0x72ea4` | free | — |
| `0x264fd1` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\terrain\rain.cpp` at `0x11c4934`
- `Could not create indexbuffer for RainClass :(` at `0x11c49f0`
- `Rain` at `0x11c4a20`

#### `0x265e80` — read_sky_parameter_file (1,587 bytes)

Inventory name `FUN_01045e80`; body SHA-256 `2f3934790289c8bdc5f1fa52d17821ab94bb9b3a5afc5590ef883d46d068b1ad`;
378 decoded instructions over 1,587 bytes;
17 direct and 14 indirect call sites.

Direct callers: `0xfab84` (inside `0xfaa99`).

Reads a sky parameter file. The prologue builds a 380-byte (`0x17c`) frame with the stack cookie
`0x123c034`, and a 260-byte (`0x104`) name buffer is filled before `Reading Sky File %s` is printed.
A missing or malformed file is not fatal: the body prints
`Missing or bad sky parameter file \"%s\", create a new one`, keeps the compiled defaults and continues,
then summarises the parsed state as
`Sky file %s Rain %s Lightning %s Splat %s OnP %g OffP %g TranP %g` with `ENABLED` and `DISABLED`
filling the three switches.
`0x534b595f` is the dword tag tested at the head of the parse (the ASCII `SKY_` in little-endian order)
and `0x10000` bounds the parsed counts. The extension literal is `.SKY`. The single recorded caller is
a site inside `0xfaa99`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x265eeb` | `0x2658d0` | FUN_010458d0 | [ENVCMD-BOOTSTRAP-0x2658d0.md](ENVCMD-BOOTSTRAP-0x2658d0.md) |
| `0x265ef0` | `0x25e0b1` | FUN_0103e0b1 | [T-276-0x25e0b1-FUN_0103e0b1.md](T-276-0x25e0b1-FUN_0103e0b1.md) |
| `0x265f05` | `0x25f288` | FUN_0103f288 | [T-611-0x25f288-FUN_0103f288.md](T-611-0x25f288-FUN_0103f288.md) |
| `0x265f0a` | `0x277847` | FUN_01057847 | [T-651-0x277847-FUN_01057847.md](T-651-0x277847-FUN_01057847.md) |
| `0x265f0f` | `0x228994` | FUN_01008994 | [T-171-0x228994-FUN_01008994.md](T-171-0x228994-FUN_01008994.md) |
| `0x265f1c` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x265f6d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2660b3` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2660c2` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x2660e8` | `0x264a10` | FUN_01044a10 | [ENVCMD-REBUILD-GRID-0x264a10.md](ENVCMD-REBUILD-GRID-0x264a10.md) |
| `0x2660f3` | `0x269067` | FUN_01049067 | [T-249-0x269067-FUN_01049067.md](T-249-0x269067-FUN_01049067.md) |
| `0x2660f8` | `0x25deea` | FUN_0103deea | [T-276-0x25deea-FUN_0103deea.md](T-276-0x25deea-FUN_0103deea.md) |
| `0x266102` | `0x26662d` | FUN_0104662d | — |
| `0x266107` | `0x267595` | FUN_01047595 | [T-249-0x267595-FUN_01047595.md](T-249-0x267595-FUN_01047595.md) |
| `0x26610c` | `0x2288e7` | FUN_010088e7 | [T-337-0x2288e7-FUN_010088e7.md](T-337-0x2288e7-FUN_010088e7.md) |
| `0x2661b7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2661cd` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `.SKY` at `0x11c4918`
- `Reading Sky File %s` at `0x11c4920`
- `e:\bigboat\bz2\source\terrain\rain.cpp` at `0x11c4934`
- `ENABLED` at `0x11c495c`
- `Missing or bad sky parameter file "%s", create a new one` at `0x11c4964`
- `Sky file %s Rain %s Lightning %s Splat %s OnP %g OffP %g TranP %g` at `0x11c49a0`
- `DISABLED` at `0x11c49e4`

### skypoints.cpp

#### `0x26662d` — load_sky_points (3,279 bytes)

Inventory name `FUN_0104662d`; body SHA-256 `b3117fd2c9fed7c9600156f032254b17dee9fa8a488382dd90ac1501377c0aed`;
838 decoded instructions over 3,279 bytes;
61 direct and 6 indirect call sites.

Direct callers: `0x6d770` (inside `0x6c6a2`), `0x6fa31` (inside `0x6c6a2`), `0x7064c` (inside `0x6c6a2`), `0x707c5` (inside `0x6c6a2`), `0x70c36` (inside `0x6c6a2`), `0x266102` (inside `0x265e80`), `0x267385` (inside `0x26735e`).

Loads the sky-point set. The body allocates a 280-byte (`0x118`) record -- `push 8` for the type and
`push 0x118` for the size, then `call 0x1118da6` -- and clamps instead of failing:
`Too many SkyPoints specified(%d). Exceeded max, clamping.` carries the count, while the shorter
`Too many skypoints` marks the hard limit.
The class literal is `SkyPoints` and `NULL` is the fallback name stored for an empty slot. Five call
sites inside `0x6c6a2` and one inside `0x265e80` are recorded, so the loader is reachable both from the
sky reader and from a single multi-site caller.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x266639` | `0x338da6` | __EH_prolog3_align | — |
| `0x266643` | `0x2672fc` | FUN_010472fc | [T-560-0x2672fc-FUN_010472fc.md](T-560-0x2672fc-FUN_010472fc.md) |
| `0x2666ae` | `0xe881` | FUN_00dee881 | [T-335-0xe881-FUN_00dee881.md](T-335-0xe881-FUN_00dee881.md) |
| `0x266770` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x266781` | `0x2672fc` | FUN_010472fc | [T-560-0x2672fc-FUN_010472fc.md](T-560-0x2672fc-FUN_010472fc.md) |
| `0x2667a1` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26682e` | `0x2220bb` | FUN_010020bb | [T-481-0x2220bb-FUN_010020bb.md](T-481-0x2220bb-FUN_010020bb.md) |
| `0x266844` | `0x2220bb` | FUN_010020bb | [T-481-0x2220bb-FUN_010020bb.md](T-481-0x2220bb-FUN_010020bb.md) |
| `0x266864` | `0x2220bb` | FUN_010020bb | [T-481-0x2220bb-FUN_010020bb.md](T-481-0x2220bb-FUN_010020bb.md) |
| `0x266883` | `0x2220bb` | FUN_010020bb | [T-481-0x2220bb-FUN_010020bb.md](T-481-0x2220bb-FUN_010020bb.md) |
| `0x2668ba` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x2668c9` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x2668d8` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x2668e7` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x2669c7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2669d5` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x266a44` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x266a6e` | `0x2c70c0` | FUN_010a70c0 | [T-221-0x2c70c0-FUN_010a70c0.md](T-221-0x2c70c0-FUN_010a70c0.md) |
| `0x266a8d` | `0x2c7150` | FUN_010a7150 | [T-335-0x2c7150-FUN_010a7150.md](T-335-0x2c7150-FUN_010a7150.md) |
| `0x266a98` | `0x2672fc` | FUN_010472fc | [T-560-0x2672fc-FUN_010472fc.md](T-560-0x2672fc-FUN_010472fc.md) |
| `0x266a9e` | `0x72ea4` | free | — |
| `0x266aaa` | `0x72ea4` | free | — |
| `0x266b6a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x266b87` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x266bb0` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x266c30` | `0x2220bb` | FUN_010020bb | [T-481-0x2220bb-FUN_010020bb.md](T-481-0x2220bb-FUN_010020bb.md) |
| `0x266c46` | `0x2220bb` | FUN_010020bb | [T-481-0x2220bb-FUN_010020bb.md](T-481-0x2220bb-FUN_010020bb.md) |
| `0x266c5d` | `0x2220bb` | FUN_010020bb | [T-481-0x2220bb-FUN_010020bb.md](T-481-0x2220bb-FUN_010020bb.md) |
| `0x266c8f` | `0x2220bb` | FUN_010020bb | [T-481-0x2220bb-FUN_010020bb.md](T-481-0x2220bb-FUN_010020bb.md) |
| `0x266cac` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x266cbb` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x266cca` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x266cd9` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x266d37` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x266d46` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x266d55` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x266d64` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x266dbd` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x266dcc` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x266ddb` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x266dea` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x266e30` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x266e3f` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x266e4e` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x266e5d` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x266fdc` | `0x15687` | FUN_00df5687 | [T-479-0x15687-FUN_00df5687.md](T-479-0x15687-FUN_00df5687.md) |
| `0x267031` | `0x15687` | FUN_00df5687 | [T-479-0x15687-FUN_00df5687.md](T-479-0x15687-FUN_00df5687.md) |
| `0x26708c` | `0x15687` | FUN_00df5687 | [T-479-0x15687-FUN_00df5687.md](T-479-0x15687-FUN_00df5687.md) |
| `0x2670fd` | `0x15687` | FUN_00df5687 | [T-479-0x15687-FUN_00df5687.md](T-479-0x15687-FUN_00df5687.md) |
| `0x267128` | `0x15687` | FUN_00df5687 | [T-479-0x15687-FUN_00df5687.md](T-479-0x15687-FUN_00df5687.md) |
| `0x267159` | `0x15687` | FUN_00df5687 | [T-479-0x15687-FUN_00df5687.md](T-479-0x15687-FUN_00df5687.md) |
| `0x267186` | `0x15687` | FUN_00df5687 | [T-479-0x15687-FUN_00df5687.md](T-479-0x15687-FUN_00df5687.md) |
| `0x2671d5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2671e6` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x267247` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x267271` | `0x2c70c0` | FUN_010a70c0 | [T-221-0x2c70c0-FUN_010a70c0.md](T-221-0x2c70c0-FUN_010a70c0.md) |
| `0x267288` | `0x2672fc` | FUN_010472fc | [T-560-0x2672fc-FUN_010472fc.md](T-560-0x2672fc-FUN_010472fc.md) |
| `0x2672a3` | `0x2c7150` | FUN_010a7150 | [T-335-0x2c7150-FUN_010a7150.md](T-335-0x2c7150-FUN_010a7150.md) |
| `0x2672b1` | `0x72ea4` | free | — |
| `0x2672e0` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x2672f6` | `0x338d21` | __EH_epilog3_align | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `NULL` at `0x119f2c0`
- `Too many skypoints` at `0x11c4aac`
- `e:\bigboat\bz2\source\terrain\skypoints.cpp` at `0x11c4ac0`
- `Too many SkyPoints specified(%d). Exceeded max, clamping.` at `0x11c4aec`
- `SkyPoints` at `0x11c4b28`

### skysprites.cpp

#### `0x2679ef` — render_skydome (2,299 bytes)

Inventory name `FUN_010479ef`; body SHA-256 `2f26bf47ddb68f40afc9ddd859fa0e8cf37e7faabacf3170c7f8ac9bb5ab8344`;
605 decoded instructions over 2,299 bytes;
33 direct and 0 indirect call sites.

Direct callers: `0x25ddb9` (inside `0x25daa9`), `0x25de5e` (inside `0x25daa9`).

Renders the skydome and refuses bad geometry rather than failing the frame:
`INFO: Skydome geometry has invalid number (%d) of indices. Skipping render` guards the index count, and
two buffer paths have their own text -- `Could not create shared indexbuffer for skydome :(` and
`Could not create temp indices buffer for skydome :(`. The class literal is `SkySprites`.
It allocates a 168-byte (`0xa8`) object with `push 0x10` and `push 0xa8` before `call 0x1118da6`, and the
draw work runs through `0x2c7410`, `0x2c7680`, `0x3368d0` and `0x21e7a7`. `0x493e0` (300,000) is the
largest plain immediate in the body. Both recorded callers are sites inside `0x25daa9`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2679fb` | `0x338da6` | __EH_prolog3_align | — |
| `0x267a17` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x267a32` | `0x72ea4` | free | — |
| `0x267a65` | `0x2cd5a0` | FUN_010ad5a0 | [T-487-0x2cd5a0-FUN_010ad5a0.md](T-487-0x2cd5a0-FUN_010ad5a0.md) |
| `0x267ac8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x267ae6` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x267b2e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x267b4b` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x267b91` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x267ba0` | `0x72e8d` | FUN_00e52e8d | [OPERATOR-DELETE-0x72e8d.md](OPERATOR-DELETE-0x72e8d.md) |
| `0x267bbb` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x267be3` | `0x2cd1e0` | FUN_010ad1e0 | [T-175-0x2cd1e0-FUN_010ad1e0.md](T-175-0x2cd1e0-FUN_010ad1e0.md) |
| `0x267c4b` | `0x74575` | memcpy | — |
| `0x267c83` | `0x2cd270` | FUN_010ad270 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x267cc5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x267cd1` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x267cde` | `0x72ea4` | free | — |
| `0x267d1f` | `0x2c7410` | FUN_010a7410 | [T-486-0x2c7410-FUN_010a7410.md](T-486-0x2c7410-FUN_010a7410.md) |
| `0x267d2f` | `0x2cd5a0` | FUN_010ad5a0 | [T-487-0x2cd5a0-FUN_010ad5a0.md](T-487-0x2cd5a0-FUN_010ad5a0.md) |
| `0x267d4f` | `0x2c7680` | FUN_010a7680 | [T-159-0x2c7680-FUN_010a7680.md](T-159-0x2c7680-FUN_010a7680.md) |
| `0x267e47` | `0x3368d0` | FUN_011168d0 | [T-472-0x3368d0-FUN_011168d0.md](T-472-0x3368d0-FUN_011168d0.md) |
| `0x267f58` | `0x21e7a7` | FUN_00ffe7a7 | [T-335-0x21e7a7-FUN_00ffe7a7.md](T-335-0x21e7a7-FUN_00ffe7a7.md) |
| `0x2680dc` | `0x335b00` | FUN_01115b00 | [T-591-0x335b00-FUN_01115b00.md](T-591-0x335b00-FUN_01115b00.md) |
| `0x268103` | `0x74575` | memcpy | — |
| `0x26810e` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x268154` | `0x32df68` | FUN_0110df68 | [T141-0x32df68-FUN_0110df68.md](T141-0x32df68-FUN_0110df68.md) |
| `0x268162` | `0x2c89c0` | FUN_010a89c0 | [T-221-0x2c89c0-FUN_010a89c0.md](T-221-0x2c89c0-FUN_010a89c0.md) |
| `0x268183` | `0x203d2` | FUN_00e003d2 | [T-467-0x203d2-FUN_00e003d2.md](T-467-0x203d2-FUN_00e003d2.md) |
| `0x2681a1` | `0x2c9440` | FUN_010a9440 | [T-467-0x2c9440-FUN_010a9440.md](T-467-0x2c9440-FUN_010a9440.md) |
| `0x268250` | `0x2c93e0` | FUN_010a93e0 | [T-465-0x2c93e0-FUN_010a93e0.md](T-465-0x2c93e0-FUN_010a93e0.md) |
| `0x268255` | `0x2c9500` | FUN_010a9500 | [T-159-0x2c9500-FUN_010a9500.md](T-159-0x2c9500-FUN_010a9500.md) |
| `0x2682c6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2682e4` | `0x338d21` | __EH_epilog3_align | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\terrain\skysprites.cpp` at `0x11c4b34`
- `Could not create shared indexbuffer for skydome :(` at `0x11c4b64`
- `INFO: Skydome geometry has invalid number (%d) of indices. Skipping render` at `0x11c4b98`
- `SkySprites` at `0x11c4be4`
- `Could not create temp indices buffer for skydome :(` at `0x11c4bf0`
- `RenderDome has invalid number verts (%d) and/or indices(%d) in use. Skipping` at `0x11c4c28`

### terrain.cpp

#### `0x26b340` — validate_terrain_grid (949 bytes)

Inventory name `FUN_0104b340`; body SHA-256 `47b7b4155324ee1928d67c8f1aac47d996b7398de3d1d49f697f03214a027341`;
236 decoded instructions over 949 bytes;
8 direct and 0 indirect call sites.

Direct callers: `0x26d0e6` (inside `0x26bf7a`), `0x26e1e0` (inside `0x26bf7a`).

Validates the terrain grid against the parameter DB and repairs it in place. Each of the four
messages -- `Terrain Grid Width Not Valid.  Adjusted to %f`, `Terrain Grid Depth Not Valid.  Adjusted to
%f`, `Terrain Grid Min X Not Valid.  Adjusted to %f` and `Terrain Grid Min Z Not Valid.  Adjusted to
%f` -- is emitted only after the bad value has been replaced, so the warning states what the engine used.
The limits are `0x1000` and `0xffffffe0`, and the hashed parameter keys are `0x362fa3aa`, `0x2f6d7f50`,
`0xe85f77a8`, `0xd09795c6` and `0xd915aea8`. Its line constant is `0x2b6`. Both recorded callers are
sites inside `0x26bf7a`, so the loader is the only reader of this validator.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x26b361` | `0x16aad6` | FUN_00f4aad6 | [ODF-ATOI-0x16aad6.md](ODF-ATOI-0x16aad6.md) |
| `0x26b376` | `0x16aad6` | FUN_00f4aad6 | [ODF-ATOI-0x16aad6.md](ODF-ATOI-0x16aad6.md) |
| `0x26b395` | `0x16aad6` | FUN_00f4aad6 | [ODF-ATOI-0x16aad6.md](ODF-ATOI-0x16aad6.md) |
| `0x26b3b4` | `0x16aad6` | FUN_00f4aad6 | [ODF-ATOI-0x16aad6.md](ODF-ATOI-0x16aad6.md) |
| `0x26b47d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x26b541` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x26b64b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x26b6cc` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\terrain\terrain.cpp` at `0x11c4cb8`
- `Terrain Grid Width Not Valid.  Adjusted to %f` at `0x11c4d08`
- `Sun Apr 28 19:52:33 2019` at `0x11c4d38`
- `Terrain Grid Min X Not Valid.  Adjusted to %f` at `0x11c4d54`
- `Terrain Grid Depth Not Valid.  Adjusted to %f` at `0x11c4d84`
- `Terrain Grid Min Z Not Valid.  Adjusted to %f` at `0x11c4dbc`

#### `0x26bedf` — load_world_base (155 bytes)

Inventory name `FUN_0104bedf`; body SHA-256 `ac6c1122949044fb0bdd3282d699c190f8349a02c560ac36218a67b68b29503b`;
44 decoded instructions over 155 bytes;
3 direct and 3 indirect call sites.

Direct callers: `0x21b1ae` (inside `0x21b133`), `0x21c050` (inside `0x21b9ad`), `0x21c086` (inside `0x21b9ad`), `0x26e941`, `0x26ece4` (inside `0x26ea48`).

Loads the world base file. A gate on the byte `0x126b060` returns immediately when the base is already
loaded, which makes the body once-only; the name is built into a 260-byte (`0x104`) buffer and printed
as `Loading world base %s`, and the extension literal is `.TRN`.
File work goes through `0x16a9f8` and `0x16a8b3`, and line `0x7ad` tags the log record. The same
`0x126b060` byte is tested by this body and by the terrain loader, so one flag gates the terrain and
world-base load together. Four call sites are recorded, inside `0x21b133`, `0x21b9ad` and `0x26ea48`,
plus one unnamed caller.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x26bef4` | `0x16a9f8` | FUN_00f4a9f8 | [T-206-0x16a9f8-FUN_00f4a9f8.md](T-206-0x16a9f8-FUN_00f4a9f8.md) |
| `0x26bf2f` | `0x16a8b3` | FUN_00f4a8b3 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0x26bf6e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\terrain\terrain.cpp` at `0x11c4cb8`
- `Sun Apr 28 19:52:33 2019` at `0x11c4d38`
- `Loading world base %s` at `0x11c4fb8`
- `.TRN` at `0x11c4fd0`

#### `0x26bf7a` — load_terrain (10,689 bytes)

Inventory name `FUN_0104bf7a`; body SHA-256 `7045e98abdc28fe3b24f56dd322277e489cff3eec2373399ab8e85fa88001f10`;
2736 decoded instructions over 10,689 bytes;
159 direct and 43 indirect call sites.

Direct callers: `0x21b1b3` (inside `0x21b133`), `0x21c055` (inside `0x21b9ad`), `0x21c08b` (inside `0x21b9ad`), `0x26e946`.

The terrain loader, and the largest body in the module at 10,689 bytes over 2,736 instructions. Its own
literal set names it: `LoadTerrain`, `.TER`, `Terrain Init Shaders`, `localfog_volumetexture.dds`, and
the per-map keys `Alpha%d`, `HeightErrorLimit%d`, `ColorErrorLimit%d` and `MusicTrack%d`.
Grid size is validated before buffers are built: `WARNING: TERRAIN SIZE X NOT A MULTIPLE OF 32 (%d ..
%d)` and its Z twin fire when the grid does not divide by 32, and `0x9800` with `0x800` bound the
allocations.
The only non-integer constants are `0x3dcccccd` (0.1) and `0x38d1b717` (1e-4), and the parameter key
`0x362fa3aa` is the same one `0x26b340` uses, which ties the grid validator to this loader. Four call
sites reach it, inside `0x21b133`, `0x21b9ad` and `0x26e946`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x26bfa3` | `0x74530` | __alloca_probe | — |
| `0x26bfd4` | `0x3fbc9` | FUN_00e1fbc9 | — |
| `0x26bfe0` | `0x3fbd4` | FUN_00e1fbd4 | — |
| `0x26bfec` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c007` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c060` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c12c` | `0x2caa60` | FUN_010aaa60 | [T-168-0x2caa60-FUN_010aaa60.md](T-168-0x2caa60-FUN_010aaa60.md) |
| `0x26c14a` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c1cb` | `0x16af97` | FUN_00f4af97 | [ODF-BYTE4-0x16af97.md](ODF-BYTE4-0x16af97.md) |
| `0x26c1f5` | `0x1e2dd` | FUN_00dfe2dd | [T-336-0x1e2dd-FUN_00dfe2dd.md](T-336-0x1e2dd-FUN_00dfe2dd.md) |
| `0x26c210` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c21d` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c2b8` | `0x1694b7` | FUN_00f494b7 | [ODF-COLOR4-0x1694b7.md](ODF-COLOR4-0x1694b7.md) |
| `0x26c2e4` | `0x1694b7` | FUN_00f494b7 | [ODF-COLOR4-0x1694b7.md](ODF-COLOR4-0x1694b7.md) |
| `0x26c2f6` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c34a` | `0x1694b7` | FUN_00f494b7 | [ODF-COLOR4-0x1694b7.md](ODF-COLOR4-0x1694b7.md) |
| `0x26c366` | `0x3fe44` | FUN_00e1fe44 | — |
| `0x26c3b2` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c3d0` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c3f1` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c434` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c477` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c4ba` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c4fd` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c53d` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c557` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c593` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c5cf` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c614` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c65e` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c68d` | `0x33344a` | FUN_0111344a | [T-148-0x33344a-FUN_0111344a.md](T-148-0x33344a-FUN_0111344a.md) |
| `0x26c695` | `0x334225` | FUN_01114225 | [CORE-VARITEM.md](CORE-VARITEM.md) |
| `0x26c6ac` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c6db` | `0x33344a` | FUN_0111344a | [T-148-0x33344a-FUN_0111344a.md](T-148-0x33344a-FUN_0111344a.md) |
| `0x26c6e3` | `0x334225` | FUN_01114225 | [CORE-VARITEM.md](CORE-VARITEM.md) |
| `0x26c6fa` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c729` | `0x33344a` | FUN_0111344a | [T-148-0x33344a-FUN_0111344a.md](T-148-0x33344a-FUN_0111344a.md) |
| `0x26c731` | `0x334225` | FUN_01114225 | [CORE-VARITEM.md](CORE-VARITEM.md) |
| `0x26c751` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c772` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c7ae` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c7f8` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c83e` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c884` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c8ca` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c910` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c956` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26c987` | `0x1a633c` | FUN_00f8633c | [T-321-0x1a633c-FUN_00f8633c.md](T-321-0x1a633c-FUN_00f8633c.md) |
| `0x26c98c` | `0x26b6fd` | FUN_0104b6fd | [T-487-0x26b6fd-FUN_0104b6fd.md](T-487-0x26b6fd-FUN_0104b6fd.md) |
| `0x26c9ca` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x26c9de` | `0x2c1be0` | FUN_010a1be0 | [T-335-0x2c1be0-FUN_010a1be0.md](T-335-0x2c1be0-FUN_010a1be0.md) |
| `0x26c9ea` | `0x2c1ba0` | FUN_010a1ba0 | [T-546-0x2c1ba0-FUN_010a1ba0.md](T-546-0x2c1ba0-FUN_010a1ba0.md) |
| `0x26ca05` | `0x16b037` | FUN_00f4b037 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26ca16` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26ca5a` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x26ca6f` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26caa4` | `0x15f25` | FUN_00df5f25 | [T-335-0x15f25-FUN_00df5f25.md](T-335-0x15f25-FUN_00df5f25.md) |
| `0x26cac8` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x26cae0` | `0x15f25` | FUN_00df5f25 | [T-335-0x15f25-FUN_00df5f25.md](T-335-0x15f25-FUN_00df5f25.md) |
| `0x26cb08` | `0x1701d` | FUN_00df701d | [T-335-0x1701d-FUN_00df701d.md](T-335-0x1701d-FUN_00df701d.md) |
| `0x26cb20` | `0x3339d5` | FUN_011139d5 | [VARITEM-FLOAT-SET-TAIL-0x3339d5.md](VARITEM-FLOAT-SET-TAIL-0x3339d5.md) |
| `0x26cb35` | `0x3339d5` | FUN_011139d5 | [VARITEM-FLOAT-SET-TAIL-0x3339d5.md](VARITEM-FLOAT-SET-TAIL-0x3339d5.md) |
| `0x26cb71` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26cba8` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26cc0c` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26cc4f` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26cc92` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26ccd5` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26ccff` | `0x27552c` | FUN_0105552c | [T-229-0x27552c-FUN_0105552c.md](T-229-0x27552c-FUN_0105552c.md) |
| `0x26cd22` | `0x263160` | FUN_01043160 | [T-522-0x263160-FUN_01043160.md](T-522-0x263160-FUN_01043160.md) |
| `0x26cd3a` | `0x2757fc` | FUN_010557fc | [T-335-0x2757fc-FUN_010557fc.md](T-335-0x2757fc-FUN_010557fc.md) |
| `0x26ce23` | `0x2757fc` | FUN_010557fc | [T-335-0x2757fc-FUN_010557fc.md](T-335-0x2757fc-FUN_010557fc.md) |
| `0x26ce2a` | `0x1a54a` | FUN_00dfa54a | [T-639-0x1a54a-FUN_00dfa54a.md](T-639-0x1a54a-FUN_00dfa54a.md) |
| `0x26ce8f` | `0x7458d` | memset | — |
| `0x26cea9` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26cee3` | `0x15f25` | FUN_00df5f25 | [T-335-0x15f25-FUN_00df5f25.md](T-335-0x15f25-FUN_00df5f25.md) |
| `0x26cef1` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26cefe` | `0x16979a` | FUN_00f4979a | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x26cf39` | `0xedac5` | FUN_00ecdac5 | — |
| `0x26cf53` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x26cf6d` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x26cf75` | `0x26af3d` | FUN_0104af3d | [T-249-0x26af3d-FUN_0104af3d.md](T-249-0x26af3d-FUN_0104af3d.md) |
| `0x26cf84` | `0x72ea4` | free | — |
| `0x26cfe8` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x26d098` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x26d0ca` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x26d0e6` | `0x26b340` | FUN_0104b340 | — |
| `0x26d159` | `0x277ca9` | FUN_01057ca9 | — |
| `0x26d165` | `0x1a633c` | FUN_00f8633c | [T-321-0x1a633c-FUN_00f8633c.md](T-321-0x1a633c-FUN_00f8633c.md) |
| `0x26d247` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26d341` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x26d372` | `0x263b70` | FUN_01043b70 | [OBJECT-CTOR-0x11c4884-0x263b70.md](OBJECT-CTOR-0x11c4884-0x263b70.md) |
| `0x26d387` | `0x263160` | FUN_01043160 | [T-522-0x263160-FUN_01043160.md](T-522-0x263160-FUN_01043160.md) |
| `0x26d3c3` | `0x2757fc` | FUN_010557fc | [T-335-0x2757fc-FUN_010557fc.md](T-335-0x2757fc-FUN_010557fc.md) |
| `0x26d3f2` | `0x2757fc` | FUN_010557fc | [T-335-0x2757fc-FUN_010557fc.md](T-335-0x2757fc-FUN_010557fc.md) |
| `0x26d421` | `0x2757fc` | FUN_010557fc | [T-335-0x2757fc-FUN_010557fc.md](T-335-0x2757fc-FUN_010557fc.md) |
| `0x26d448` | `0x276223` | FUN_01056223 | [T-496-0x276223-FUN_01056223.md](T-496-0x276223-FUN_01056223.md) |
| `0x26d46e` | `0x276223` | FUN_01056223 | [T-496-0x276223-FUN_01056223.md](T-496-0x276223-FUN_01056223.md) |
| `0x26d497` | `0x276223` | FUN_01056223 | [T-496-0x276223-FUN_01056223.md](T-496-0x276223-FUN_01056223.md) |
| `0x26d4a2` | `0x3fabe` | FUN_00e1fabe | [T-653-0x3fabe-FUN_00e1fabe.md](T-653-0x3fabe-FUN_00e1fabe.md) |
| `0x26d50e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x26d523` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x26d571` | `0x262fd0` | FUN_01042fd0 | [T-337-0x262fd0-FUN_01042fd0.md](T-337-0x262fd0-FUN_01042fd0.md) |
| `0x26d5a8` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26d62a` | `0x262f60` | FUN_01042f60 | [T-643-0x262f60-FUN_01042f60.md](T-643-0x262f60-FUN_01042f60.md) |
| `0x26d661` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26d6ce` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x26d6de` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x26d6eb` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x26d708` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x26d939` | `0x262d60` | FUN_01042d60 | [T-337-0x262d60-FUN_01042d60.md](T-337-0x262d60-FUN_01042d60.md) |
| `0x26da2c` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26db21` | `0x1a633c` | FUN_00f8633c | [T-321-0x1a633c-FUN_00f8633c.md](T-321-0x1a633c-FUN_00f8633c.md) |
| `0x26db3b` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26deca` | `0x2626e0` | FUN_010426e0 | [T-568-0x2626e0-FUN_010426e0.md](T-568-0x2626e0-FUN_010426e0.md) |
| `0x26df74` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26dfa8` | `0x72ea4` | free | — |
| `0x26dfb4` | `0x72ea4` | free | — |
| `0x26dfc0` | `0x72ea4` | free | — |
| `0x26dfcc` | `0x72ea4` | free | — |
| `0x26dfd9` | `0x1a633c` | FUN_00f8633c | [T-321-0x1a633c-FUN_00f8633c.md](T-321-0x1a633c-FUN_00f8633c.md) |
| `0x26e000` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26e029` | `0x26ae8f` | FUN_0104ae8f | [T-295-0x26ae8f-FUN_0104ae8f.md](T-295-0x26ae8f-FUN_0104ae8f.md) |
| `0x26e064` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26e085` | `0x1a633c` | FUN_00f8633c | [T-321-0x1a633c-FUN_00f8633c.md](T-321-0x1a633c-FUN_00f8633c.md) |
| `0x26e0ac` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26e0d5` | `0x26abbf` | FUN_0104abbf | [T-295-0x26abbf-FUN_0104abbf.md](T-295-0x26abbf-FUN_0104abbf.md) |
| `0x26e110` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26e131` | `0x1a633c` | FUN_00f8633c | [T-321-0x1a633c-FUN_00f8633c.md](T-321-0x1a633c-FUN_00f8633c.md) |
| `0x26e158` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26e185` | `0x26aa35` | FUN_0104aa35 | [T-295-0x26aa35-FUN_0104aa35.md](T-295-0x26aa35-FUN_0104aa35.md) |
| `0x26e1c0` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26e1e0` | `0x26b340` | FUN_0104b340 | — |
| `0x26e250` | `0x1a633c` | FUN_00f8633c | [T-321-0x1a633c-FUN_00f8633c.md](T-321-0x1a633c-FUN_00f8633c.md) |
| `0x26e31c` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26e409` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x26e436` | `0x263b70` | FUN_01043b70 | [OBJECT-CTOR-0x11c4884-0x263b70.md](OBJECT-CTOR-0x11c4884-0x263b70.md) |
| `0x26e44b` | `0x263160` | FUN_01043160 | [T-522-0x263160-FUN_01043160.md](T-522-0x263160-FUN_01043160.md) |
| `0x26e482` | `0x2757fc` | FUN_010557fc | [T-335-0x2757fc-FUN_010557fc.md](T-335-0x2757fc-FUN_010557fc.md) |
| `0x26e4ac` | `0x2757fc` | FUN_010557fc | [T-335-0x2757fc-FUN_010557fc.md](T-335-0x2757fc-FUN_010557fc.md) |
| `0x26e4d7` | `0x2757fc` | FUN_010557fc | [T-335-0x2757fc-FUN_010557fc.md](T-335-0x2757fc-FUN_010557fc.md) |
| `0x26e4fe` | `0x276223` | FUN_01056223 | [T-496-0x276223-FUN_01056223.md](T-496-0x276223-FUN_01056223.md) |
| `0x26e524` | `0x276223` | FUN_01056223 | [T-496-0x276223-FUN_01056223.md](T-496-0x276223-FUN_01056223.md) |
| `0x26e54d` | `0x276223` | FUN_01056223 | [T-496-0x276223-FUN_01056223.md](T-496-0x276223-FUN_01056223.md) |
| `0x26e554` | `0x3fabe` | FUN_00e1fabe | [T-653-0x3fabe-FUN_00e1fabe.md](T-653-0x3fabe-FUN_00e1fabe.md) |
| `0x26e574` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26e5d4` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x26e60f` | `0x1a633c` | FUN_00f8633c | [T-321-0x1a633c-FUN_00f8633c.md](T-321-0x1a633c-FUN_00f8633c.md) |
| `0x26e631` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26e6ba` | `0x270002` | FUN_01050002 | [T-173-0x270002-FUN_01050002.md](T-173-0x270002-FUN_01050002.md) |
| `0x26e70a` | `0x1a5cc6` | FUN_00f85cc6 | [T-321-0x1a5cc6-FUN_00f85cc6.md](T-321-0x1a5cc6-FUN_00f85cc6.md) |
| `0x26e743` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x26e74f` | `0x277ca9` | FUN_01057ca9 | — |
| `0x26e78b` | `0x26abbf` | FUN_0104abbf | [T-295-0x26abbf-FUN_0104abbf.md](T-295-0x26abbf-FUN_0104abbf.md) |
| `0x26e7e5` | `0x26ae8f` | FUN_0104ae8f | [T-295-0x26ae8f-FUN_0104ae8f.md](T-295-0x26ae8f-FUN_0104ae8f.md) |
| `0x26e890` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x26e89c` | `0xfaa99` | FUN_00edaa99 | [T-305-0xfaa99-FUN_00edaa99.md](T-305-0xfaa99-FUN_00edaa99.md) |
| `0x26e912` | `0x2700dc` | FUN_010500dc | [T-335-0x2700dc-FUN_010500dc.md](T-335-0x2700dc-FUN_010500dc.md) |
| `0x26e92f` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\terrain\terrain.cpp` at `0x11c4cb8`
- `Sun Apr 28 19:52:33 2019` at `0x11c4d38`
- `Alpha%d` at `0x11c4db4`
- `localfog_volumetexture.dds` at `0x11c4dec`
- `Terrain Init Shaders` at `0x11c4e08`
- `ColorErrorLimit%d` at `0x11c4e20`
- `HeightErrorLimit%d` at `0x11c4e34`
- `.TER` at `0x11c4e48`
- `MusicTrack%d` at `0x11c4e50`
- `WARNING: TERRAIN SIZE Z NOT A MULTIPLE OF 32 (%d .. %d)` at `0x11c4e60`
- `WARNING: TERRAIN SIZE X NOT A MULTIPLE OF 32 (%d .. %d)` at `0x11c4e98`
- `Unsupported version %d in terrain "%s"` at `0x11c4ed0`
- `LoadTerrain` at `0x11c4ef8`
- `ComputeLayer` at `0x11c4f04`
- `UpsampleTerrain` at `0x11c4f14`
- `ComputeBuildType` at `0x11c4f24`
- `ComputeCellType` at `0x11c4f38`
- `.HGT` at `0x11c4f48`
- `InitTerrain` at `0x11c4f50`
- `Terrain Loaded.  World is from %.0fx%.0f meters, starting at (%.0f,%.0f)` at `0x11c4f60`
- `OldTerrain` at `0x11c4fac`

### waterlayer.cpp

#### `0x277ca9` — load_water_layer (2,048 bytes)

Inventory name `FUN_01057ca9`; body SHA-256 `30a52194f00e3058532458be838cfaaf9e6eb489371669eaee42f9c959053907`;
516 decoded instructions over 2,048 bytes;
30 direct and 4 indirect call sites.

Direct callers: `0x26d159` (inside `0x26bf7a`), `0x26e74f` (inside `0x26bf7a`).

Loads one water layer. The magic `0x52544157` is `WATR` in little-endian order, checked against the
`.WAT` file, and the per-layer keys are `waterlayer%d`, `WaterTexture%d`, `BumpTexture%d`,
`WaterDiffuse%d`, `BumpDiffuse%d` and `Animate`; the class literal is `Water`.
Dimensions are checked against the terrain: a mismatch prints
`Water file dimensions don't match terrain dimensions` and the load stops. The frame is 420 bytes
(`0x1a4`) with the cookie `0x123c034`, and `0x3f800000` (1.0) with `0x3e99999a` (0.3) are its only
non-integer constants.
The body does not end in `ret`: its last instruction is `call 0x110f7af`, a tail call whose epilogue
belongs to the callee. Both recorded call sites are inside `0x26bf7a`, the terrain loader.

Final instruction `call 0x110f7af` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x277d13` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x277ddd` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |
| `0x277dea` | `0x2da450` | FUN_010ba450 | [T-170-0x2da450-FUN_010ba450.md](T-170-0x2da450-FUN_010ba450.md) |
| `0x277df6` | `0x2da1c0` | FUN_010ba1c0 | [T-170-0x2da1c0-FUN_010ba1c0.md](T-170-0x2da1c0-FUN_010ba1c0.md) |
| `0x277e19` | `0x3fe83` | FUN_00e1fe83 | [T-512-0x3fe83-FUN_00e1fe83.md](T-512-0x3fe83-FUN_00e1fe83.md) |
| `0x277ec9` | `0x278cc5` | FUN_01058cc5 | [T-277-0x278cc5-FUN_01058cc5.md](T-277-0x278cc5-FUN_01058cc5.md) |
| `0x277eff` | `0x278cc5` | FUN_01058cc5 | [T-277-0x278cc5-FUN_01058cc5.md](T-277-0x278cc5-FUN_01058cc5.md) |
| `0x277f66` | `0x278cc5` | FUN_01058cc5 | [T-277-0x278cc5-FUN_01058cc5.md](T-277-0x278cc5-FUN_01058cc5.md) |
| `0x277f96` | `0x278cc5` | FUN_01058cc5 | [T-277-0x278cc5-FUN_01058cc5.md](T-277-0x278cc5-FUN_01058cc5.md) |
| `0x277fee` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |
| `0x277ffb` | `0x2da450` | FUN_010ba450 | [T-170-0x2da450-FUN_010ba450.md](T-170-0x2da450-FUN_010ba450.md) |
| `0x278007` | `0x2da1c0` | FUN_010ba1c0 | [T-170-0x2da1c0-FUN_010ba1c0.md](T-170-0x2da1c0-FUN_010ba1c0.md) |
| `0x27802a` | `0x3fe83` | FUN_00e1fe83 | [T-512-0x3fe83-FUN_00e1fe83.md](T-512-0x3fe83-FUN_00e1fe83.md) |
| `0x278104` | `0x278cc5` | FUN_01058cc5 | [T-277-0x278cc5-FUN_01058cc5.md](T-277-0x278cc5-FUN_01058cc5.md) |
| `0x27813a` | `0x278cc5` | FUN_01058cc5 | [T-277-0x278cc5-FUN_01058cc5.md](T-277-0x278cc5-FUN_01058cc5.md) |
| `0x2781ca` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2781ea` | `0x108e5` | FUN_00df08e5 | [T-335-0x108e5-FUN_00df08e5.md](T-335-0x108e5-FUN_00df08e5.md) |
| `0x2781f8` | `0x278cc5` | FUN_01058cc5 | [T-277-0x278cc5-FUN_01058cc5.md](T-277-0x278cc5-FUN_01058cc5.md) |
| `0x278207` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x278227` | `0x108e5` | FUN_00df08e5 | [T-335-0x108e5-FUN_00df08e5.md](T-335-0x108e5-FUN_00df08e5.md) |
| `0x278234` | `0x278cc5` | FUN_01058cc5 | [T-277-0x278cc5-FUN_01058cc5.md](T-277-0x278cc5-FUN_01058cc5.md) |
| `0x27824d` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x27826f` | `0x108a4` | FUN_00df08a4 | [T-335-0x108a4-FUN_00df08a4.md](T-335-0x108a4-FUN_00df08a4.md) |
| `0x27828b` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2782ad` | `0x108a4` | FUN_00df08a4 | [T-335-0x108a4-FUN_00df08a4.md](T-335-0x108a4-FUN_00df08a4.md) |
| `0x27837a` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x278396` | `0x109ab` | FUN_00df09ab | [T-335-0x109ab-FUN_00df09ab.md](T-335-0x109ab-FUN_00df09ab.md) |
| `0x278471` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x278497` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2784a4` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `waterlayer%d` at `0x11c5a10`
- `e:\bigboat\bz2\source\terrain\waterlayer.cpp` at `0x11c5a20`
- `.WAT` at `0x11c5a50`
- `WaterTexture%d` at `0x11c5a58`
- `Water file dimensions don't match terrain dimensions` at `0x11c5a68`
- `BumpTexture%d` at `0x11c5aa0`
- `Water` at `0x11c5ab0`
- `BumpDiffuse%d` at `0x11c5ab8`
- `WaterDiffuse%d` at `0x11c5ac8`
- `Animate` at `0x11c5ad8`

## Limits

- Module binding is a lower bound: terrain code whose bytes never name a `terrain` __FILE__ string is outside this scope.
- The module closes here at ten procedures; the readings name what each body's literals and calls support, not a recovered C++ API.
- The hashed parameter keys in `0x26b340` and `0x26bf7a` are not decoded to names, and the shared key `0x362fa3aa` is reported as a measured coincidence of two bodies.
- No body was executed; the load order, failure recovery and render state are static readings.
- The terrain loader's own callees (`0x16979a`, `0x1694b7`, `0x16af97`) are not contracted here.

<!-- procedure-contracts:0x2615f0 0x263910 0x264ea0 0x265e80 0x26662d 0x2679ef 0x26b340 0x26bedf 0x26bf7a 0x277ca9 -->
