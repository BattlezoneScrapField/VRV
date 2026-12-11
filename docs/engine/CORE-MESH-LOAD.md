# Mesh loading: the `.msha` probe, the `MeshRoot` entry and the named `.msh` loader

This page contracts three load entries of `graphics/meshload.cpp`:
**3 procedures / 1,611 bytes**, leaving the
file at `5/5` bound procedures cited.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

The cluster is one load path: a `0x178`-byte handle is cleared, initialised and opened, the `.msha`
companion is probed beside a name, the `MeshRoot 1.0` entry resolves its chunk and builds the object,
and the named loader formats `%s_%.2f.msh` or `%s.msh` from a LOD float before the same key lookup.
Each body's own failure line is quoted; the chunk payload stays open.

Core module after this page: `305/321` bound procedures cited, 16 still uncited.

## Contracts

## `0x2fc360` — probe_msha_sibling (422 bytes)

Inventory name `FUN_010dc360`; body SHA-256 `147c8c382cdd100d7ff8403010977933f06d26f92032fcb6477ec784284db305`;
114 decoded instructions over 422 bytes.

Direct callers: `0x2eb1df`.

The `.msha` companion probe. It passes a `0x208` buffer and that size to the thunk at `0x1133720`,
composes a base path from `0x11bd3c4`, copies the caller's name into a `0x104` buffer, passes that
copy and `0x2e` to the thunk at `0x11335f0`, writes a zero byte at the returned pointer and appends
the literal `.msha` to the copy.
It zeroes a `0x178`-byte handle with `0xe5458d` (memset), initialises it through `0xe7c536` and
passes the handle and two zero arguments to `0xe7c5e1`.
A failed open writes the source path `e:igboatz2\source\core\graphics\meshload.cpp` and line
`0x122` into the shared assert record rooted at `0xb642054`, reports through `0x32d6a8`, releases the
handle with `0xe7c599` and returns false; a successful open releases the same handle and returns true,
so the returned byte states that the companion opened, not what it holds.

| measured | value |
|---|---|
| cookie | `0x72e4c` |
| clear | `0x7458d` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `.msha` at `0x11d2584`
- `e:\bigboat\bz2\source\core\graphics\meshload.cpp` at `0x11d258c`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2fc3be` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x2fc3ca` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x2fc43a` | `0x7458d` | memset | — |
| `0x2fc448` | `0x9c536` | FUN_00e7c536 | [T-264-0x9c536-FUN_00e7c536.md](T-264-0x9c536-FUN_00e7c536.md) |
| `0x2fc465` | `0x9c5e1` | FUN_00e7c5e1 | [T-324-0x9c5e1-FUN_00e7c5e1.md](T-324-0x9c5e1-FUN_00e7c5e1.md) |
| `0x2fc4a9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2fc4c2` | `0x9c599` | FUN_00e7c599 | [T-336-0x9c599-FUN_00e7c599.md](T-336-0x9c599-FUN_00e7c599.md) |
| `0x2fc4df` | `0x9c599` | FUN_00e7c599 | [T-336-0x9c599-FUN_00e7c599.md](T-336-0x9c599-FUN_00e7c599.md) |
| `0x2fc4fd` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

## `0x2fc510` — load_meshroot (497 bytes)

Inventory name `FUN_010dc510`; body SHA-256 `5f49dad105d5172dacd776e66389bf8d04c0bc1592f9f4f61ccd38e2beecd766`;
137 decoded instructions over 497 bytes.

Direct callers: `0x2eaf30`.

The `MeshRoot 1.0` entry. It passes the caller's path and three zeroed locals at `-0x2a8`, `-0x3b0`
and `-0x4b8` to `0x110eccf`, zeroes a `0x178`-byte handle with `0xe5458d` (memset), initialises it
through `0xe7c536` and passes the handle and mode 2 to `0xe7c5e1`.
A failed open writes the source path `e:igboatz2\source\core\graphics\meshload.cpp` and line
`0x17e` into the assert record and reports through `0x32d6a8`.
The body walks the literal `MeshRoot 1.0` one byte at a time through the 256-entry table at `0x11821c0`,
shifting a running dword and xoring a table word per byte, then inverts the result with `not edx` and
passes that key to `0xe7c886`; on a hit it calls `0xe7cbf7` and stores the result in its locals.
It then allocates `0x5a0` bytes through `0x110c613`, clears them with `0xe5458d`, calls `0x10cf0f0` on
the cleared object and passes the local at `-0x28` to `0x10dad50` before handing the caller's second
argument to `0x10b73c0`; the handle is released through `0xe7c9b7`, `0xe7c7cd` and `0xe7c599`.
The value returned is the object the allocation produced, or zero when the key is missing.

| measured | value |
|---|---|
| cookie | `0x72e4c` |
| clear | `0x7458d` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `MeshRoot 1.0` at `0x11d2574`
- `e:\bigboat\bz2\source\core\graphics\meshload.cpp` at `0x11d258c`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2fc575` | `0x32eccf` | FUN_0110eccf | [T-181-0x32eccf-FUN_0110eccf.md](T-181-0x32eccf-FUN_0110eccf.md) |
| `0x2fc58a` | `0x7458d` | memset | — |
| `0x2fc598` | `0x9c536` | FUN_00e7c536 | [T-264-0x9c536-FUN_00e7c536.md](T-264-0x9c536-FUN_00e7c536.md) |
| `0x2fc5aa` | `0x9c5e1` | FUN_00e7c5e1 | [T-324-0x9c5e1-FUN_00e7c5e1.md](T-324-0x9c5e1-FUN_00e7c5e1.md) |
| `0x2fc5ee` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2fc643` | `0x9c886` | FUN_00e7c886 | [T-324-0x9c886-FUN_00e7c886.md](T-324-0x9c886-FUN_00e7c886.md) |
| `0x2fc659` | `0x9cbf7` | FUN_00e7cbf7 | — |
| `0x2fc678` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2fc695` | `0x7458d` | memset | — |
| `0x2fc69f` | `0x2ef0f0` | FUN_010cf0f0 | [T-324-0x2ef0f0-FUN_010cf0f0.md](T-324-0x2ef0f0-FUN_010cf0f0.md) |
| `0x2fc6b4` | `0x2fad50` | FUN_010dad50 | [CORE-MESH-GOD.md](CORE-MESH-GOD.md) |
| `0x2fc6bd` | `0x2d73c0` | FUN_010b73c0 | [T-508-0x2d73c0-FUN_010b73c0.md](T-508-0x2d73c0-FUN_010b73c0.md) |
| `0x2fc6c8` | `0x9c9b7` | FUN_00e7c9b7 | [T-336-0x9c9b7-FUN_00e7c9b7.md](T-336-0x9c9b7-FUN_00e7c9b7.md) |
| `0x2fc6d3` | `0x9c7cd` | FUN_00e7c7cd | [T-324-0x9c7cd-FUN_00e7c7cd.md](T-324-0x9c7cd-FUN_00e7c7cd.md) |
| `0x2fc6de` | `0x9c599` | FUN_00e7c599 | [T-336-0x9c599-FUN_00e7c599.md](T-336-0x9c599-FUN_00e7c599.md) |
| `0x2fc6f8` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

## `0x2fc710` — load_named_msh (692 bytes)

Inventory name `FUN_010dc710`; body SHA-256 `e3000285f920bb8b7c71acdc57f3c7b6f15dbcd1161766841b3673127c10351c`;
183 decoded instructions over 692 bytes.

Direct callers: `0x1f1aff`, `0x1f24cb`, `0x1f2591`, `0x2eb09f`.

The named `.msh` loader. A byte gate at `0x13dc3e4` short-circuits the body, so the caller sees false
while that switch is set; otherwise it passes a `0x208` buffer and that size to the thunk at
`0x1133720`, copies the name into a `0x104` buffer, passes that copy and `0x2e` to the thunk at
`0x11335f0` and writes a zero byte at the returned pointer.
It loads the float at `+0x324` and compares it with `0x11fd27c`; when the two differ the file name is
formatted with the literal `%s_%.2f.msh`, otherwise with `%s.msh`, both through `0xdeac68`.
A failed open writes the source path `e:igboatz2\source\core\graphics\meshload.cpp` and line
`0xdf` into the assert record and reports through `0x32d6a8`, then returns false.
A successful open walks the literal `MeshRoot 1.0` through the table at `0x11821c0`, passes the inverted
key to `0xe7c886`, stores the handle pointer at `-0x840`, zeroes the dword at `-0x84c` and passes
`-0x84c` to `0x10db460` before releasing the handle through `0xe7c7cd` and `0xe7c599` and returning true.

| measured | value |
|---|---|
| cookie | `0x72e4c` |
| clear | `0x7458d` |
| log | `0x32d6a8` |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `%s_%.2f.msh` at `0x11d0ce8`
- `%s.msh` at `0x11d0d60`
- `MeshRoot 1.0` at `0x11d2574`
- `e:\bigboat\bz2\source\core\graphics\meshload.cpp` at `0x11d258c`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2fc77e` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x2fc78a` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x2fc808` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |
| `0x2fc81f` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |
| `0x2fc835` | `0x7458d` | memset | — |
| `0x2fc843` | `0x9c536` | FUN_00e7c536 | [T-264-0x9c536-FUN_00e7c536.md](T-264-0x9c536-FUN_00e7c536.md) |
| `0x2fc860` | `0x9c5e1` | FUN_00e7c5e1 | [T-324-0x9c5e1-FUN_00e7c5e1.md](T-324-0x9c5e1-FUN_00e7c5e1.md) |
| `0x2fc8a4` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2fc8bd` | `0x9c599` | FUN_00e7c599 | [T-336-0x9c599-FUN_00e7c599.md](T-336-0x9c599-FUN_00e7c599.md) |
| `0x2fc911` | `0x9c886` | FUN_00e7c886 | [T-324-0x9c886-FUN_00e7c886.md](T-324-0x9c886-FUN_00e7c886.md) |
| `0x2fc944` | `0x2fb460` | FUN_010db460 | [MESHROOT-WRITE-0x2fb460.md](MESHROOT-WRITE-0x2fb460.md) |
| `0x2fc94f` | `0x9c9b7` | FUN_00e7c9b7 | [T-336-0x9c9b7-FUN_00e7c9b7.md](T-336-0x9c9b7-FUN_00e7c9b7.md) |
| `0x2fc95a` | `0x9c7cd` | FUN_00e7c7cd | [T-324-0x9c7cd-FUN_00e7c7cd.md](T-324-0x9c7cd-FUN_00e7c7cd.md) |
| `0x2fc973` | `0x9c599` | FUN_00e7c599 | [T-336-0x9c599-FUN_00e7c599.md](T-336-0x9c599-FUN_00e7c599.md) |
| `0x2fc982` | `0x9c7cd` | FUN_00e7c7cd | [T-324-0x9c7cd-FUN_00e7c7cd.md](T-324-0x9c7cd-FUN_00e7c7cd.md) |
| `0x2fc99b` | `0x9c599` | FUN_00e7c599 | [T-336-0x9c599-FUN_00e7c599.md](T-336-0x9c599-FUN_00e7c599.md) |
| `0x2fc9b9` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

## Limits

- The three entries contract the file-level load path; the chunk payload behind `MeshRoot 1.0` is not decoded.
- `0xdeaf2c` and `0xdeac68` are recorded as call targets only; their formatting behaviour is not contracted.
- The two GOD readers of the same file (`0x2fa5d0`, `0x2fad50`) are contracted by `CORE-MESH-GOD.md`, not here.
- The `0x13dc3e4` switch is read as a byte gate; which subsystem sets it is not established.

<!-- procedure-contracts:0x2fc360 0x2fc510 0x2fc710 -->
