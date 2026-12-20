# fun3d/dummy.cpp contracts: the Nozzle_Beam ring, the mesh caps and three class wrappers

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **5 / 4,922 bytes** of
them bound to `dummy.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| dummy.cpp | 5 | 4,922 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x12a23b0` | 3 | `0x149c9d`, `0x14a040`, `0x14a466` |
| `0x11fd1d4` | 2 | `0x1b088`, `0x1bc5c` |
| `0x123c034` | 2 | `0x1b088`, `0x1bc5c` |

## Contracts

### dummy.cpp

#### `0x1b088` — get_ring (3,028 bytes)

Inventory name `FUN_00dfb088`; body SHA-256 `5f189cca27b7a749a265d2ecaf45f2c133220eaf5f35d7d7aa7494253d541c90`;
632 decoded instructions over 3,028 bytes;
35 direct and 1 indirect call sites.

Direct callers: `0x1be04` (inside `0x1bc5c`).

The `Nozzle_Beam::Get_Ring` accessor: it returns a bounded ring of beam items and refuses an
oversized request with `Nozzle_Beam::Get_Ring wants to access too many (%d) items`
(`0x119e2e8`).
It works on a `0xc38` stack frame with the cookie at `0x123c034`, takes two stack arguments
(`[ebp + 0xc]`, `[ebp + 0x10]`) and returns with `ret 0x14`.
The tables it reads are `0x11fd04c`, `0x11fd0b0`, `0x11fd1d4` and `0x11337dc`, with the record
fields at `0xc`, `0x10`, `0x20`, `0x24`, `0x28`, `0x40`, `0x44`, `0x48` and `0x68`.
Sixteen pairs of `0x110d6a8`/`0x110d53a` calls carry the diagnostics and `0xdfc418` is called
twice; one caller is recorded, inside `0x1bc5c`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1b121` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b133` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b1f5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b207` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b259` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b26b` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b28b` | `0x1c418` | FUN_00dfc418 | [T-489-0x1c418-FUN_00dfc418.md](T-489-0x1c418-FUN_00dfc418.md) |
| `0x1b334` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b346` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b413` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b425` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b42e` | `0x1c418` | FUN_00dfc418 | [T-489-0x1c418-FUN_00dfc418.md](T-489-0x1c418-FUN_00dfc418.md) |
| `0x1b490` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b49f` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b5a7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b5b9` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b602` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b614` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b6ac` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b6be` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b714` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b726` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b839` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b84b` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b957` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b969` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1ba01` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1ba13` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1ba69` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1ba7b` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1bb7c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1bb8e` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1bbf5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1bc07` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1bc53` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\dummy.cpp` at `0x119e280`
- `Sun Apr 28 19:07:24 2019` at `0x119e2a8`
- `Nozzle_Beam::Get_Ring wants to access too many (%d) items in pool, max = %d` at `0x119e2e8`

#### `0x1bc5c` — build_beam_mesh (1,176 bytes)

Inventory name `FUN_00dfbc5c`; body SHA-256 `cc1b098fe7b0062125d301f5775e67a778e38d2e906f744b8d7e1f164fd2fee5`;
273 decoded instructions over 1,176 bytes;
14 direct and 0 indirect call sites.

Direct callers: `0x149d78` (inside `0x149c9d`).

The beam mesh builder: it allocates a variable-size frame (`__alloca_probe` through `0x74530`)
and enforces two vertex caps -- `Nozzle_Beam has too many (%d) vertices in chunk, max = %d`
(`0x119e334`) and the ring variant (`0x119e370`).
Both refusals name a maximum, so an oversized beam is rejected at build time instead of
overrunning the buffers at `0x160` through `0x16c` and `0x1f4`/`0x1fc`.
It derives its counts from `0x126d880`, `0x150`, `0x220`, `0x228`, `0xfc`, `0x11fd1a4`,
`0x11fd1d4`, `0x11fd3f4` and `0x11fd65c`, with the fields at `0xc`, `0x10`, `0x20`, `0x30`,
`0x40`, `0x50`, `0x54`, `0x60`, `0x70` and `0x80`.
It calls `0x1b088` (the ring accessor), `0xffb01c`, `0xdfc5f3`, `0x336260`, `0x3362d0`,
`0x336aa0`, `0xe52e5d` and `0xdfafc8` once each; one caller is recorded, inside `0x149c9d`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1bc85` | `0x74530` | __alloca_probe | — |
| `0x1bcbe` | `0x21b01c` | FUN_00ffb01c | [T-296-0x21b01c-FUN_00ffb01c.md](T-296-0x21b01c-FUN_00ffb01c.md) |
| `0x1bcda` | `0x1c5f3` | FUN_00dfc5f3 | [T-336-0x1c5f3-FUN_00dfc5f3.md](T-336-0x1c5f3-FUN_00dfc5f3.md) |
| `0x1bd86` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1bd98` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1bdbd` | `0x336260` | FUN_01116260 | [T-286-0x336260-FUN_01116260.md](T-286-0x336260-FUN_01116260.md) |
| `0x1bdcf` | `0x3362d0` | FUN_011162d0 | [T-608-0x3362d0-FUN_011162d0.md](T-608-0x3362d0-FUN_011162d0.md) |
| `0x1bde9` | `0x336aa0` | FUN_01116aa0 | [T-148-0x336aa0-FUN_01116aa0.md](T-148-0x336aa0-FUN_01116aa0.md) |
| `0x1be04` | `0x1b088` | FUN_00dfb088 | — |
| `0x1be4f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1be61` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1bedb` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x1bef5` | `0x1afc8` | FUN_00dfafc8 | [T-436-0x1afc8-FUN_00dfafc8.md](T-436-0x1afc8-FUN_00dfafc8.md) |
| `0x1c0e6` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\dummy.cpp` at `0x119e280`
- `Sun Apr 28 19:07:24 2019` at `0x119e2a8`
- `Nozzle_Beam has too many (%d) vertices in chunk, max = %d` at `0x119e334`
- `Nozzle_Beam has too many (%d) vertices in ring, max = %d` at `0x119e370`

#### `0x149c9d` — beam_wrapper_a (242 bytes)

Inventory name `FUN_00f29c9d`; body SHA-256 `e7d5c8d6594746053819037a3fc24ea016d6ccd3a188ff6fe11465cefa7aa5e9`;
61 decoded instructions over 242 bytes;
9 direct and 0 indirect call sites.

Direct callers: `0x14a5c2`.

A small constructor wrapper in `dummy.cpp`: it calls an init helper `0xf1148f`, sets up a
`0x810`-byte block, and stores the result at `[esi + 0x800]` (`mov dword ptr [esi + 0x800],
edi`).
It shares the entity-size refusal (`0x11879b4`), reads the object field `0x478` and reserves the
block at `0x2750`, and delegates to the beam builder `0xdfbc5c`.
Two helpers, `0x1099ba0` and `0x110c613`, are called once each with `memset`; one caller is
recorded, inside `0x14a5c2`, and it returns with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x149ca4` | `0x739f5` | __EH_prolog3 | — |
| `0x149cb2` | `0x13148f` | FUN_00f1148f | [T-323-0x13148f-FUN_00f1148f.md](T-323-0x13148f-FUN_00f1148f.md) |
| `0x149d16` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x149d28` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x149d36` | `0x2b9ba0` | FUN_01099ba0 | [T-486-0x2b9ba0-FUN_01099ba0.md](T-486-0x2b9ba0-FUN_01099ba0.md) |
| `0x149d52` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x149d6b` | `0x7458d` | memset | — |
| `0x149d78` | `0x1bc5c` | FUN_00dfbc5c | — |
| `0x149d87` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `ERROR: entity '%s' larger than buffer: %d > %d` at `0x11879b4`
- `e:\bigboat\bz2\source\fun3d\dummy.cpp` at `0x119e280`
- `Sun Apr 28 19:07:24 2019` at `0x119e2a8`

#### `0x14a040` — beam_wrapper_b (293 bytes)

Inventory name `FUN_00f2a040`; body SHA-256 `24c97a87381387c9d2f481a2a5c5251738114134818ec049ea5f9bd07b7064fd`;
71 decoded instructions over 293 bytes;
9 direct and 0 indirect call sites.

Direct callers: `0x14a71e`.

The second wrapper: it calls `0xf2a466`, sets up a `0x5a0`-byte block and stores the result at
`[esi + 0x598]` (`mov dword ptr [esi + 0x598], edi`).
Its fields are `0x478`, `0x590`, `0x594`, `0x598`, `0x2724`, `0x26e0` and `0x27e4`; it shares
the entity-size refusal (`0x11879b4`) and calls `0xdfa8bf` once with `memset`, `0x1099ba0` and
`0x110c613`.
One caller is recorded, inside `0x14a71e`; it returns with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x14a047` | `0x739f5` | __EH_prolog3 | — |
| `0x14a055` | `0x14a466` | FUN_00f2a466 | — |
| `0x14a0b9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x14a0cb` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x14a0fe` | `0x2b9ba0` | FUN_01099ba0 | [T-486-0x2b9ba0-FUN_01099ba0.md](T-486-0x2b9ba0-FUN_01099ba0.md) |
| `0x14a114` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x14a12b` | `0x7458d` | memset | — |
| `0x14a14e` | `0x1a8bf` | FUN_00dfa8bf | [T-290-0x1a8bf-FUN_00dfa8bf.md](T-290-0x1a8bf-FUN_00dfa8bf.md) |
| `0x14a15d` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `ERROR: entity '%s' larger than buffer: %d > %d` at `0x11879b4`
- `e:\bigboat\bz2\source\fun3d\dummy.cpp` at `0x119e280`
- `Sun Apr 28 19:07:24 2019` at `0x119e2a8`

#### `0x14a466` — gameobject_wrapper (183 bytes)

Inventory name `FUN_00f2a466`; body SHA-256 `2aa06b6320b4459437d6e39f7ce60450e20d8b759ae836d13d66524e7fec426d`;
44 decoded instructions over 183 bytes;
5 direct and 0 indirect call sites.

Direct callers: `0x14a055` (inside `0x14a040`), `0x14a958`, `0x18037a` (inside `0x180366`).

The base-object wrapper: it calls the documented `GameObject` constructor `0x151e54` and then
ORs a flag word into `[esi + 0x2e8]` (`or ecx, eax`, `mov dword ptr [esi + 0x2e8], ecx`).
It sets up a `0x590`-byte block and touches `0x478` and `0x16d8`; the only other call is the
log pair for the shared entity-size refusal (`0x11879b4`).
Three call sites reach it, including `0x14a055` (inside `0x14a040`) and `0x180366`, and it
returns with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x14a46d` | `0x739f5` | __EH_prolog3 | — |
| `0x14a47b` | `0x151e54` | FUN_00f31e54 | [FUN3D-GAMEOBJECT.md](FUN3D-GAMEOBJECT.md) |
| `0x14a4de` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x14a4eb` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x14a515` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `ERROR: entity '%s' larger than buffer: %d > %d` at `0x11879b4`
- `e:\bigboat\bz2\source\fun3d\dummy.cpp` at `0x119e280`
- `Sun Apr 28 19:07:24 2019` at `0x119e2a8`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The two vertex caps are literal maxima; the buffer sizes they protect are read, not proven sufficient.
- The three wrappers store a helper's result at a fixed offset; what the helper returns is not established by these bytes.
- No body was executed; the beam build order is a static reading.

<!-- procedure-contracts:0x1b088 0x1bc5c 0x149c9d 0x14a040 0x14a466 -->
