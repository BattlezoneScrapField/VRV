# fun3d/sphererenderclass.cpp contracts: sphere mesh limits and the shared index buffer

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **1 / 2,175 bytes** of
them bound to `sphererenderclass.cpp`, so that file is fully covered while the module does not close here:
`7` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| sphererenderclass.cpp | 1 | 2,175 |

## Contracts

### sphererenderclass.cpp

#### `0x230720` — build_sphere_mesh (2,175 bytes)

Inventory name `FUN_01010720`; body SHA-256 `55740c736a803fb3bed2da22710de7bb0b6ea30cb79676632832ad379f643a4c`;
522 decoded instructions over 2,175 bytes;
27 direct and 1 indirect call sites.

Direct callers: `0x6481`, `0x230680`.

The sphere mesh body: it builds `SphereRenderClass` (`0x1192a2c`) geometry and refuses oversize
meshes with `SphereRenderClass out of verts (%d > %d)` (`0x11bfa50`) and `SphereRenderClass out
of indices (%d > %d)` (`0x11bfa24`).
A failed shared buffer is reported as `Could not create shared indexbuffer for SphereRenderClass
:(` (`0x11bf9b0`); the buffers are built with `0x10ad170`, `0x10ad1e0` and `0x10ad270`, and
vertices are pushed through `0xf4b0a5` six times.
It allocates a variable frame with `__alloca_probe` (`0xe54530`), keeps its state at `0x5b4`
through `0x5cc`, and reads the tables `0x11fd100`, `0x11fd27c`, `0x11fd47c`, `0x11fd1d4`,
`0x11fd554` and `0x11337dc`.
The globals it touches are `0x126b05d`, `0x12f8c90` through `0x12f8cac` and `0x117e9d0`/
`0x117e9dc`; four log pairs carry the four messages, two call sites are recorded (`0x6481` and
`0x230680`), and it returns `ret 8`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x230736` | `0x74530` | __alloca_probe | — |
| `0x230776` | `0x22c67f` | FUN_0100c67f | [T-171-0x22c67f-FUN_0100c67f.md](T-171-0x22c67f-FUN_0100c67f.md) |
| `0x2307a5` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2307d3` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2307f9` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x23081f` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x23084b` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x23087d` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2308b3` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x23096f` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x23097b` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2309a8` | `0x2cd1e0` | FUN_010ad1e0 | [T-175-0x2cd1e0-FUN_010ad1e0.md](T-175-0x2cd1e0-FUN_010ad1e0.md) |
| `0x2309f2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2309fe` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x230aee` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x230b03` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x230b94` | `0x3372a0` | FUN_011172a0 | [T-465-0x3372a0-FUN_011172a0.md](T-465-0x3372a0-FUN_011172a0.md) |
| `0x230ba9` | `0x33727f` | FUN_0111727f | [T-335-0x33727f-FUN_0111727f.md](T-335-0x33727f-FUN_0111727f.md) |
| `0x230e79` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x230e88` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x230ed7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x230ee9` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x230f20` | `0x2cd270` | FUN_010ad270 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x230f65` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x230f73` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x230f7c` | `0x2301f2` | FUN_010101f2 | — |
| `0x230f96` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `SphereRenderClass` at `0x1192a2c`
- `Could not create shared indexbuffer for SphereRenderClass :(` at `0x11bf9b0`
- `e:\bigboat\bz2\source\fun3d\sphererenderclass.cpp` at `0x11bf9f0`
- `SphereRenderClass out of indices (%d > %d)` at `0x11bfa24`
- `SphereRenderClass out of verts (%d > %d)` at `0x11bfa50`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- Both limits are literal caps; the allocation they guard is sized elsewhere.
- The state block and tables are measured; the geometry they describe is not decoded.
- No body was executed; the tessellation order is a static reading.

<!-- procedure-contracts:0x230720 -->
