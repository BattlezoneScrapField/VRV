# fun3d/engineflame.cpp contracts: the flame setup and the shared index-buffer release

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **2 / 2,525 bytes** of
them bound to `engineflame.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| engineflame.cpp | 2 | 2,525 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x16bbad4` | 2 | `0x226d9e`, `0x22716a` |

## Contracts

### engineflame.cpp

#### `0x226d9e` — flame_release (894 bytes)

Inventory name `FUN_01006d9e`; body SHA-256 `2abe6f15e4c2f70e4de7b2e1d5e79cbf3839dba60771918e3a9f37255661bc0d`;
298 decoded instructions over 894 bytes;
23 direct and 0 indirect call sites.

Direct callers: `0x2263b0` (inside `0x226368`), `0x227656` (inside `0x22716a`).

The `EngineFlame` release path (`0x1196898`): it reports `Could not create shared indexbuffer
for EngineFlame :(` (`0x11bf034`) when the shared buffer cannot be rebuilt for the flame.
It clears the vector at `[ecx + 0x30]` through `0xe1a883`, releases the two Core buffers with
`0x10ad170` and `0x10ad1e0`, and drops the index buffer through `0x10ad270`.
The comparisons use the global `0x16bbad4` and the field `0x14`; three log calls carry the
diagnostics, and `0xe52e9b`/`0xe52ea4` pair an allocation with its `free`.
Two call sites are recorded, `0x226368` and `0x22716a`, and it returns with `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x226da5` | `0x73a29` | __EH_prolog3_GS | — |
| `0x226dba` | `0x3a883` | FUN_00e1a883 | [T-537-0x3a883-FUN_00e1a883.md](T-537-0x3a883-FUN_00e1a883.md) |
| `0x226dcc` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x226de6` | `0x3b025` | FUN_00e1b025 | [T-337-0x3b025-FUN_00e1b025.md](T-337-0x3b025-FUN_00e1b025.md) |
| `0x226df5` | `0x3b045` | FUN_00e1b045 | [T-330-0x3b045-FUN_00e1b045.md](T-330-0x3b045-FUN_00e1b045.md) |
| `0x226dff` | `0x3a883` | FUN_00e1a883 | [T-537-0x3a883-FUN_00e1a883.md](T-537-0x3a883-FUN_00e1a883.md) |
| `0x226e1b` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x226e28` | `0x2cd170` | FUN_010ad170 | [T-175-0x2cd170-FUN_010ad170.md](T-175-0x2cd170-FUN_010ad170.md) |
| `0x226e66` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x226e78` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x226e9f` | `0x2cd1e0` | FUN_010ad1e0 | [T-175-0x2cd1e0-FUN_010ad1e0.md](T-175-0x2cd1e0-FUN_010ad1e0.md) |
| `0x226eb8` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x226ee3` | `0x2cd1e0` | FUN_010ad1e0 | [T-175-0x2cd1e0-FUN_010ad1e0.md](T-175-0x2cd1e0-FUN_010ad1e0.md) |
| `0x226f3b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x226f4c` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x226fe2` | `0x2cd270` | FUN_010ad270 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x227025` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x227033` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2270b9` | `0x2cd270` | FUN_010ad270 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x2270fc` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x22710a` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x227110` | `0x72ea4` | free | — |
| `0x227116` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `EngineFlame` at `0x1196898`
- `e:\bigboat\bz2\source\fun3d\engineflame.cpp` at `0x11befa0`
- `Sun Apr 28 20:43:06 2019` at `0x11bf018`
- `Could not create shared indexbuffer for EngineFlame :(` at `0x11bf034`

#### `0x22716a` — flame_setup (1,631 bytes)

Inventory name `FUN_0100716a`; body SHA-256 `49d22e968d3892d0330e701f45b0fa267afd79104d55002235b49cb6f1246d01`;
530 decoded instructions over 1,631 bytes;
34 direct and 1 indirect call sites.

Direct callers: `0x14ac5e` (inside `0x14ab43`).

The flame setup: it validates the mesh and refuses one without a material as `Asset Error: Mesh
%s used as engine flame, but doesn't have a material` (`0x11befd0`).
It allocates a `0xb0` frame, fills six descriptor slots through `0xe1a712`, `0xe1a78d` and
`0xe1ad15` (three calls each), and builds the flame object through `0x10a2310`, `0x1061ec5` and
the release body `0x226d9e`.
Its tables are `0x11fd0a0`, `0x11fdf40`, `0x11fd1f0`, `0x11fd1a4`, `0x11fd15c` and `0x11fd14c`,
with the global `0x16bbad4` and the import at `0x113318c`.
One caller is recorded, inside `0x14ab43`, and it returns `ret 0xc`.

Final instruction `call 0xdeae90` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x227174` | `0x73a29` | __EH_prolog3_GS | — |
| `0x227199` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x2271a6` | `0x281ec5` | FUN_01061ec5 | [T-225-0x281ec5-FUN_01061ec5.md](T-225-0x281ec5-FUN_01061ec5.md) |
| `0x2271fc` | `0x3a96e` | FUN_00e1a96e | [T-601-0x3a96e-FUN_00e1a96e.md](T-601-0x3a96e-FUN_00e1a96e.md) |
| `0x227237` | `0x3a91a` | FUN_00e1a91a | [T-331-0x3a91a-FUN_00e1a91a.md](T-331-0x3a91a-FUN_00e1a91a.md) |
| `0x227308` | `0x1a5b1` | FUN_00dfa5b1 | [T-336-0x1a5b1-FUN_00dfa5b1.md](T-336-0x1a5b1-FUN_00dfa5b1.md) |
| `0x227325` | `0x3ad75` | FUN_00e1ad75 | [T-331-0x3ad75-FUN_00e1ad75.md](T-331-0x3ad75-FUN_00e1ad75.md) |
| `0x227357` | `0xcb8c` | FUN_00decb8c | [T-237-0xcb8c-FUN_00decb8c.md](T-237-0xcb8c-FUN_00decb8c.md) |
| `0x22737c` | `0xb4bb` | FUN_00deb4bb | [T-209-0xb4bb-FUN_00deb4bb.md](T-209-0xb4bb-FUN_00deb4bb.md) |
| `0x22740e` | `0x3a712` | FUN_00e1a712 | [T-332-0x3a712-FUN_00e1a712.md](T-332-0x3a712-FUN_00e1a712.md) |
| `0x227425` | `0x3a78d` | FUN_00e1a78d | [T-257-0x3a78d-FUN_00e1a78d.md](T-257-0x3a78d-FUN_00e1a78d.md) |
| `0x22743b` | `0x3ad15` | FUN_00e1ad15 | [T-332-0x3ad15-FUN_00e1ad15.md](T-332-0x3ad15-FUN_00e1ad15.md) |
| `0x22745c` | `0x3a712` | FUN_00e1a712 | [T-332-0x3a712-FUN_00e1a712.md](T-332-0x3a712-FUN_00e1a712.md) |
| `0x227473` | `0x3a78d` | FUN_00e1a78d | [T-257-0x3a78d-FUN_00e1a78d.md](T-257-0x3a78d-FUN_00e1a78d.md) |
| `0x227489` | `0x3ad15` | FUN_00e1ad15 | [T-332-0x3ad15-FUN_00e1ad15.md](T-332-0x3ad15-FUN_00e1ad15.md) |
| `0x2274aa` | `0x3a712` | FUN_00e1a712 | [T-332-0x3a712-FUN_00e1a712.md](T-332-0x3a712-FUN_00e1a712.md) |
| `0x2274c1` | `0x3a78d` | FUN_00e1a78d | [T-257-0x3a78d-FUN_00e1a78d.md](T-257-0x3a78d-FUN_00e1a78d.md) |
| `0x2274d7` | `0x3ad15` | FUN_00e1ad15 | [T-332-0x3ad15-FUN_00e1ad15.md](T-332-0x3ad15-FUN_00e1ad15.md) |
| `0x227510` | `0x3a823` | FUN_00e1a823 | [T-331-0x3a823-FUN_00e1a823.md](T-331-0x3a823-FUN_00e1a823.md) |
| `0x227557` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x2275e0` | `0x3a883` | FUN_00e1a883 | [T-537-0x3a883-FUN_00e1a883.md](T-537-0x3a883-FUN_00e1a883.md) |
| `0x2275f2` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x22761a` | `0x3b025` | FUN_00e1b025 | [T-337-0x3b025-FUN_00e1b025.md](T-337-0x3b025-FUN_00e1b025.md) |
| `0x22762c` | `0x3b045` | FUN_00e1b045 | [T-330-0x3b045-FUN_00e1b045.md](T-330-0x3b045-FUN_00e1b045.md) |
| `0x227639` | `0x3a883` | FUN_00e1a883 | [T-537-0x3a883-FUN_00e1a883.md](T-537-0x3a883-FUN_00e1a883.md) |
| `0x227656` | `0x226d9e` | FUN_01006d9e | — |
| `0x2276b3` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x227765` | `0xb26e` | FUN_00deb26e | [CONTAINER-SIZED-DEALLOCATE-0xb26e.md](CONTAINER-SIZED-DEALLOCATE-0xb26e.md) |
| `0x22777a` | `0x170d8` | FUN_00df70d8 | [T-337-0x170d8-FUN_00df70d8.md](T-337-0x170d8-FUN_00df70d8.md) |
| `0x227790` | `0xb26e` | FUN_00deb26e | [CONTAINER-SIZED-DEALLOCATE-0xb26e.md](CONTAINER-SIZED-DEALLOCATE-0xb26e.md) |
| `0x2277ae` | `0xb26e` | FUN_00deb26e | [CONTAINER-SIZED-DEALLOCATE-0xb26e.md](CONTAINER-SIZED-DEALLOCATE-0xb26e.md) |
| `0x2277b7` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |
| `0x2277bf` | `0xae90` | FUN_00deae90 | [T-237-0xae90-FUN_00deae90.md](T-237-0xae90-FUN_00deae90.md) |
| `0x2277c4` | `0xae90` | FUN_00deae90 | [T-237-0xae90-FUN_00deae90.md](T-237-0xae90-FUN_00deae90.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\engineflame.cpp` at `0x11befa0`
- `Asset Error: Mesh %s used as engine flame, but doesn't have a material` at `0x11befd0`
- `Sun Apr 28 20:43:06 2019` at `0x11bf018`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The two bodies are read as a setup/release pair from their shared object field `0x30`, not from a declaration.
- The descriptor slots are filled through helper calls; their contents are not decoded.
- No body was executed; the material refusal is a static reading.

<!-- procedure-contracts:0x226d9e 0x22716a -->
