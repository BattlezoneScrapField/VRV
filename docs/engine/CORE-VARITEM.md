# Variable registry contracts: the `utilsys/varitem.cpp` accessors

The coverage ledger binds these procedures to the `core` module through the file path
`e:\bigboat\bz2\source\core\utilsys\varitem.cpp`, which every body below references. This page
contracts **17 procedures / 3,151 bytes** and
leaves the file at `19/19` bound procedures cited.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

The bodies are decoded in full and hashed. What follows is the measured cell layout: the type tag at
`+0x1c`, the flag word at `+0x18` (bit 3 written by the setters, bit 15 the NODELETE mark), the scalar
slot at `+0xc`, the pair slots at `+0x10` and `+0x14`, and the inline string at `+0x44`. The registry
policy itself is not claimed; the page records what each accessor does and which assert it raises.

Core module after this page: `305/321` bound procedures cited, 16 still uncited.

## Contracts

## `0x2d83a0` — mesh_variable_defaults (1,695 bytes)

Inventory name `FUN_010b83a0`; body SHA-256 `265ce3e7e8ad78d8d39708107b58cbff287df7de15ca7bb6502dc7b02abb45db`;
477 decoded instructions over 1,695 bytes;
27 direct and 0 indirect call sites.

Direct callers: `0x2d973a`.

The default table for mesh variables. It creates registry entries through `0x3334d4` and then looks
each one up through `0x3331c6`, writing the type tag at `+0x1c` as 5 (a command item) and setting the
low bit of the flag word at `+0x18` with `or ecx, 1` on the word already loaded from `[ecx]`.
The names it registers are exact literals: `mesh`, `mesh.weighting`, `mesh.multires`, `mesh.basepose`,
`mesh.indexed`, `mesh.doasindexed`, `mesh.donostrip`, `mesh.domoveanim`, `mesh.domrmgen`,
`mesh.teamColor`, `mesh.dobounds`, `mesh.scalefactor`, `mesh.load`, `mesh.vertexthresh`,
`mesh.mrmfactor`, `mesh.normalthresh`, `mesh.normalhresh`, `mesh.tcoordthresh`.
Its 477 instructions are a registration sequence; the individual `0x3334d4` and `0x3331c6` bodies are not
interpreted here, and the assert it reaches (`Expected '%s' to be a floating point var`) is recorded as
a reference, not as proof that the default is floating point.

| site | tag | type |
|---|---|---|
| `0x2d85ea` | `0x3` | floating point |
| `0x2d870a` | `0x3` | floating point |
| `0x2d880a` | `0x3` | floating point |

Assert sites:

- `0x2d8a24` → `0x110f78a`, line `1161`
- `0x2d8a3a` → `0x110f7af`, line `—`

Referenced strings (exact):

- `mesh` at `0x11cdbac`
- `mesh.weighting` at `0x11cdbb4`
- `mesh.multires` at `0x11cdbc4`
- `mesh.basepose` at `0x11cdbd4`
- `mesh.indexed` at `0x11cdbe4`
- `mesh.doasindexed` at `0x11cdbf4`
- `mesh.donostrip` at `0x11cdc08`
- `mesh.domoveanim` at `0x11cdc18`
- `mesh.domrmgen` at `0x11cdc28`
- `mesh.teamColor` at `0x11cdc38`
- `mesh.dobounds` at `0x11cdc48`
- `mesh.scalefactor` at `0x11cdc58`
- `mesh.load` at `0x11cdc6c`
- `mesh.vertexthresh` at `0x11cdc78`
- `mesh.mrmfactor` at `0x11cdc8c`
- `mesh.normalthresh` at `0x11cdc9c`
- `mesh.normalhresh` at `0x11cdcb0`
- `mesh.tcoordthresh` at `0x11cdcc8`
- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be a floating point var` at `0x11fc930`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x10` | 0 | 3 | 0 |
| `0x14` | 0 | 3 | 0 |
| `0x18` | 0 | 3 | 0 |
| `0x1c` | 0 | 0 | 3 |
| `0x20` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2d83c7` | `0x3334d4` | FUN_011134d4 | [T-156-0x3334d4-FUN_011134d4.md](T-156-0x3334d4-FUN_011134d4.md) |
| `0x2d83d4` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d83f0` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d840c` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d8428` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d8444` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d8460` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d847c` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d8498` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d84b4` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d84d0` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d84ec` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d8508` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d852d` | `0x3337b0` | FUN_011137b0 | [T-156-0x3337b0-FUN_011137b0.md](T-156-0x3337b0-FUN_011137b0.md) |
| `0x2d861d` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d8648` | `0x3337b0` | FUN_011137b0 | [T-156-0x3337b0-FUN_011137b0.md](T-156-0x3337b0-FUN_011137b0.md) |
| `0x2d872b` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d8750` | `0x3337b0` | FUN_011137b0 | [T-156-0x3337b0-FUN_011137b0.md](T-156-0x3337b0-FUN_011137b0.md) |
| `0x2d882b` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d8850` | `0x3337b0` | FUN_011137b0 | [T-156-0x3337b0-FUN_011137b0.md](T-156-0x3337b0-FUN_011137b0.md) |
| `0x2d8915` | `0x3340ce` | FUN_011140ce | — |
| `0x2d891f` | `0x3331c6` | FUN_011131c6 | [T-156-0x3331c6-FUN_011131c6.md](T-156-0x3331c6-FUN_011131c6.md) |
| `0x2d8944` | `0x3337b0` | FUN_011137b0 | [T-156-0x3337b0-FUN_011137b0.md](T-156-0x3337b0-FUN_011137b0.md) |
| `0x2d8a05` | `0x3340ce` | FUN_011140ce | — |
| `0x2d8a24` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2d8a2f` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2d8a3a` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x333c69` — crc_collision_record (331 bytes)

Inventory name `FUN_01113c69`; body SHA-256 `93677bd38c51db357d09f12fc670c811265a0970a9a22a1200d88d6d1dd060db`;
90 decoded instructions over 331 bytes;
9 direct and 1 indirect call sites.

Direct callers: `0x338910`.

Builds the record kept when a protected variable collides. It opens through the runtime helper
`0xe539f5` with `0x10` pushed, initialises the cell's list member at `+0x20` through `0xe38bec` and
`0xe38cad`, and clears `+0x54`, `+0x58`, `+0x44`, `+0x1c`, `+0x18` and `+8`.
It stores its two arguments at `+0x3c` and `+0x40`, then scans the dword table at `0x11847e0` for up to
568 entries (`cmp ebx, 0x8e0`) comparing each against the `+0x40` key. On a match, and while the guard
byte at `0x1494a43` is clear, it logs `CRC collision with a protected network variable '%s' -> 0x08X`
(format at `0x11fc84c`, line 847) and asserts on line 849.
It then appends a `0x10`-byte node to the global list at `0xb6432b0` -- the node holds previous, next,
the `+0x3c` value and the cell -- guarded by a `0xffffffe` length check that raises `list<T> too long`,
and ends through `0xe539be` (the same helper family as its prologue) with `ret 0xc`.

Referenced strings (exact):

- `list<T> too long` at `0x1185d8c`
- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `CRC collision with a protected network variable '%s' -> 0x08X` at `0x11fc84c`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x333c70` | `0x739f5` | __EH_prolog3 | — |
| `0x333c8d` | `0x58bec` | FUN_00e38bec | [T-307-0x58bec-FUN_00e38bec.md](T-307-0x58bec-FUN_00e38bec.md) |
| `0x333caf` | `0x58cad` | FUN_00e38cad | [T-335-0x58cad-FUN_00e38cad.md](T-335-0x58cad-FUN_00e38cad.md) |
| `0x333d22` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x333d31` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x333d48` | `0xb0d9` | _Allocate<8,std::_Default_allocate_traits,0> | — |
| `0x333d9e` | `0x5af9b` | FUN_00e3af9b | [T-333-0x5af9b-FUN_00e3af9b.md](T-333-0x5af9b-FUN_00e3af9b.md) |
| `0x333da5` | `0x338393` | FUN_01118393 | [T-622-0x338393-FUN_01118393.md](T-622-0x338393-FUN_01118393.md) |
| `0x333dac` | `0x739be` | __EH_epilog3 | — |

## `0x333db4` — clear_value (231 bytes)

Inventory name `FUN_01113db4`; body SHA-256 `d4a7bd20553c83ce2cbbdafe66558bb11f15301afff55f27619f12568f25af79`;
73 decoded instructions over 231 bytes;
8 direct and 1 indirect call sites.

Direct callers: `0x333c0f`.

The clear path for one cell. It first tests `+0x18` against `0x8000` and, when that bit is set, logs
`Error - trying to clear a NODELETE variable 0x%08X` through `0x32d6a8` and `0x32d53a`.
It then switches on the type tag at `+0x1c`: 0, 2, 3 and 5 go straight to the exit; 1 calls the
pointer at `[0x11338f4]` with the format at `0x1185e00` and passes the result with the buffer address
`+0x44` to `0xdf21d8`; 4 passes the pair at `+0x14` with a null companion to `0xe52e8d`; and 6 passes the
scope item at `+0xc` to `0x3389d1` and then, with the global at `0xb643030`, to `0x32c88b`.
Every path converges on `and dword ptr [esi + 0x1c], 0`, which resets the tag to 0. Any other tag reports
`Unknown scope item type (%d)` and asserts with the tag as its argument.

Assert sites:

- `0x333e86` → `0x110f78a`, line `804`
- `0x333e96` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `Error - trying to clear a NODELETE variable 0x%08X` at `0x11fc74c`
- `Unknown scope item type (%d)` at `0x11fc780`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x14` | 1 | 0 | 0 |
| `0x18` | 0 | 1 | 0 |
| `0x1c` | 3 | 0 | 0 |
| `0x3c` | 1 | 0 | 0 |
| `0x44` | 1 | 0 | 0 |
| `0xc` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x333dfd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x333e0c` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x333e3b` | `0x3389d1` | FUN_011189d1 | [T-528-0x3389d1-FUN_011189d1.md](T-528-0x3389d1-FUN_011189d1.md) |
| `0x333e46` | `0x32c88b` | FUN_0110c88b | [T-371-0x32c88b-FUN_0110c88b.md](T-371-0x32c88b-FUN_0110c88b.md) |
| `0x333e51` | `0x72e8d` | FUN_00e52e8d | [OPERATOR-DELETE-0x72e8d.md](OPERATOR-DELETE-0x72e8d.md) |
| `0x333e6c` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x333e86` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x333e96` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x333f0a` — scope_value (58 bytes)

Inventory name `FUN_01113f0a`; body SHA-256 `4020113acc3c47a0713a02bc6ca6e6767bfd43099206bdb709e6345d4f4aa33b`;
18 decoded instructions over 58 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x33329b`, `0x337703`.

Returns the scope item held at `+0xc`. It requires the type tag at `+0x1c` to be 6 and otherwise reports
through `0x32f78a`/`0x32f7af` with `Expected '%s' to be a scope item`.

| site | tag | type |
|---|---|---|
| `0x333f0d` | `0x6` | scope |

Assert sites:

- `0x333f29` → `0x110f78a`, line `755`
- `0x333f3f` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be a scope item` at `0x11fc7d0`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |
| `0xc` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x333f29` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x333f34` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x333f3f` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x333f45` — binary_value_low (58 bytes)

Inventory name `FUN_01113f45`; body SHA-256 `c90e1091994c82e305a53519aee77b4306eab998604ad4f00cc4e22253d5e49b`;
18 decoded instructions over 58 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x332ea6`, `0x33778e`, `0x338c4c`.

Returns the low word of the binary value at `+0x14`. The tag must be 4; the failure path reports
`Expected '%s' to be an binary var`.

| site | tag | type |
|---|---|---|
| `0x333f48` | `0x4` | binary |

Assert sites:

- `0x333f64` → `0x110f78a`, line `1219`
- `0x333f7a` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be an binary var` at `0x11fc8c4`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x14` | 1 | 0 | 0 |
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x333f64` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x333f6f` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x333f7a` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x333f80` — binary_value_high (58 bytes)

Inventory name `FUN_01113f80`; body SHA-256 `f16d99bd9d6d964c79fd0500c4d7893d880566c7dc33585217ccf621b31be860`;
18 decoded instructions over 58 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x332eaf`, `0x33776c`, `0x337779`.

Returns the high word of the binary value at `+0x10`. The tag must be 4; the failure path reports
`Expected '%s' to be an binary var`.

| site | tag | type |
|---|---|---|
| `0x333f83` | `0x4` | binary |

Assert sites:

- `0x333f9f` → `0x110f78a`, line `1235`
- `0x333fb5` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be an binary var` at `0x11fc8c4`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x10` | 1 | 0 | 0 |
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x333f9f` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x333faa` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x333fb5` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x334076` — forget_me_unlink (87 bytes)

Inventory name `FUN_01114076`; body SHA-256 `81f2d704169dfd8de5c5c428368a00bb22eacd0c7c0bfa1b2cc58a42730c2ae0`;
32 decoded instructions over 87 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x3273f9`.

Unlinks one object from the singly linked list headed at `+8`: it walks `[eax + 4]` until it finds the
argument, rewires the predecessor (or the head) and clears the removed node's own link. It takes its
argument with `ret 4`.
When the argument is not in the list it reports `ForgetMe: object not found in list` and raises. The
list is therefore intrusive and singly linked; nothing about the objects it holds follows from this body.

Assert sites:

- `0x3340bb` → `0x110f78a`, line `1394`
- `0x3340c8` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `ForgetMe: object not found in list` at `0x11fc95c`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x3340bb` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x3340c8` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x3340ce` — float_set_pair (69 bytes)

Inventory name `FUN_011140ce`; body SHA-256 `ed670bbbb247c1e33337bf4fd9a1d020aa7c9ac221225e82888c7ea4273d2c3a`;
20 decoded instructions over 69 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x10c9ee`, `0x19e22c`, `0x19e272`, `0x19e307`, `0x19e33f`, `0x19e463`, `0x19e4ad`, `0x1a3e9a`, `0x1b80b8`, `0x1b8114`, `0x1bb41c`, `0x1bb460`, `0x2d8915`, `0x2d8a05`, `0x33343d`.

Stores a floating point pair: the tag must be 3, `xmm1` goes to `+0x10` and `xmm2` to `+0x14`, and the
`+0x18` word gets bit 3 set with `or dword ptr [esi + 0x18], 8` before the plain `ret`.
This is the first measured use of bit 3 as a "value written" mark; the other setters below set the same bit.

| site | tag | type |
|---|---|---|
| `0x3340d1` | `0x3` | floating point |

Assert sites:

- `0x3340f8` → `0x110f78a`, line `1161`
- `0x33410e` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be a floating point var` at `0x11fc930`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x10` | 0 | 1 | 0 |
| `0x14` | 0 | 1 | 0 |
| `0x18` | 0 | 1 | 0 |
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x3340f8` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x334103` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x33410e` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x334114` — command_value_tail (59 bytes)

Inventory name `FUN_01114114`; body SHA-256 `6fb812b20681a93aac6e01343a87641a190a830e3d68d8ba7b931d28c593e4f5`;
17 decoded instructions over 59 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x20a90f`, `0x3333bc`, `0x337ebc`.

Requires the tag to be 5 and then transfers to `0x333e9c` with a tail `jmp`, so this body only gates the
command item and leaves the work to that target. The failure path reports `Expected '%s' to be a command item`.

| site | tag | type |
|---|---|---|
| `0x334117` | `0x5` | command |

Assert sites:

- `0x334134` → `0x110f78a`, line `1309`
- `0x33414a` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be a command item` at `0x11fc8e8`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x334134` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x33413f` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x33414a` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x334150` — string_assign_tail (59 bytes)

Inventory name `FUN_01114150`; body SHA-256 `aa3ae46898963e60749c9613a9d3bcfec6c27b631cf0ff3fd97fe5bde6723263`;
17 decoded instructions over 59 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x1cbc0a`, `0x337c7e`.

Requires the tag to be 1 and tail-transfers to `0x333ab6`. The failure path reports
`Expected '%s' to be a string var`.

| site | tag | type |
|---|---|---|
| `0x334153` | `0x1` | string |

Assert sites:

- `0x334170` → `0x110f78a`, line `981`
- `0x334186` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be a string var` at `0x11fc828`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x334170` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x33417b` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x334186` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x3341a8` — string_assign_nullable_tail (65 bytes)

Inventory name `FUN_011141a8`; body SHA-256 `7e8f148b7707125236fcdea84fb13039d75aa817c59c484bd2834e1c74513123`;
21 decoded instructions over 65 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0xd472a`, `0x1224ae`, `0x1bca0b`, `0x1bcaa6`, `0x1bcb4b`, `0x1bdf0c`, `0x1c6781`, `0x1c6ac7`, `0x1c6f1a`, `0x1c6f6f`, `0x1c6fa6`, `0x1c7b76`, `0x1c9bd3`, `0x1cb7b2`, `0x1cb7ca`, `0x1cda03`, `0x1cdf63`, `0x1cea22`, `0x1cea6a`, `0x1cec55`, `0x1ced27`, `0x1cf911`, `0x1d2b37`, `0x1d857a`, `0x1e63a0`, `0x1e931e`, `0x1e9c28`, `0x1ea53d`, `0x1eb012`, `0x1eb025`, `0x20a930`, `0x20a94e`, `0x20a975`, `0x20a9b4`, `0x333a29`, `0x337e25`.

The null-tolerant variant of the same string entry point: a null `this` returns immediately with no
assert, a tag of 1 tail-transfers to `0x333aca`, and any other tag reports `Expected '%s' to be a string var`.
So the difference from `0x334150` is measured in the bytes: one extra null check and a different target.

| site | tag | type |
|---|---|---|
| `0x3341af` | `0x1` | string |

Assert sites:

- `0x3341ce` → `0x110f78a`, line `969`
- `0x3341e4` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be a string var` at `0x11fc828`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x3341ce` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x3341d9` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x3341e4` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x3341ea` — string_buffer (58 bytes)

Inventory name `FUN_011141ea`; body SHA-256 `68cfaa55f59b1307f32f1cc037b094b3556866bc9f6e527d646f6ee201f2d86e`;
18 decoded instructions over 58 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x2417a`, `0x9f9aa`, `0xd5de9`, `0xd5e69`, `0x120c28`, `0x120c53`, `0x1b2487`, `0x1b27a6`, `0x1cbc00`, `0x1d080e`, `0x1d2a8b`, `0x1d2d6c`, `0x1d79a2`, `0x1d7c27`, `0x1e0f18`, `0x1e63e6`, `0x2d7ab3`, `0x332ef9`, `0x333936`, `0x333a50`, `0x33785a`, `0x337c75`, `0x3381e2`.

Returns `lea eax, [esi + 0x44]` -- the address of a buffer inside the cell, not a pointer stored in it.
The tag must be 1. `+0x44` is also the address the clear path resets, so the string lives inline in the cell.

| site | tag | type |
|---|---|---|
| `0x3341ed` | `0x1` | string |

Assert sites:

- `0x334209` → `0x110f78a`, line `950`
- `0x33421f` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be a string var` at `0x11fc828`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |
| `0x44` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x334209` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x334214` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x33421f` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x334225` — integer_with_argument (69 bytes)

Inventory name `FUN_01114225`; body SHA-256 `710fa10854cc1f59025c7e0af859f5eb7b986f608757e2aaa5511cdaad96277e`;
22 decoded instructions over 69 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x6f1c5`, `0x9f972`, `0xd46d1`, `0x115b3d`, `0x115b58`, `0x115b73`, `0x115b8b`, `0x115ba3`, `0x118a5e`, `0x11eb99`, `0x11ecf4`, `0x12231e`, `0x12239b`, `0x122659`, `0x193311`, `0x1be1d0`, `0x1be1fe`, `0x1be217`, `0x1c32b0`, `0x1c7ce2`, `0x1c7e71`, `0x1c7e8e`, `0x1c8b1f`, `0x1c8b41`, `0x1c8b9e`, `0x1c8d0f`, `0x1c8e0e`, `0x1c92a2`, `0x1c92c9`, `0x1c9327`, `0x1c934a`, `0x1c9397`, `0x1c93dd`, `0x1c9602`, `0x1c99a5`, `0x1c9a97`, `0x1c9af6`, `0x1c9b6b`, `0x1c9b9a`, `0x1c9dd0`, `0x1c9f64`, `0x1c9f74`, `0x1c9f83`, `0x1c9f93`, `0x1ca218`, `0x1caf01`, `0x1cb77d`, `0x1cb85c`, `0x1cba6b`, `0x1cbad3`, `0x1cbb88`, `0x1cbc93`, `0x1cc7bd`, `0x1cc93f`, `0x1cc9b0`, `0x1cca34`, `0x1cd9d7`, `0x1cda2b`, `0x1cda51`, `0x1cda6d`, `0x1cda87`, `0x1cdbb2`, `0x1cec2b`, `0x1cece0`, `0x1ced98`, `0x1cedbf`, `0x1d50da`, `0x1d50e9`, `0x1d50f9`, `0x1d5108`, `0x1d58a7`, `0x1d5c3d`, `0x1d7e25`, `0x1d8873`, `0x1ea310`, `0x1ea7f3`, `0x1eac5c`, `0x26c695`, `0x26c6e3`, `0x26c731`, `0x333853`, `0x3339a8`, `0x337c55`, `0x337e0d`.

Requires the tag to be 2 and forwards its single argument to `0x333a8d`, returning that call's result
with `ret 4`. The failure path reports `Expected '%s' to be an integer var`.
The forwarded callee is uncontracted, so the body is named for the argument it passes on and not for a
default it does not itself compute.

| site | tag | type |
|---|---|---|
| `0x33422b` | `0x2` | integer |

Assert sites:

- `0x33424f` → `0x110f78a`, line `1048`
- `0x334265` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be an integer var` at `0x11fc90c`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x334234` | `0x333a8d` | FUN_01113a8d | [T-608-0x333a8d-FUN_01113a8d.md](T-608-0x333a8d-FUN_01113a8d.md) |
| `0x33424f` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x33425a` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x334265` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x33426b` — integer_value (58 bytes)

Inventory name `FUN_0111426b`; body SHA-256 `875cfaaaa80ba2de5fa796fd92896c8dbeb534a008882820647567f6b43bb299`;
18 decoded instructions over 58 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x6dc11`, `0x6e15e`, `0x6e768`, `0x703b7`, `0x70bda`, `0xd5d6d`, `0x115329`, `0x115b06`, `0x12264c`, `0x192fa3`, `0x1930c8`, `0x19311c`, `0x1936b7`, `0x1bca3d`, `0x1bcadd`, `0x1c1d68`, `0x1c71f0`, `0x1c76b5`, `0x1c78eb`, `0x1c79f1`, `0x1c7a11`, `0x1c7a87`, `0x1c7dc9`, `0x1c7e49`, `0x1c8b85`, `0x1c8cd2`, `0x1c8cf7`, `0x1c8d49`, `0x1c8de5`, `0x1c8e36`, `0x1c8e7b`, `0x1c8ec8`, `0x1c8f50`, `0x1c8fe6`, `0x1c915a`, `0x1c927e`, `0x1c93c1`, `0x1c9753`, `0x1c9983`, `0x1c9a6e`, `0x1c9ad5`, `0x1ca203`, `0x1ca3d1`, `0x1ca684`, `0x1ca723`, `0x1cb3e2`, `0x1cb5be`, `0x1cb673`, `0x1cb735`, `0x1cb74a`, `0x1cb80c`, `0x1cbaad`, `0x1cbb74`, `0x1cbc77`, `0x1cbd05`, `0x1cc6ae`, `0x1cc71f`, `0x1cc883`, `0x1cc98b`, `0x1ccb9a`, `0x1cdb93`, `0x1cec1b`, `0x1cf7f8`, `0x1cf8af`, `0x1cfa3f`, `0x1cfad2`, `0x1d07dd`, `0x1d0c2d`, `0x1d2e7a`, `0x1d30f6`, `0x1d588b`, `0x1d7b42`, `0x1d7e05`, `0x1d827f`, `0x1d82b2`, `0x1ea7e4`, `0x2728ff`, `0x272969`, `0x272b83`, `0x332ee4`, `0x337836`, `0x337c14`, `0x337c4d`, `0x337f5c`, `0x337fa9`, `0x338229`.

Returns the integer held at `+0xc` when the tag is 2; the failure path reports
`Expected '%s' to be an integer var`.

| site | tag | type |
|---|---|---|
| `0x33426e` | `0x2` | integer |

Assert sites:

- `0x33428a` → `0x110f78a`, line `1032`
- `0x3342a0` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be an integer var` at `0x11fc90c`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |
| `0xc` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x33428a` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x334295` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x3342a0` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x3342a6` — integer_set_pair (77 bytes)

Inventory name `FUN_011142a6`; body SHA-256 `06fdd583af43835b24cbba19b5baa74cea480239fc340f2cd0b52da98d79b2a2`;
25 decoded instructions over 77 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x9f93e`, `0x11eb7e`, `0x11ecda`, `0x1b2b71`, `0x1b2b8f`, `0x3287bf`, `0x33339c`, `0x3334bd`.

Stores an integer pair: `+0x10` receives the first argument, `+0x14` the second, the `+0x18` word gets
bit 3 set, and the body returns with `ret 8`. The tag must be 2.
`+0x10` and `+0x14` are therefore the pair slots for both the integer and the floating point setters; the
single value of an integer cell is read back from `+0xc` by `0x33426b`.

| site | tag | type |
|---|---|---|
| `0x3342ac` | `0x2` | integer |

Assert sites:

- `0x3342d8` → `0x110f78a`, line `1067`
- `0x3342ee` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be an integer var` at `0x11fc90c`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x10` | 0 | 1 | 0 |
| `0x14` | 0 | 1 | 0 |
| `0x18` | 0 | 1 | 0 |
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x3342d8` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x3342e3` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x3342ee` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x3342f4` — float_value_tail (59 bytes)

Inventory name `FUN_011142f4`; body SHA-256 `20d9db63e3ef2abd2b90efc84aff56f89893823106decf6a2c656f86fcabd792`;
17 decoded instructions over 59 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x12241d`, `0x3339fe`, `0x337c22`, `0x337de3`.

Requires the tag to be 3 and tail-transfers to `0x333a64`. The failure path reports
`Expected '%s' to be a floating point var`.

| site | tag | type |
|---|---|---|
| `0x3342f7` | `0x3` | floating point |

Assert sites:

- `0x334314` → `0x110f78a`, line `1142`
- `0x33432a` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be a floating point var` at `0x11fc930`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x334314` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x33431f` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x33432a` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x334330` — float_value (60 bytes)

Inventory name `FUN_01114330`; body SHA-256 `7355872a611f5f2de36293b50b10ea79544a0538cf7a32b28ff30ab5ee322b79`;
18 decoded instructions over 60 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x9f8e3`, `0x10825c`, `0x1d2ddf`, `0x1d3164`, `0x332ec8`, `0x3377fd`, `0x337c08`, `0x337c40`, `0x337f97`, `0x33821b`.

Returns the single-precision float at `+0xc` through `xmm0` when the tag is 3; the failure path reports
`Expected '%s' to be a floating point var`.
Together with `0x33426b` this pins `+0xc` as the scalar slot for both integer and float cells.

| site | tag | type |
|---|---|---|
| `0x334333` | `0x3` | floating point |

Assert sites:

- `0x334351` → `0x110f78a`, line `1126`
- `0x334367` → `0x110f7af`, line `—`

Referenced strings (exact):

- `Wed Feb 28 07:58:30 2018` at `0x11fc730`
- `e:\bigboat\bz2\source\core\utilsys\varitem.cpp` at `0x11fc7a0`
- `Expected '%s' to be a floating point var` at `0x11fc930`

Field uses:

| offset | reads | writes | compares |
|---|---|---|---|
| `0x1c` | 0 | 0 | 1 |
| `0x20` | 1 | 0 | 0 |
| `0xc` | 1 | 0 | 0 |

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x334351` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x33435c` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x334367` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## Limits

- The readings describe the measured surface of each body: type tag, flag bits, stored offsets and assert expressions. They do not reconstruct the registry's insertion, lookup or lifetime policy.
- Tail transfers to `0x333ab6`, `0x333aca`, `0x333a64` and `0x333e9c` are recorded as transfers; the targets' bodies are not contracted here.
- The default table (477 instructions) is contracted as a registration surface only; its called bodies `0x3334d4` and `0x3331c6` stay uncontracted.
- Assert arguments are read from the pushed immediates; the companion expression strings come from the referenced `.rdata` literals, not from symbol information.

<!-- procedure-contracts:0x2d83a0 0x333c69 0x333db4 0x333f0a 0x333f45 0x333f80 0x334076 0x3340ce 0x334114 0x334150 0x3341a8 0x3341ea 0x334225 0x33426b 0x3342a6 0x3342f4 0x334330 -->
