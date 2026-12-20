# obj76 module contracts: entity arrays, bins and class resolution

The [coverage ledger](COVERAGE.md) attributes a procedure to `obj76` when one of its instructions
references a `obj76` `__FILE__` string. The module has
**10 procedures / 5,649 bytes** and this page
contracts **all 10 / 5,649 bytes** of them, so the
module closes at its binding lower bound with `0` procedures left.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| entities.cpp | 8 | 3,164 |
| entityclass.cpp | 2 | 2,485 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0xb690d30` | 4 | `0x1ee2ad`, `0x1eebf8`, `0x1f0f92`, `0x1f10e7` |
| `0x12a23cc` | 3 | `0x1ee2ad`, `0x1f0f92`, `0x1f10e7` |
| `0xb690d34` | 3 | `0x1ee2ad`, `0x1eebf8`, `0x1f10e7` |
| `0xb690d38` | 3 | `0x1ee2ad`, `0x1eebf8`, `0x1f10e7` |
| `0x123c034` | 2 | `0x1f013f`, `0x1f1887` |
| `0x123d730` | 2 | `0x1eebf8`, `0x1f10e7` |
| `0x12a23b0` | 2 | `0x1ef68d`, `0x1f10e7` |
| `0xb684bfc` | 2 | `0x1ee2ad`, `0x1f0f92` |
| `0xb690d3c` | 2 | `0x1eebf8`, `0x1f10e7` |

## Contracts

### entities.cpp

#### `0x2f5ba` — bin_index_rounding (108 bytes)

Inventory name `FUN_00e0f5ba`; body SHA-256 `644bb451fad9af07c1ae9dfcbb66da1916e3d8f716139fde855c428e77dd028a`;
28 decoded instructions over 108 bytes;
1 direct and 0 indirect call sites.

Direct callers: `0x1eeb3d` (inside `0x1eeb23`), `0x1f1210` (inside `0x1f10e7`).

Index-to-bin arithmetic, exactly four instructions of it: `add eax, 0x3f` rounds the index up,
`and eax, 0xffffffc0` clears the low six bits, `shr eax, 6` divides by 64, and the rounded index
and the bin number are both stored back (`[ecx]` and `[edx]`). `cmp eax, 0x40` then bounds the
bin number at 64 and `ERROR: bin index too big: %d > %d, size %d` reports a violation at line
`0x1ec` and `0x1ed`. Two call sites reach it, inside `0x1eeb23` and `0x1f10e7`.

1 jump(s) leave the body's span to reach shared code.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2f60f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Apr 28 20:38:18 2019` at `0x11a0848`
- `e:\bigboat\bz2\source\obj76\entities.cpp` at `0x11b6514`
- `ERROR: bin index too big: %d > %d, size %d` at `0x11b6564`

#### `0x1ee2ad` — set_world_entity_array (291 bytes)

Inventory name `FUN_00fce2ad`; body SHA-256 `0f323c7c795ffec27eb603cd58a824db98153441c1f2f6781a794985543507fd`;
73 decoded instructions over 291 bytes;
2 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

Sets the entity array for one world. It takes the world index on the stack (`mov esi, dword ptr
[ebp + 8]`) and the object in `ecx`, tests `[edi + 4]` with `test eax, eax` before use, and
returns with `ret 4`, so it consumes one stack argument.
When the per-world arrays disagree with the current world it reports
`EntityWorldPart::Set(%d) has entityArrays varying for curWorld %d: %p != %p` at line `0xa00`
and `0xa01`. The arrays live at `0xb690c00`, `0xb690c0c`, `0xb690c18` and `0xb690c24`, and the
current-world state at `0xb690d30`, `0xb690d34` and `0xb690d38`. No direct caller is recorded,
so it is reached through a stored pointer.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1ee326` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1ee335` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `Sun Apr 28 20:38:18 2019` at `0x11a0848`
- `e:\bigboat\bz2\source\obj76\entities.cpp` at `0x11b6514`
- `EntityWorldPart::Set(%d) has entityArrays varying for curWorld %d: %p != %p` at `0x11b6830`

#### `0x1eebf8` — init_world_entity_heap (143 bytes)

Inventory name `FUN_00fcebf8`; body SHA-256 `ed06251099bc62b56e432d97b706b85bb42938c78f461bdf6f26bf1a8164c2a8`;
36 decoded instructions over 143 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x1eeaee` (inside `0x1eeab1`).

Initialises the entity heap for a world and bounds the world index first: `mov eax, dword ptr
[0x123d730]` loads the world count, `cmp eax, 2` with `ja` rejects anything above two, and
`shl eax, 0xe` strides the heap by 16,384 bytes per world starting at `0xb684c00`.
A rejected index prints `obj_heap_init in invalid world: %d` at line `0x191` and `0x192`. The
world count global `0x123d730` is the same one the input module's dispatcher prints as
`worldCount`, and this bound of two is what makes three worlds the maximum.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1eec1c` | `0x7458d` | memset | — |
| `0x1eec5c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1eec6b` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `Sun Apr 28 20:38:18 2019` at `0x11a0848`
- `e:\bigboat\bz2\source\obj76\entities.cpp` at `0x11b6514`
- `obj_heap_init in invalid world: %d` at `0x11b6540`

#### `0x1ef68d` — entity_type_size_probe (340 bytes)

Inventory name `FUN_00fcf68d`; body SHA-256 `80bbc3a8dc4590e77008f7f208089071c1be75a2ccc045019db1eeb702fe4ca4`;
71 decoded instructions over 340 bytes;
9 direct and 0 indirect call sites.

Direct callers: `0x15480b` (inside `0x1547f9`).

Probes an entity type's size against the buffer that must hold it. The body's offsets cluster
in two families, `0x2c0` to `0x2dc` and `0x3d0` to `0x3dc`, with `0x400` as the bound it
compares against, and a violation reports `ERROR: entity type %d larger than buffer: %d > %d`.
It also carries the literal `ERROR: Code deprecated in VS2013`, which this build emits from
the compatibility path rather than from the size check. `ret 4` cleans one argument and the
single recorded caller is a site inside `0x1547f9`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1ef694` | `0x739f5` | __EH_prolog3 | — |
| `0x1ef69f` | `0x2b8410` | FUN_01098410 | [T-310-0x2b8410-FUN_01098410.md](T-310-0x2b8410-FUN_01098410.md) |
| `0x1ef6e8` | `0xf8ab1` | FUN_00ed8ab1 | [T-496-0xf8ab1-FUN_00ed8ab1.md](T-496-0xf8ab1-FUN_00ed8ab1.md) |
| `0x1ef6f3` | `0x1edbf0` | FUN_00fcdbf0 | [T-337-0x1edbf0-FUN_00fcdbf0.md](T-337-0x1edbf0-FUN_00fcdbf0.md) |
| `0x1ef779` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1ef788` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1ef7bd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1ef7cb` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1ef7d9` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `Sun Apr 28 20:38:18 2019` at `0x11a0848`
- `e:\bigboat\bz2\source\obj76\entities.cpp` at `0x11b6514`
- `ERROR: Code deprecated in VS2013` at `0x11b6590`
- `ERROR: entity type %d larger than buffer: %d > %d` at `0x11b65b4`

#### `0x1f013f` — guard_ascii_entity_load (480 bytes)

Inventory name `FUN_00fd013f`; body SHA-256 `f3308ccfe3a062e60c98309c48077e32e68c8d9acce126f47b76642447493f57`;
157 decoded instructions over 480 bytes;
10 direct and 5 indirect call sites.

Direct callers: `0x1350c2` (inside `0x13508d`), `0x13573e` (inside `0x13561c`), `0x1543e3` (inside `0x1537c3`), `0x2045c8` (inside `0x20448e`), `0x242015` (inside `0x241f0e`).

The ASCII entity-load guard. It builds an 24-byte (`0x18`) frame with the cookie `0x123c034`
and refuses the load when the object hierarchy does not match:
`FATAL ERROR - object hierarchy count differs(%d != %d), can't load a '%s' safely from ascii`,
logged at line `0x491` and `0x79f`.
`0x4000000` is the flag it applies during the load and `0xb674bf8` / `0xb674bfb` the state it
reads. Five call sites reach it, inside `0x13508d`, `0x13561c`, `0x1537c3`, `0x20448e` and
`0x241f0e`, so both save loading and mission loading share the same guard.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1f01f5` | `0x1ee85d` | FUN_00fce85d | [T-493-0x1ee85d-FUN_00fce85d.md](T-493-0x1ee85d-FUN_00fce85d.md) |
| `0x1f0218` | `0x32fdeb` | FUN_0110fdeb | [NETWORK-STATE.md](NETWORK-STATE.md) |
| `0x1f025c` | `0x21a755` | FUN_00ffa755 | [T-321-0x21a755-FUN_00ffa755.md](T-321-0x21a755-FUN_00ffa755.md) |
| `0x1f0277` | `0x1efda3` | FUN_00fcfda3 | [T-309-0x1efda3-FUN_00fcfda3.md](T-309-0x1efda3-FUN_00fcfda3.md) |
| `0x1f0284` | `0x21a838` | FUN_00ffa838 | [T-321-0x21a838-FUN_00ffa838.md](T-321-0x21a838-FUN_00ffa838.md) |
| `0x1f02d0` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f02ec` | `0xac84` | FUN_00deac84 | [T-379-0xac84-FUN_00deac84.md](T-379-0xac84-FUN_00deac84.md) |
| `0x1f0302` | `0x21a8aa` | FUN_00ffa8aa | [T-321-0x21a8aa-FUN_00ffa8aa.md](T-321-0x21a8aa-FUN_00ffa8aa.md) |
| `0x1f0309` | `0x1f04eb` | FUN_00fd04eb | [T-335-0x1f04eb-FUN_00fd04eb.md](T-335-0x1f04eb-FUN_00fd04eb.md) |
| `0x1f0316` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Sun Apr 28 20:38:18 2019` at `0x11a0848`
- `e:\bigboat\bz2\source\obj76\entities.cpp` at `0x11b6514`
- `FATAL ERROR - object hierarchy count differs(%d != %d), can't load a '%s' safely from ascii` at `0x11b6798`

#### `0x1f0f92` — guard_entity_copy_index (220 bytes)

Inventory name `FUN_00fd0f92`; body SHA-256 `0f058cf6e8f25ba98cbaa0a5e540ea11ecc3c56c8aa61446562dcef209db2e5e`;
55 decoded instructions over 220 bytes;
3 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The entity copy guard: it warns before overwriting an occupied slot with
`ENTITY::Copy about to stomp over index: %d` at line `0x916` and `0x917`, then performs the
copy through `0x2b8590`.
The frame is 8-byte aligned with `push dword ptr [ebp + 8]` passing the source index, and
`ret 4` cleans it. State is read from `0xb684bfc`, `0x12a23cc` and the three per-world dwords
at `0xb690d30`. No direct caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1f0f9f` | `0x2b8590` | FUN_01098590 | [T-335-0x2b8590-FUN_01098590.md](T-335-0x2b8590-FUN_01098590.md) |
| `0x1f1013` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f1022` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `Sun Apr 28 20:38:18 2019` at `0x11a0848`
- `e:\bigboat\bz2\source\obj76\entities.cpp` at `0x11b6514`
- `ENTITY::Copy about to stomp over index: %d` at `0x11b67f4`

#### `0x1f10e7` — entity_constructor (1,476 bytes)

Inventory name `FUN_00fd10e7`; body SHA-256 `9cabe88677cfc541882b4238aee4b584a2b5462c181fb87fd0c8daa6b6bd0b8b`;
342 decoded instructions over 1,476 bytes;
19 direct and 0 indirect call sites.

Direct callers: `0xb920f` (inside `0xb90e7`), `0xbe006` (inside `0xbdeed`), `0x1353aa` (inside `0x135384`), `0x1358e6` (inside `0x135895`), `0x1359f1` (inside `0x13599b`), `0x138d8b` (inside `0x138c63`), `0x14837f` (inside `0x148266`), `0x14c55c`, `0x151e77` (inside `0x151e54`), `0x1781a6` (inside `0x178069`), `0x17a19e` (inside `0x17a061`), `0x1f187c`, `0x203e7d` (inside `0x203e5e`), `0x237e5a` (inside `0x237e44`), `0x2418ec` (inside `0x2418cc`).

The ENTITY constructor. It validates the free index twice --
`ENTITY::ENTITY has invalid freeindex: %d` before the slot is taken and
`ENTITY::ENTITY has invalid freeindex post: %d` after -- and refuses to exceed the world's
entity cap with `Too many entities in world. Max = %d`.
It can dump the live table: the header literal `Index,Class,SeqNo,BuildTurn,ODF` is paired with
the row format `%d,%d,%d,%d,%s`, and a null ODF prints as `??? - nullptr`. The bins it writes
are the ones the rounding body computes, and the body calls `0x2f5ba` directly to place itself.
Allocation goes through `0x2b8e90` and the type-size probe `0x1edbf0`; `ret 8` cleans two
arguments and eight call sites reach it.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1f10ee` | `0x739f5` | __EH_prolog3 | — |
| `0x1f1102` | `0x2b8e90` | FUN_01098e90 | [T-310-0x2b8e90-FUN_01098e90.md](T-310-0x2b8e90-FUN_01098e90.md) |
| `0x1f1154` | `0xf8ab1` | FUN_00ed8ab1 | [T-496-0xf8ab1-FUN_00ed8ab1.md](T-496-0xf8ab1-FUN_00ed8ab1.md) |
| `0x1f115f` | `0x1edbf0` | FUN_00fcdbf0 | [T-337-0x1edbf0-FUN_00fcdbf0.md](T-337-0x1edbf0-FUN_00fcdbf0.md) |
| `0x1f11e0` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f11f2` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1f1210` | `0x2f5ba` | FUN_00e0f5ba | — |
| `0x1f122b` | `0x1ef5f2` | FUN_00fcf5f2 | [T-336-0x1ef5f2-FUN_00fcf5f2.md](T-336-0x1ef5f2-FUN_00fcf5f2.md) |
| `0x1f1303` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f1312` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1f139a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f13d7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f146f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f14bc` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1f151d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f152c` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1f1589` | `0xe39f` | FUN_00dee39f | [T-597-0xe39f-FUN_00dee39f.md](T-597-0xe39f-FUN_00dee39f.md) |
| `0x1f15b0` | `0xf8a5d` | FUN_00ed8a5d | [T-558-0xf8a5d-FUN_00ed8a5d.md](T-558-0xf8a5d-FUN_00ed8a5d.md) |
| `0x1f16a3` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `Sun Apr 28 20:38:18 2019` at `0x11a0848`
- `e:\bigboat\bz2\source\obj76\entities.cpp` at `0x11b6514`
- `ERROR: entity type %d larger than buffer: %d > %d` at `0x11b65b4`
- `ENTITY::ENTITY has invalid freeindex: %d` at `0x11b65e8`
- `Too many entities in world. Max = %d` at `0x11b6614`
- `Index,Class,SeqNo,BuildTurn,ODF` at `0x11b663c`
- `??? - nullptr` at `0x11b665c`
- `%d,%d,%d,%d,%s` at `0x11b666c`
- `ENTITY::ENTITY has invalid freeindex post: %d` at `0x11b667c`

#### `0x1f170e` — deprecated_entity_wrapper (106 bytes)

Inventory name `FUN_00fd170e`; body SHA-256 `535bdd3d6244c8cb9b0a95160a35d2fa8694587c4f496aa88d9c5627297cac8e`;
29 decoded instructions over 106 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0xb523f`, `0xb837a`, `0xbe0a1`, `0x124a28`, `0x12837a`, `0x12c7da`, `0x12f3e1`, `0x132635`, `0x13656f`, `0x13823b`, `0x13d716`, `0x1469da`, `0x14841a`, `0x1497b5`, `0x14a178`, `0x14ad26`, `0x15029f`, `0x15d893`, `0x16219f`, `0x163cbb`, `0x1685a0`, `0x16c432`, `0x1750f3`, `0x17822e`, `0x17a226`, `0x17be94`, `0x182f42`, `0x1859a7`, `0x18826d`, `0x18b7d4`, `0x18f085`, `0x191240`.

A deprecated wrapper: it forwards to `0x1eeb23` (`call 0xfceb23`) and logs
`ERROR: Code deprecated in VS2013` at line `0x281` and `0x282`, so callers of the old entry
point are told at run time that the path is compatibility-only.
`0x74575` is called for the string copy. Eight call sites reach it and none of them is a named
inventory body, which is consistent with an old entry point kept for external callers.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1f1715` | `0x1eeb23` | FUN_00fceb23 | [T-149-0x1eeb23-FUN_00fceb23.md](T-149-0x1eeb23-FUN_00fceb23.md) |
| `0x1f171f` | `0x74575` | memcpy | — |
| `0x1f175e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f176d` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `Sun Apr 28 20:38:18 2019` at `0x11a0848`
- `e:\bigboat\bz2\source\obj76\entities.cpp` at `0x11b6514`
- `ERROR: Code deprecated in VS2013` at `0x11b6590`

### entityclass.cpp

#### `0x1f1887` — build_entity_class_geometry (685 bytes)

Inventory name `FUN_00fd1887`; body SHA-256 `d3202c96f7b1f2432468ff78b3cb9e9cd68a31fc0763aa4086e3ebf1f53a13eb`;
186 decoded instructions over 685 bytes;
17 direct and 0 indirect call sites.

Direct callers: `0x1f22df` (inside `0x1f1fec`), `0x1f23e2` (inside `0x1f1fec`), `0x2426a6` (inside `0x24264c`).

Builds an entity class's geometry and animations. It takes a 284-byte (`0x11c`) frame with the
cookie `0x123c034`, reads its first argument from `[ebp + 0xc]`, and reports progress with
`Building %s from %s, Reading Animations` and
`Building %s from %s, Done Reading Animations` at line `0x41a` and `0x435`.
A missing asset is named rather than silently skipped: `Missing geometry \"%s\" in file
\"%s\"`. `0x3f800000` (1.0) is its only non-integer constant, and `ret 0x20` cleans eight
stack arguments. Three call sites reach it, inside `0x1f1fec` and `0x24264c`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1f18bc` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1f18d7` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1f1905` | `0x2eb1eb` | FUN_010cb1eb | [T-438-0x2eb1eb-FUN_010cb1eb.md](T-438-0x2eb1eb-FUN_010cb1eb.md) |
| `0x1f1941` | `0x16b0a5` | FUN_00f4b0a5 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1f196b` | `0x16aad6` | FUN_00f4aad6 | [ODF-ATOI-0x16aad6.md](ODF-ATOI-0x16aad6.md) |
| `0x1f19ba` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f19ef` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1f1a0b` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1f1a1b` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1f1a30` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1f1a4c` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1f1a5c` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1f1a85` | `0x2eb14d` | FUN_010cb14d | [T-426-0x2eb14d-FUN_010cb14d.md](T-426-0x2eb14d-FUN_010cb14d.md) |
| `0x1f1ae8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f1aff` | `0x2fc710` | FUN_010dc710 | [CORE-MESH-LOAD.md](CORE-MESH-LOAD.md) |
| `0x1f1b15` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x1f1b2b` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Sun Apr 28 17:26:36 2019` at `0x119fc30`
- `e:\bigboat\bz2\source\obj76\entityclass.cpp` at `0x11b6dc4`
- `Building %s from %s, Reading Animations` at `0x11b6f14`
- `Building %s from %s, Done Reading Animations` at `0x11b6f3c`
- `Missing geometry "%s" in file "%s"` at `0x11b6f6c`

#### `0x1f2733` — resolve_odf_chain (1,800 bytes)

Inventory name `FUN_00fd2733`; body SHA-256 `f8a0676515017fee7b345ae2a205d4ec360355bca80cc4f9fc6610d8c59c975d`;
461 decoded instructions over 1,800 bytes;
43 direct and 9 indirect call sites.

Direct callers: `0x15cc79` (inside `0x15cc6c`), `0x1f2b22` (inside `0x1f2733`), `0x1f2cc2` (inside `0x1f2733`), `0x1f2f3d` (inside `0x1f2e7f`), `0x205522` (inside `0x205515`), `0x238a43` (inside `0x238a36`), `0x242d7c` (inside `0x242d6f`), `0x2f5cad` (inside `0x2f48d0`), `0x2f67cb` (inside `0x2f48d0`), `0x2f689b` (inside `0x2f48d0`), `0x2f696b` (inside `0x2f48d0`), `0x2f6a1d` (inside `0x2f48d0`), `0x2f6a76` (inside `0x2f48d0`).

The ODF class-chain resolver. It is recursive: its own direct call edges include the body itself,
and it builds the chain text ` %s.odf` and ` -> %s.odf` while announcing
`INFO: Loading '%s' not completed when loaded again. Chain:` at line `0x249`, `0x251` and
`0x256`.
Three broken-asset cases are refused by name: a class label pointing back to itself
(`Broken assets! File '%s' has classLabel pointing back to itself. FIX IT.`), a label that
cannot be found (`ERROR: Object \"%s\" cannot find class label \"%s\"`) and a missing
label (`ERROR: Object \"%s\" has no valid class label`). Names are bounded by
`ERROR: ENTITY \"%s\" is longer than safe max of %d characters`, and the parser also carries
`list<T> too long` and `%*.*s`.
It calls the ODF reader pair `0x16a8b3` / `0x16a9f8` and returns with `ret`. Eight call sites
reach it, including two recursive sites inside itself.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1f273d` | `0x73a29` | __EH_prolog3_GS | — |
| `0x1f276d` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1f2783` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x1f2805` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f2858` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f28b5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f28fb` | `0xdb5b` | FUN_00dedb5b | [T-248-0xdb5b-FUN_00dedb5b.md](T-248-0xdb5b-FUN_00dedb5b.md) |
| `0x1f290e` | `0x21af2d` | FUN_00ffaf2d | [T-427-0x21af2d-FUN_00ffaf2d.md](T-427-0x21af2d-FUN_00ffaf2d.md) |
| `0x1f2923` | `0x1bf4ad` | FUN_00f9f4ad | [T-335-0x1bf4ad-FUN_00f9f4ad.md](T-335-0x1bf4ad-FUN_00f9f4ad.md) |
| `0x1f2932` | `0x1bf4f8` | FUN_00f9f4f8 | [T-532-0x1bf4f8-FUN_00f9f4f8.md](T-532-0x1bf4f8-FUN_00f9f4f8.md) |
| `0x1f2937` | `0x1bf52b` | FUN_00f9f52b | [T-501-0x1bf52b-FUN_00f9f52b.md](T-501-0x1bf52b-FUN_00f9f52b.md) |
| `0x1f294b` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x1f2974` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x1f2985` | `0x1bf4ad` | FUN_00f9f4ad | [T-335-0x1bf4ad-FUN_00f9f4ad.md](T-335-0x1bf4ad-FUN_00f9f4ad.md) |
| `0x1f29b6` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x1f29de` | `0x2fc8c` | FUN_00e0fc8c | [T-333-0x2fc8c-FUN_00e0fc8c.md](T-333-0x2fc8c-FUN_00e0fc8c.md) |
| `0x1f2a2e` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x1f2a38` | `0x16a8b3` | FUN_00f4a8b3 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0x1f2a4b` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x1f2a80` | `0xaf4b` | FUN_00deaf4b | [T-237-0xaf4b-FUN_00deaf4b.md](T-237-0xaf4b-FUN_00deaf4b.md) |
| `0x1f2a9f` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x1f2b06` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f2b15` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1f2b22` | `0x1f2733` | FUN_00fd2733 | — |
| `0x1f2b4e` | `0x1bf5e0` | FUN_00f9f5e0 | [T-335-0x1bf5e0-FUN_00f9f5e0.md](T-335-0x1bf5e0-FUN_00f9f5e0.md) |
| `0x1f2bb9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f2c00` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1f2c0a` | `0x1bf52b` | FUN_00f9f52b | [T-501-0x1bf52b-FUN_00f9f52b.md](T-501-0x1bf52b-FUN_00f9f52b.md) |
| `0x1f2c12` | `0x16a9f8` | FUN_00f4a9f8 | [T-206-0x16a9f8-FUN_00f4a9f8.md](T-206-0x16a9f8-FUN_00f4a9f8.md) |
| `0x1f2c40` | `0x2f9c6` | FUN_00e0f9c6 | [T-191-0x2f9c6-FUN_00e0f9c6.md](T-191-0x2f9c6-FUN_00e0f9c6.md) |
| `0x1f2c87` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |
| `0x1f2c9c` | `0x18ce7` | FUN_00df8ce7 | [T-475-0x18ce7-FUN_00df8ce7.md](T-475-0x18ce7-FUN_00df8ce7.md) |
| `0x1f2cc2` | `0x1f2733` | FUN_00fd2733 | — |
| `0x1f2ccf` | `0x1f2e7f` | FUN_00fd2e7f | [T-211-0x1f2e7f-FUN_00fd2e7f.md](T-211-0x1f2e7f-FUN_00fd2e7f.md) |
| `0x1f2ceb` | `0x1bf5e0` | FUN_00f9f5e0 | [T-335-0x1bf5e0-FUN_00f9f5e0.md](T-335-0x1bf5e0-FUN_00f9f5e0.md) |
| `0x1f2d36` | `0x2f9c6` | FUN_00e0f9c6 | [T-191-0x2f9c6-FUN_00e0f9c6.md](T-191-0x2f9c6-FUN_00e0f9c6.md) |
| `0x1f2d4a` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |
| `0x1f2d52` | `0x1bf52b` | FUN_00f9f52b | [T-501-0x1bf52b-FUN_00f9f52b.md](T-501-0x1bf52b-FUN_00f9f52b.md) |
| `0x1f2d8c` | `0x1f2e3b` | FUN_00fd2e3b | [T-607-0x1f2e3b-FUN_00fd2e3b.md](T-607-0x1f2e3b-FUN_00fd2e3b.md) |
| `0x1f2dcb` | `0xd656` | FUN_00ded656 | [T-514-0xd656-FUN_00ded656.md](T-514-0xd656-FUN_00ded656.md) |
| `0x1f2ddd` | `0xd676` | FUN_00ded676 | [T-248-0xd676-FUN_00ded676.md](T-248-0xd676-FUN_00ded676.md) |
| `0x1f2e2e` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x1f2e35` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `list<T> too long` at `0x1185d8c`
- `%s.odf` at `0x118d800`
- `Sun Apr 28 17:26:36 2019` at `0x119fc30`
- `ERROR: ENTITY "%s" is longer than safe max of %d characters` at `0x11b6c98`
- `e:\bigboat\bz2\source\obj76\entityclass.cpp` at `0x11b6dc4`
- `INFO: Loading '%s' not completed when loaded again. Chain:` at `0x11b6df0`
- ` %s.odf` at `0x11b6e2c`
- ` -> %s.odf` at `0x11b6e34`
- `Broken assets! File '%s' has classLabel pointing back to itself. FIX IT.` at `0x11b6e40`
- `ERROR: Object "%s" cannot find class label "%s"` at `0x11b6e8c`
- `ERROR: Object "%s" has no valid class label` at `0x11b6ebc`
- `%*.*s` at `0x11b6ee8`

## Limits

- Module binding is a lower bound: obj76 code without an obj76 __FILE__ reference is outside this scope.
- The module closes at ten procedures; entity field layouts are described only where a body's instructions establish them.
- The two 0x2c0/0x3d0 offset families are reported as measured offsets, not as named struct members.
- No body was executed; the bin arithmetic, world stride and ODF recursion are static readings.

<!-- procedure-contracts:0x2f5ba 0x1ee2ad 0x1eebf8 0x1ef68d 0x1f013f 0x1f0f92 0x1f10e7 0x1f170e 0x1f1887 0x1f2733 -->
