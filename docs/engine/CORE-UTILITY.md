# utility module contracts: heaps, load-save visitors, animation tables and timing

The [coverage ledger](COVERAGE.md) attributes a procedure to `utility` when one of its instructions
references a `utility` `__FILE__` string. The module has
**50 procedures / 18,105 bytes**.
This page contracts **all 50 / 18,105 bytes** of
them, so the module closes at its binding lower bound with `0` procedures left.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| heaps.h | 2 | 498 |
| asciiloadsavevisitor.cpp | 22 | 6,097 |
| animtypes.cpp | 4 | 1,316 |
| binaryheadersloadsavevisitor.cpp | 4 | 737 |
| binaryloadsavevisitor.cpp | 5 | 696 |
| cmdline.cpp | 2 | 1,357 |
| labelmap.cpp | 1 | 1,697 |
| localizewin.cpp | 1 | 566 |
| luamanager.cpp | 2 | 411 |
| menu.cpp | 2 | 3,232 |
| timemanager.cpp | 3 | 562 |
| watchdogthread.cpp | 2 | 936 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x16bb688` | 21 | `0x368b9`, `0x36947`, `0x36a68`, `0x36b8c`, `0x36cb0`, `0x36dd3`, `0x36ef8`, `0x3701b`, `0x37109`, `0x371f4`, `0x2132f3`, `0x213436`, `0x213548`, `0x213776`, `0x21387e`, `0x213b26`, `0x213bf9`, `0x213d1e`, `0x213e5f`, `0x213f8d`, `0x216637` |
| `0x123c034` | 8 | `0x213548`, `0x21387e`, `0x214ca9`, `0x216844`, `0x2175f6`, `0x21dbc8`, `0x21f8b0`, `0x222563` |
| `0x11336f8` | 4 | `0x216844`, `0x2175f6`, `0x21f8b0`, `0x2201b7` |
| `0x12a2e34` | 3 | `0x214062`, `0x215522`, `0x2166ba` |
| `0x1133130` | 2 | `0x2201b7`, `0x224c35` |
| `0x1133cc8` | 2 | `0x21def2`, `0x21e08b` |
| `0x12619a0` | 2 | `0x216844`, `0x2175f6` |

## Contracts

### heaps.h

#### `0x2f699` — heap_class_push (269 bytes)

Inventory name `FUN_00e0f699`; body SHA-256 `a64fb8ba2061c4d6c24262d6857b6db644b21153565a4d48e4824794caa4963e`;
76 decoded instructions over 269 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x1f0bb8` (inside `0x1f0ae5`).

`Heap_Class` growth. It reads the three counters at `0x1257094`, `0x1257098` and `0x12570a0`,
refuses with `Uhoh, too many items in Heap_Class! (max = %d)`, and keeps the class array at
`0xb6d8fd4`. `ret 4` cleans one argument; one caller is recorded, inside `0x1f0ae5`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2f789` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f796` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\utility\heaps.h` at `0x11b689c`
- `Thu Apr 27 16:04:46 2017` at `0x11b68c4`
- `Uhoh, too many items in Heap_Class! (max = %d)` at `0x11b68e0`

#### `0x3ea5b` — heap_class_companion (229 bytes)

Inventory name `FUN_00e1ea5b`; body SHA-256 `48f248ff6d486c36a503f7402655f019152f555ec9b77058dd8c987e40583cf0`;
79 decoded instructions over 229 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x3e02d` (inside `0x3e01a`), `0x3e07b` (inside `0x3e03d`).

The companion `Heap_Class` entry: the same `Uhoh, too many items in Heap_Class! (max = %d)`
literal, its own class array at `0xb6d8ff8`, and a 24-byte (`0x18`) frame. Two callers are
recorded, inside `0x3e01a` and `0x3e03d`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x3eb27` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x3eb34` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\utility\heaps.h` at `0x11b689c`
- `Thu Apr 27 16:04:46 2017` at `0x11b68c4`
- `Uhoh, too many items in Heap_Class! (max = %d)` at `0x11b68e0`

### asciiloadsavevisitor.cpp

#### `0x368b9` — ascii_save_guard (142 bytes)

Inventory name `FUN_00e168b9`; body SHA-256 `a149722233218923f16b98a4c61f2340b06ca766ed188d9862302c1d5374c301`;
38 decoded instructions over 142 bytes;
2 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The ASCII save writer's overflow guard: `Save overflow. Saved %d bytes, max=%d` at record tag
`0x1ab`, counting through the buffer object `0x16bb688`. It takes two arguments (`ret 8`) and
no direct caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x368d4` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x3692a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x36947` — ascii_writer_thunk_a (289 bytes)

Inventory name `FUN_00e16947`; body SHA-256 `86800acd5727212325a4e3f0a3602220b7a9ab21a179deceb974d35de25bb2e1`;
78 decoded instructions over 289 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x213e56` (inside `0x213e49`).

One of the nine ASCII writer thunks. It guards the buffer with
`Save overflow. Saved %d bytes, max=%d`, calls the value writer `0x18d3c` and the log
`0x32d6a8`, then jumps to `0xe16a09` -- a target inside a neighbouring body's span, so the
thunk shares a tail instead of returning. One caller is recorded, inside `0x213e49`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x36962` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x369ba` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x369ec` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x36a52` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x36a68` — ascii_writer_thunk_b (292 bytes)

Inventory name `FUN_00e16a68`; body SHA-256 `3cc99bb549c755f0016ff62365620440c6155f4db1c3ce110f873aedbfde0b75`;
82 decoded instructions over 292 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x213e40` (inside `0x213e33`).

The second writer thunk, 292 bytes against its sibling's 289: same overflow guard, same
`0x18d3c` writer, and a jump to `0xe16b2c`. One caller is recorded, inside `0x213e33`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x36a87` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x36adf` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x36b10` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x36b76` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x36b8c` — ascii_writer_thunk_c (292 bytes)

Inventory name `FUN_00e16b8c`; body SHA-256 `55ef314e53a5a82873adf0d0f236b48bac9951650b159c7b37ac42f342220408`;
82 decoded instructions over 292 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x213e2a` (inside `0x213e1d`).

The third thunk: same guard and writer, jumping to `0xe16c50`. One caller is recorded, inside
`0x213e1d`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x36bab` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x36c03` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x36c34` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x36c9a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x36cb0` — ascii_writer_thunk_d (291 bytes)

Inventory name `FUN_00e16cb0`; body SHA-256 `3b61c1e72441eb5d1718e6f98b751be3f06fec8f5da90ef4f64770e1f3a2cfb2`;
81 decoded instructions over 291 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x2134ca` (inside `0x213436`), `0x2134f3` (inside `0x213436`), `0x213e14` (inside `0x213e07`).

The fourth thunk, the first with two recorded callers (both inside `0x213436`) plus a third at
`0x213e07`. It jumps to `0xe16d73` after the shared overflow guard.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x36cd0` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x36d28` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x36d57` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x36dbd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x36dd3` — ascii_writer_thunk_e (291 bytes)

Inventory name `FUN_00e16dd3`; body SHA-256 `dbd8f1dc7da6e5ca713171801221ac0ac58086f506cbd4f384ee190c7d9b35e9`;
81 decoded instructions over 291 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x213524` (inside `0x213436`), `0x213dfe` (inside `0x213df1`).

The fifth thunk: jump to `0xe16e96`, callers inside `0x213436` and `0x213df1`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x36df3` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x36e4b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x36e7a` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x36ee0` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x36ef8` — ascii_writer_thunk_f (291 bytes)

Inventory name `FUN_00e16ef8`; body SHA-256 `1cb978854728ce1bf7f6100f08a44c2ca042419e175b2f5cf1fd07872e763df8`;
81 decoded instructions over 291 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x21342d` (inside `0x213420`), `0x213de8` (inside `0x213ddb`).

The sixth thunk: jump to `0xe16fbb`, callers inside `0x213420` and `0x213ddb`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x36f18` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x36f70` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x36f9f` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x37005` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x3701b` — ascii_writer_thunk_g (238 bytes)

Inventory name `FUN_00e1701b`; body SHA-256 `dc240059709709b115b8dd71359e2b231fa9769cbac3f0703634cce403d428b7`;
74 decoded instructions over 238 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x2135f9` (inside `0x213548`), `0x213611` (inside `0x213548`), `0x213626` (inside `0x213548`), `0x21363b` (inside `0x213548`), `0x213650` (inside `0x213548`), `0x213665` (inside `0x213548`), `0x2136ab` (inside `0x213548`), `0x2136c3` (inside `0x213548`), `0x21381c` (inside `0x213776`), `0x213834` (inside `0x213776`), `0x213848` (inside `0x213776`), `0x213860` (inside `0x213776`), `0x2139be` (inside `0x21387e`), `0x2139df` (inside `0x21387e`), `0x2139f6` (inside `0x21387e`), `0x213a11` (inside `0x21387e`), `0x213a2c` (inside `0x21387e`), `0x213a47` (inside `0x21387e`), `0x213a62` (inside `0x21387e`), `0x213a7d` (inside `0x21387e`), `0x213a98` (inside `0x21387e`), `0x213ab3` (inside `0x21387e`), `0x213ace` (inside `0x21387e`), `0x213ae9` (inside `0x21387e`), `0x213bc3` (inside `0x213b26`), `0x213bdb` (inside `0x213b26`), `0x213ca5` (inside `0x213bf9`), `0x213cba` (inside `0x213bf9`), `0x213ccc` (inside `0x213bf9`), `0x213dd2` (inside `0x213dc5`).

The seventh thunk and the busiest: three callers inside `0x213548`, and it is the writer the
motion and orientation bodies reuse. It jumps to `0xe17062` and aligns its frame with
`and esp, 0xfffffff8`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x37040` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x37098` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x370d2` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x37109` — ascii_writer_thunk_h (235 bytes)

Inventory name `FUN_00e17109`; body SHA-256 `9f0eb03e74af674758d9f581821813b5787cc180a3e5a89ff3a3246c02dee9a2`;
73 decoded instructions over 235 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x213dbc` (inside `0x213daf`).

The eighth thunk: jump to `0xe17150`, one caller inside `0x213daf`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x3712e` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x37186` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x371bd` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x371f4` — ascii_writer_thunk_i (230 bytes)

Inventory name `FUN_00e171f4`; body SHA-256 `480cbedcc60e116fc63f4d428d7671a0c0ad3d2416fe8ad7ddaf636d6ccf4ee2`;
71 decoded instructions over 230 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x21353f` (inside `0x213532`).

The ninth thunk: jump to `0xe1723b`, one caller inside `0x213532`. All nine carry the same
`Save overflow. Saved %d bytes, max=%d` guard, so the ASCII writer's bound is enforced in one
place per type and the bodies differ only in their tail target.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x37219` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x37271` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x372a3` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x2131de` — ascii_load_guard (277 bytes)

Inventory name `FUN_00ff31de`; body SHA-256 `435ccf5ed725fa10f98a2486e22cffb9e333e711e63a719ccde9d0d53dfed91d`;
87 decoded instructions over 277 bytes;
3 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The ASCII load guard: `Load overflow. Load %d bytes, max=%d` at tag `0x1bb`, then a jump to
`0xff324a` rather than a return. No direct caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21323c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x213253` | `0x2121ca` | FUN_00ff21ca | [T-298-0x2121ca-FUN_00ff21ca.md](T-298-0x2121ca-FUN_00ff21ca.md) |
| `0x2132d9` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `Load overflow. Load %d bytes, max=%d` at `0x11bcbbc`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`

#### `0x2132f3` — ascii_write_key_value (301 bytes)

Inventory name `FUN_00ff32f3`; body SHA-256 `aa1039320b054e80fc4eb600595c9da1d3da52557a1fef40487945d1310d92ce`;
82 decoded instructions over 301 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x2134de` (inside `0x213436`).

Writes one key/value pair into the ASCII stream: the key with `%s = ` and the value bytes with
`%02x`, so the format is hexadecimal. `ret 0xc` cleans three arguments. One caller is
recorded, inside `0x213436`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21330b` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x213361` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2133cc` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2133f3` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `%s = ` at `0x11bcb88`
- `%02x` at `0x11bcba4`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x213436` — ascii_write_event (252 bytes)

Inventory name `FUN_00ff3436`; body SHA-256 `8c1ac3655c698b83a793926570e159512f6c5298db36e9dc00bf877b88d26ebf`;
80 decoded instructions over 252 bytes;
7 direct and 1 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

Writes one simulation event: four keys -- `priority`, `what`, `where` and `param` -- through
the pair writer `0x2132f3`, with the thunks `0x36cb0` and `0x36dd3` for typed payloads.
`0xbee3` finishes the record and `ret 0xc` cleans three arguments. No direct caller is
recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21344e` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x2134a4` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2134ca` | `0x36cb0` | FUN_00e16cb0 | — |
| `0x2134de` | `0x2132f3` | FUN_00ff32f3 | — |
| `0x2134f3` | `0x36cb0` | FUN_00e16cb0 | — |
| `0x2134ff` | `0xbee3` | FUN_00debee3 | [T-220-0xbee3-FUN_00debee3.md](T-220-0xbee3-FUN_00debee3.md) |
| `0x213524` | `0x36dd3` | FUN_00e16dd3 | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `where` at `0x11876cc`
- `what` at `0x11bcb80`
- `param` at `0x11bcb90`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`
- `priority` at `0x11bcf0c`

#### `0x213548` — ascii_write_motion (558 bytes)

Inventory name `FUN_00ff3548`; body SHA-256 `bc39945a795a6f0c0862f1c60f4127e2ffa97fac4ac855448709a53488567d28`;
188 decoded instructions over 558 bytes;
22 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

Writes a motion record: the keys ` mass`, ` mass_inv`, ` v_mag`, ` v_mag_inv`, ` k_i` and
` omega` with the ` A` frame, six thunk calls through `0x3701b` and the scalar writer
`0x213bf9`.
`ret 0xc` cleans three arguments and the 16-byte-aligned prologue with the cookie `0x123c034`
guards the call chain. No direct caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x213571` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x2135c7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2135f9` | `0x3701b` | FUN_00e1701b | — |
| `0x213611` | `0x3701b` | FUN_00e1701b | — |
| `0x213626` | `0x3701b` | FUN_00e1701b | — |
| `0x21363b` | `0x3701b` | FUN_00e1701b | — |
| `0x213650` | `0x3701b` | FUN_00e1701b | — |
| `0x213665` | `0x3701b` | FUN_00e1701b | — |
| `0x213679` | `0x213bf9` | FUN_00ff3bf9 | — |
| `0x21368d` | `0x213bf9` | FUN_00ff3bf9 | — |
| `0x2136a1` | `0x213bf9` | FUN_00ff3bf9 | — |
| `0x2136ab` | `0x3701b` | FUN_00e1701b | — |
| `0x2136c3` | `0x3701b` | FUN_00e1701b | — |
| `0x2136cc` | `0xf8a17` | FUN_00ed8a17 | [T-522-0xf8a17-FUN_00ed8a17.md](T-522-0xf8a17-FUN_00ed8a17.md) |
| `0x2136e3` | `0x213e5f` | FUN_00ff3e5f | — |
| `0x2136fb` | `0x213bf9` | FUN_00ff3bf9 | — |
| `0x21370f` | `0x213bf9` | FUN_00ff3bf9 | — |
| `0x213723` | `0x213bf9` | FUN_00ff3bf9 | — |
| `0x213737` | `0x213bf9` | FUN_00ff3bf9 | — |
| `0x21374b` | `0x213bf9` | FUN_00ff3bf9 | — |
| `0x21375c` | `0x213776` | FUN_00ff3776 | — |
| `0x21376d` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`
- ` mass` at `0x11bce9c`
- ` v_mag` at `0x11bceac`
- ` mass_inv` at `0x11bceb4`
- ` v_mag_inv` at `0x11bcec4`
- ` k_i` at `0x11bced4`
- ` Accel` at `0x11bcedc`
- ` omega` at `0x11bcee4`
- ` Alpha` at `0x11bceec`
- `small` at `0x11bcef4`
- ` Att` at `0x11bcefc`
- ` Pos` at `0x11bcf04`

#### `0x213776` — ascii_write_vector_pair (264 bytes)

Inventory name `FUN_00ff3776`; body SHA-256 `79a1f19573c0b7d83b54429cdff2938c9f726981fb0463bfe9c825917b86f339`;
89 decoded instructions over 264 bytes;
6 direct and 0 indirect call sites.

Direct callers: `0x21375c` (inside `0x213548`), `0x2138dd` (inside `0x21387e`).

A vector-pair writer: four `0x3701b` thunks write the components, with `ret 0xc` cleaning
three arguments. Two callers are recorded, inside `0x213548` and `0x21387e`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21379a` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x2137eb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21381c` | `0x3701b` | FUN_00e1701b | — |
| `0x213834` | `0x3701b` | FUN_00e1701b | — |
| `0x213848` | `0x3701b` | FUN_00e1701b | — |
| `0x213860` | `0x3701b` | FUN_00e1701b | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x21387e` — ascii_write_orientation (680 bytes)

Inventory name `FUN_00ff387e`; body SHA-256 `7d37b098554733c915e2a5e4efb13e4d3db434ae905a47e9bb0b7f34e59842ec`;
217 decoded instructions over 680 bytes;
18 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

Writes an orientation: the basis keys `  right.x`, `  right.y`, `  right.z`, `  up.x`, `  up.y`,
`  up.z` and the forward triple that follows them, with `0x213776` for the vector pairs and
`0x213bf9` for each scalar.
It aligns its frame with `and esp, 0xfffffff0` and returns with `ret 0xc`. No direct caller is
recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2138c8` | `0x176d7` | FUN_00df76d7 | [T-414-0x176d7-FUN_00df76d7.md](T-414-0x176d7-FUN_00df76d7.md) |
| `0x2138dd` | `0x213776` | FUN_00ff3776 | — |
| `0x2138fa` | `0x213bf9` | FUN_00ff3bf9 | — |
| `0x213932` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x213984` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2139be` | `0x3701b` | FUN_00e1701b | — |
| `0x2139df` | `0x3701b` | FUN_00e1701b | — |
| `0x2139f6` | `0x3701b` | FUN_00e1701b | — |
| `0x213a11` | `0x3701b` | FUN_00e1701b | — |
| `0x213a2c` | `0x3701b` | FUN_00e1701b | — |
| `0x213a47` | `0x3701b` | FUN_00e1701b | — |
| `0x213a62` | `0x3701b` | FUN_00e1701b | — |
| `0x213a7d` | `0x3701b` | FUN_00e1701b | — |
| `0x213a98` | `0x3701b` | FUN_00e1701b | — |
| `0x213ab3` | `0x3701b` | FUN_00e1701b | — |
| `0x213ace` | `0x3701b` | FUN_00e1701b | — |
| `0x213ae9` | `0x3701b` | FUN_00e1701b | — |
| `0x213b1b` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`
- `  right.x` at `0x11bce10`
- `  right.z` at `0x11bce20`
- `  right.y` at `0x11bce2c`
- `  up.y` at `0x11bce38`
- `  up.x` at `0x11bce40`
- `  front.x` at `0x11bce48`
- `  up.z` at `0x11bce54`
- `  front.z` at `0x11bce5c`
- `  front.y` at `0x11bce68`
- `  posit.y` at `0x11bce74`
- `  posit.x` at `0x11bce80`
- `  posit.z` at `0x11bce90`

#### `0x213b26` — ascii_write_pair (211 bytes)

Inventory name `FUN_00ff3b26`; body SHA-256 `e3c35d2118d5b9b8f34da52521da888cf08ce8783d40d1a2d9badba256155f6a`;
70 decoded instructions over 211 bytes;
4 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

A two-component writer: two `0x3701b` thunks and `ret 0xc`. No direct caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x213b4a` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x213b9b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x213bc3` | `0x3701b` | FUN_00e1701b | — |
| `0x213bdb` | `0x3701b` | FUN_00e1701b | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x213bf9` — ascii_write_scalar (236 bytes)

Inventory name `FUN_00ff3bf9`; body SHA-256 `cabd1fc54cfa05dab745adecfe6d914a6859a9cdc3562d9a61de5c826fa29217`;
81 decoded instructions over 236 bytes;
5 direct and 0 indirect call sites.

Direct callers: `0x213679` (inside `0x213548`), `0x21368d` (inside `0x213548`), `0x2136a1` (inside `0x213548`), `0x2136fb` (inside `0x213548`), `0x21370f` (inside `0x213548`), `0x213723` (inside `0x213548`), `0x213737` (inside `0x213548`), `0x21374b` (inside `0x213548`), `0x2138fa` (inside `0x21387e`).

Writes one scalar: three `0x3701b` thunks carry it, and the body reads its argument from
`[ebp + 0xc]` before returning with `ret 0xc`. Three callers are recorded, all inside
`0x213548`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x213c26` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x213c77` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x213ca5` | `0x3701b` | FUN_00e1701b | — |
| `0x213cba` | `0x3701b` | FUN_00e1701b | — |
| `0x213ccc` | `0x3701b` | FUN_00e1701b | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x213d1e` — ascii_write_block (145 bytes)

Inventory name `FUN_00ff3d1e`; body SHA-256 `b5b068ff3250d9d1fe445224f47be09d1ebb1f3a7810b08c17b06231b7e579db`;
39 decoded instructions over 145 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x213d0a` (inside `0x213ce5`).

A block writer with tag `0x11bcdec`: it stages the contents through `0x18d3c` and returns with
`ret 0xc`. One caller is recorded, inside `0x213ce5`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x213d3c` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x213d92` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x213e5f` — ascii_write_bool (302 bytes)

Inventory name `FUN_00ff3e5f`; body SHA-256 `e716e260ad09a405e20082426f68283b4b1bdbc8dca81c0254c57a0d241b45df`;
81 decoded instructions over 302 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x2136e3` (inside `0x213548`).

Writes a boolean as text: the literals are `true` and `false`, and the body jumps to
`0xff3f2e` rather than returning. One caller is recorded, inside `0x213548`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x213e7a` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x213ed2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x213f11` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x213f77` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `false` at `0x11bb28c`
- `true` at `0x11bb294`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x213f8d` — ascii_write_literal (139 bytes)

Inventory name `FUN_00ff3f8d`; body SHA-256 `3af345ad8548f5a04cf776f05087c64345c624607e987adb26fc9fa09b4f8a50`;
37 decoded instructions over 139 bytes;
2 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

A literal writer: it emits the fixed key `0x1192524` and returns with `ret 4`, so the caller
passes only the stream. No direct caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x213fa5` | `0x18d3c` | FUN_00df8d3c | [T-338-0x18d3c-FUN_00df8d3c.md](T-338-0x18d3c-FUN_00df8d3c.md) |
| `0x213ffb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`

#### `0x214062` — ascii_recursive_guard (141 bytes)

Inventory name `FUN_00ff4062`; body SHA-256 `c0895c91297e3bb7ef82c8a3188711aadd98962b10eb280b1842394b3acfbd60`;
32 decoded instructions over 141 bytes;
5 direct and 0 indirect call sites.

Direct callers: `0x21b36d` (inside `0x21b309`), `0x21ba7e` (inside `0x21b9ad`), `0x21c794` (inside `0x21c6de`).

The ASCII recursion guard: `Recursive loadsave not allowed`, logged at tag `0x11bcc54` with
the recursion flag at `0x12a2e34`. Three callers are recorded, inside `0x21b309`, `0x21b9ad`
and `0x21c6de`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x214069` | `0x739f5` | __EH_prolog3 | — |
| `0x214078` | `0x21a3be` | FUN_00ffa3be | [T-296-0x21a3be-FUN_00ffa3be.md](T-296-0x21a3be-FUN_00ffa3be.md) |
| `0x2140ca` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2140d6` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2140e7` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `Recursive loadsave not allowed` at `0x11bcd30`
- `e:\bigboat\bz2\source\utility\asciiloadsavevisitor.cpp` at `0x11bcd50`

### animtypes.cpp

#### `0x211515` — animation_interpolate (952 bytes)

Inventory name `FUN_00ff1515`; body SHA-256 `1a3493d589018fe86d2ff4b8dabf01b77cad3f53abd206eddec186f802492f03`;
244 decoded instructions over 952 bytes;
13 direct and 1 indirect call sites.

Direct callers: `0x212088` (inside `0x211e75`), `0x2120f4` (inside `0x211e75`).

Animation interpolation. It validates both frame indices against the entry and names the
class: `i0 out of range: i0=%d i1=%d, entry i0=%d Frame0=%.2f -> %.2f Step=%.2f
m_FrameCount=%d` with ` .. for entity class %s` appended, and the `i1` twin for the second
index.
Positions come from `0x211a10`, called five times, over the animation tables at `0x11fd04c`,
`0x11fd1d4`, `0x11fd27c` and `0x11fd670`. Two callers are recorded, inside `0x211e75`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21159e` | `0x211a10` | FUN_00ff1a10 | — |
| `0x2115ab` | `0x211a10` | FUN_00ff1a10 | — |
| `0x2115d5` | `0x211a10` | FUN_00ff1a10 | — |
| `0x21160f` | `0x211a10` | FUN_00ff1a10 | — |
| `0x211647` | `0x211a10` | FUN_00ff1a10 | — |
| `0x211671` | `0x211a10` | FUN_00ff1a10 | — |
| `0x2116e2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21172e` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x211740` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x211754` | `0x211a10` | FUN_00ff1a10 | — |
| `0x2117cb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x211813` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x211825` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\utility\animtypes.cpp` at `0x11bc82c`
- `Sun Apr 28 19:14:59 2019` at `0x11bc890`
- ` .. for entity class %s` at `0x11bc92c`
- `i0 out of range: i0=%d i1=%d, entry i0=%d Frame0=%.2f -> %.2f Step=%.2f m_FrameCount=%d` at `0x11bc948`
- `i1 out of range: i0=%d i1=%d, entry i0=%d Frame0=%.2f -> %.2f Step=%.2f m_FrameCount=%d` at `0x11bc9b0`

#### `0x211917` — set_num_frames_guard (120 bytes)

Inventory name `FUN_00ff1917`; body SHA-256 `d7e07ee5b2959bcfe017d3f2e79cdb976714c335bc3b4f3c832cc4f6e5cd6302`;
36 decoded instructions over 120 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x141fc8` (inside `0x141e04`), `0x141fda` (inside `0x141e04`), `0x141fec` (inside `0x141e04`), `0x142476` (inside `0x1422c3`).

`SetNumFrames` validates its count with
`SetNumFrames fed out of range data: %d, must be [0,%d)`, so the upper bound is exclusive and
comes from the entry itself. Three callers are recorded, inside `0x141e04`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x211968` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x211975` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\utility\animtypes.cpp` at `0x11bc82c`
- `SetNumFrames fed out of range data: %d, must be [0,%d)` at `0x11bc858`
- `Sun Apr 28 19:14:59 2019` at `0x11bc890`

#### `0x21198f` — translation_set_position_guard (129 bytes)

Inventory name `FUN_00ff198f`; body SHA-256 `126aa07755595a7747bf4262782c03c0701b49b3b5d3b9e3cb02c84b7ec1038c`;
38 decoded instructions over 129 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x141ffb` (inside `0x141e04`), `0x1420fd` (inside `0x141e04`), `0x14210a` (inside `0x141e04`), `0x142158` (inside `0x141e04`), `0x142197` (inside `0x141e04`), `0x1421c0` (inside `0x141e04`), `0x142224` (inside `0x141e04`), `0x142244` (inside `0x141e04`), `0x14225e` (inside `0x141e04`), `0x142275` (inside `0x141e04`), `0x14228c` (inside `0x141e04`), `0x1422a7` (inside `0x141e04`), `0x142482` (inside `0x1422c3`), `0x1425d3` (inside `0x1422c3`), `0x142631` (inside `0x1422c3`), `0x14264d` (inside `0x1422c3`).

`TRANSLATION_TABLE::SetPosition` rejects an index with
`TRANSLATION_TABLE::SetPosition bad index: %d, must be [0,%d)`, the same half-open bound.
Three callers are recorded, all inside `0x141e04`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2119ec` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2119f9` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\utility\animtypes.cpp` at `0x11bc82c`
- `Sun Apr 28 19:14:59 2019` at `0x11bc890`
- `TRANSLATION_TABLE::SetPosition bad index: %d, must be [0,%d)` at `0x11bc8ec`

#### `0x211a10` — translation_get_position_guard (115 bytes)

Inventory name `FUN_00ff1a10`; body SHA-256 `cc9a392e4168e544cdaa33d2af9c3373f6bad8d5bb1e703e562b69ccad677568`;
34 decoded instructions over 115 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x142211` (inside `0x141e04`), `0x14222e` (inside `0x141e04`), `0x14224e` (inside `0x141e04`), `0x142268` (inside `0x141e04`), `0x14227f` (inside `0x141e04`), `0x142296` (inside `0x141e04`), `0x14261d` (inside `0x1422c3`), `0x142639` (inside `0x1422c3`), `0x210db7` (inside `0x210d9c`), `0x210f8d` (inside `0x210f34`), `0x211010` (inside `0x210fbb`), `0x211093` (inside `0x21103e`), `0x2114f0` (inside `0x2114e3`), `0x21159e` (inside `0x211515`), `0x2115ab` (inside `0x211515`), `0x2115d5` (inside `0x211515`), `0x21160f` (inside `0x211515`), `0x211647` (inside `0x211515`), `0x211671` (inside `0x211515`), `0x211754` (inside `0x211515`).

`TRANSLATION_TABLE::GetPosition` rejects the same way,
`TRANSLATION_TABLE::GetPosition bad index: %d, must be [0,%d)`. Three callers are recorded,
inside `0x141e04`, and the interpolation body calls it five times.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x211a64` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x211a71` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\utility\animtypes.cpp` at `0x11bc82c`
- `Sun Apr 28 19:14:59 2019` at `0x11bc890`
- `TRANSLATION_TABLE::GetPosition bad index: %d, must be [0,%d)` at `0x11bc8ac`

### binaryheadersloadsavevisitor.cpp

#### `0x214669` — binary_header_checksum (224 bytes)

Inventory name `FUN_00ff4669`; body SHA-256 `4b8fdf1557c04a46ff19b38a4267d2c2c970cb7ad4950b7fdb91fdead39d305a`;
78 decoded instructions over 224 bytes;
3 direct and 0 indirect call sites.

Direct callers: `0x2147ce` (inside `0x2147c3`), `0x2147e6` (inside `0x2147d7`), `0x21480f` (inside `0x214800`), `0x214838` (inside `0x214829`), `0x214861` (inside `0x214852`), `0x2148bc` (inside `0x21487b`), `0x214933` (inside `0x214927`), `0x214959` (inside `0x21493c`), `0x214974` (inside `0x21493c`), `0x214985` (inside `0x21493c`), `0x21499e` (inside `0x21493c`), `0x2149c5` (inside `0x21493c`), `0x2149e9` (inside `0x2149dd`), `0x214a1d` (inside `0x2149f2`), `0x214a32` (inside `0x2149f2`), `0x214a44` (inside `0x2149f2`), `0x214a56` (inside `0x2149f2`), `0x214a68` (inside `0x2149f2`), `0x214a7a` (inside `0x2149f2`), `0x214a8c` (inside `0x2149f2`), `0x214a9e` (inside `0x2149f2`), `0x214ab0` (inside `0x2149f2`), `0x214ad6` (inside `0x2149f2`), `0x214aed` (inside `0x2149f2`), `0x214b02` (inside `0x2149f2`), `0x214b2e` (inside `0x2149f2`), `0x214b40` (inside `0x2149f2`), `0x214b52` (inside `0x2149f2`), `0x214b64` (inside `0x2149f2`), `0x214b7f` (inside `0x2149f2`), `0x214b8e` (inside `0x2149f2`), `0x214bc0` (inside `0x214bb4`), `0x214c1b` (inside `0x214bc9`), `0x214c30` (inside `0x214bc9`), `0x214c65` (inside `0x214bc9`), `0x214c8b` (inside `0x214c7f`), `0x214ca0` (inside `0x214c94`), `0x214cd2` (inside `0x214ca9`), `0x214d34` (inside `0x214ca9`), `0x214d6b` (inside `0x214d55`), `0x214d80` (inside `0x214d74`), `0x214d95` (inside `0x214d89`), `0x214daa` (inside `0x214d9e`), `0x214dbf` (inside `0x214db3`), `0x214dd4` (inside `0x214dc8`), `0x214de9` (inside `0x214ddd`), `0x214dfe` (inside `0x214df2`), `0x214e13` (inside `0x214e07`), `0x214e28` (inside `0x214e1c`).

The binary header check. It verifies the record and reports a short or mismatched read with
`SAVEGAME CORRUPT AT OFFSET %d. Game stability may be compromised` at tag `0x306`, or the
offset-less `SAVEGAME CORRUPT. Game stability may be compromised`.
`ret 0x10` cleans four arguments and three callers are recorded, inside `0x2147c3`, `0x2147d7`
and `0x214800`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2146d0` | `0x74575` | memcpy | — |
| `0x214725` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x214734` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `SAVEGAME CORRUPT AT OFFSET %d. Game stability may be compromised` at `0x11bcf20`
- `e:\bigboat\bz2\source\utility\binaryheadersloadsavevisitor.cpp` at `0x11bcf64`
- `SAVEGAME CORRUPT. Game stability may be compromised` at `0x11bcfe0`

#### `0x214ca9` — binary_small_buffer_guard (172 bytes)

Inventory name `FUN_00ff4ca9`; body SHA-256 `c2bdc867fc34a7ef2763cd6145674aa73eb56a69af8cb0a5168d5854d05d3aa2`;
56 decoded instructions over 172 bytes;
4 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The small-buffer guard for a header record: `Trying to load into a small buffer (%d > %d).
FATAL ERROR.` at tag `0x1cb`, comparing the declared size against the buffer before reading.
It calls the header check `0x214669` twice, once on each path, and returns with `ret 0xc`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x214cd2` | `0x214669` | FUN_00ff4669 | — |
| `0x214d1c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x214d34` | `0x214669` | FUN_00ff4669 | — |
| `0x214d4c` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\utility\binaryheadersloadsavevisitor.cpp` at `0x11bcf64`
- `Trying to load into a small buffer (%d > %d). FATAL ERROR.` at `0x11bcfa4`

#### `0x214e31` — binary_header_corrupt_report (206 bytes)

Inventory name `FUN_00ff4e31`; body SHA-256 `b624d5944e978323f92f593b3577a8e13f6aeea7476f98a6c4a423113bd09f47`;
67 decoded instructions over 206 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x214b16` (inside `0x2149f2`).

The corrupt-header reporter: the same two literals as the header check, with the offset form
at tag `0x177`. One caller is recorded, inside `0x2149f2`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x214edd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x214ee9` | `0x217b9b` | FUN_00ff7b9b | [T-321-0x217b9b-FUN_00ff7b9b.md](T-321-0x217b9b-FUN_00ff7b9b.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `SAVEGAME CORRUPT AT OFFSET %d. Game stability may be compromised` at `0x11bcf20`
- `e:\bigboat\bz2\source\utility\binaryheadersloadsavevisitor.cpp` at `0x11bcf64`
- `SAVEGAME CORRUPT. Game stability may be compromised` at `0x11bcfe0`

#### `0x215522` — binary_recursive_guard (135 bytes)

Inventory name `FUN_00ff5522`; body SHA-256 `88cf7d1dbdc595f67e0ac8e79f44ecd21c6d4db5d7b01e6a094f8cb84602a666`;
34 decoded instructions over 135 bytes;
5 direct and 0 indirect call sites.

Direct callers: `0x21b346` (inside `0x21b309`).

The binary recursion guard: `Recursive loadsave not allowed` with the flag at `0x12a2e34`,
reached from a site inside `0x21b309`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x215529` | `0x739f5` | __EH_prolog3 | — |
| `0x215538` | `0x21a3be` | FUN_00ffa3be | [T-296-0x21a3be-FUN_00ffa3be.md](T-296-0x21a3be-FUN_00ffa3be.md) |
| `0x215585` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x215591` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2155a1` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `Recursive loadsave not allowed` at `0x11bcd30`
- `e:\bigboat\bz2\source\utility\binaryheadersloadsavevisitor.cpp` at `0x11bcf64`

### binaryloadsavevisitor.cpp

#### `0x215baf` — binary_small_buffer_entry (170 bytes)

Inventory name `FUN_00ff5baf`; body SHA-256 `a8385d756b811489b5247bc56e6a4b793d5b0513325564dcafdaada29cb36572`;
55 decoded instructions over 170 bytes;
3 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The binary small-buffer entry: `Trying to load into a small buffer (%d > %d). FATAL ERROR.`
at tag `0x22c`, dispatching to `0x215e36` and `0x215c8e` and returning with `ret 0xc`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x215bc1` | `0x215e36` | FUN_00ff5e36 | [T-331-0x215e36-FUN_00ff5e36.md](T-331-0x215e36-FUN_00ff5e36.md) |
| `0x215be6` | `0x215c8e` | FUN_00ff5c8e | [T-331-0x215c8e-FUN_00ff5c8e.md](T-331-0x215c8e-FUN_00ff5c8e.md) |
| `0x215c44` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `Trying to load into a small buffer (%d > %d). FATAL ERROR.` at `0x11bcfa4`
- `e:\bigboat\bz2\source\utility\binaryloadsavevisitor.cpp` at `0x11bd10c`

#### `0x215eb2` — binary_load_guard (97 bytes)

Inventory name `FUN_00ff5eb2`; body SHA-256 `f31100563f9d97b4349f65c5fa2093971a538953d29b8a61416d833664772e2d`;
23 decoded instructions over 97 bytes;
1 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The binary load guard: `Load overflow. Load %d bytes, max=%d` at tag `0x1b7`, comparing the
requested count against the buffer limit read from `[esi + 0x20]`. `ret 4` cleans one
argument.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x215efd` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `Load overflow. Load %d bytes, max=%d` at `0x11bcbbc`
- `e:\bigboat\bz2\source\utility\binaryloadsavevisitor.cpp` at `0x11bd10c`

#### `0x216317` — binary_string_length_guard (188 bytes)

Inventory name `FUN_00ff6317`; body SHA-256 `e81b695da385fff9a7c8b27431ce9ebe7de02247ca7ec33c22a04860773de421`;
62 decoded instructions over 188 bytes;
4 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The string-length guard: `Len too long for '%s'` at tag `0x118`, with `0x100` (256) as the
bound and offset `0x118` as the length field it checks. `ret 8` cleans two arguments.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x216332` | `0x2165b0` | FUN_00ff65b0 | [T-332-0x2165b0-FUN_00ff65b0.md](T-332-0x2165b0-FUN_00ff65b0.md) |
| `0x21638c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2163ab` | `0x2165b0` | FUN_00ff65b0 | [T-332-0x2165b0-FUN_00ff65b0.md](T-332-0x2165b0-FUN_00ff65b0.md) |
| `0x2163c3` | `0x216408` | FUN_00ff6408 | [T-332-0x216408-FUN_00ff6408.md](T-332-0x216408-FUN_00ff6408.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `Len too long for '%s'` at `0x11bd0f4`
- `e:\bigboat\bz2\source\utility\binaryloadsavevisitor.cpp` at `0x11bd10c`

#### `0x216637` — binary_save_guard (100 bytes)

Inventory name `FUN_00ff6637`; body SHA-256 `21ccd938502b5a21abb976e2fbaae068655e0f67a3d47d767843ebebc0f720db`;
23 decoded instructions over 100 bytes;
1 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The binary save guard: `Save overflow. Saved %d bytes, max=%d` at tag `0x10`, accumulating
through `0x16bb688` with the length at `[esi + 0x10]`. `ret 4` cleans one argument.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x216685` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `Save overflow. Saved %d bytes, max=%d` at `0x11bcd94`
- `e:\bigboat\bz2\source\utility\binaryloadsavevisitor.cpp` at `0x11bd10c`

#### `0x2166ba` — binary_recursive_entry (141 bytes)

Inventory name `FUN_00ff66ba`; body SHA-256 `a50c55935bde71e57b62d219a424421edb87b1bb21d937935a55b9bd349a734a`;
32 decoded instructions over 141 bytes;
5 direct and 0 indirect call sites.

Direct callers: `0x192593` (inside `0x19256c`), `0x1927fd` (inside `0x1927c4`), `0x1ed393` (inside `0x1ed2f9`), `0x21b399` (inside `0x21b309`).

The binary recursion entry: `Recursive loadsave not allowed` at tag `0x11bd148`, flag
`0x12a2e34`, returning with `ret 8` (two arguments). Three callers are recorded, inside
`0x19256c`, `0x1927c4` and `0x1ed2f9`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2166c1` | `0x739f5` | __EH_prolog3 | — |
| `0x2166d0` | `0x21a3be` | FUN_00ffa3be | [T-296-0x21a3be-FUN_00ffa3be.md](T-296-0x21a3be-FUN_00ffa3be.md) |
| `0x216722` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21672e` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x21673f` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `Recursive loadsave not allowed` at `0x11bcd30`
- `e:\bigboat\bz2\source\utility\binaryloadsavevisitor.cpp` at `0x11bd10c`

### cmdline.cpp

#### `0x216844` — cmdline_log_file (312 bytes)

Inventory name `FUN_00ff6844`; body SHA-256 `c28808a70ba1725115b865b35e4bd69a2c0a02b80ba0b0f3747ca1058033e9d5`;
82 decoded instructions over 312 bytes;
5 direct and 4 indirect call sites.

Direct callers: `0x217923` (inside `0x2175f6`).

Creates the command-line log file: it opens the path and refuses with
`Uhoh - could not create '%s'. Error = %d`, using the 272-byte (`0x110`) frame and the three
path buffers at `0x12619a0`, `0x1261fb8` and `0x12623c8`.
One caller is recorded, inside `0x2175f6`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2168c6` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x2168dc` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x2168e6` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x216951` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x216975` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\utility\cmdline.cpp` at `0x11bd290`
- `Uhoh - could not create '%s'. Error = %d` at `0x11bd328`

#### `0x2175f6` — cmdline_parse (1,045 bytes)

Inventory name `FUN_00ff75f6`; body SHA-256 `0fab9edbcd0b493041a5430f5cd657e29012392e8f2bb902bdcfb8a1dd47dbf7`;
273 decoded instructions over 1,045 bytes;
20 direct and 14 indirect call sites.

Direct callers: `0x7194d` (inside `0x711e1`), `0x71957` (inside `0x711e1`), `0xfc951` (inside `0xfc76a`).

The command-line parser. It walks the argument vector, logging each accepted token as
`Commandline param (%d/%d): '%s'`, and falls back to the log name `Battlezone_temp.log`.
The 2,080-byte (`0x820`) frame holds the vector at `0x12a23ba`, the count at `0x11331f8` and
the switches `0x400`, `0x100` and `0x804`; `0x216844` creates the log it writes to.
Three callers are recorded, inside `0x711e1` and `0xfc76a`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x217609` | `0x32e06a` | FUN_0110e06a | [T-260-0x32e06a-FUN_0110e06a.md](T-260-0x32e06a-FUN_0110e06a.md) |
| `0x21765c` | `0x7458d` | memset | — |
| `0x2176f2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21783a` | `0x21cf5e` | FUN_00ffcf5e | [T-508-0x21cf5e-FUN_00ffcf5e.md](T-508-0x21cf5e-FUN_00ffcf5e.md) |
| `0x217848` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x21785a` | `0x21697c` | FUN_00ff697c | [KEY-GATED-COMMAND-DISPATCHER.md](KEY-GATED-COMMAND-DISPATCHER.md) |
| `0x217923` | `0x216844` | FUN_00ff6844 | — |
| `0x21794f` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x21795b` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x21796d` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x217979` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x21798b` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x217997` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x2179a9` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x2179b5` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x2179ca` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x2179d6` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x2179e8` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x2179f4` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x217a04` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\utility\cmdline.cpp` at `0x11bd290`
- `Battlezone_temp.log` at `0x11bd314`
- `Commandline param (%d/%d): '%s'` at `0x11bd358`

### labelmap.cpp

#### `0x21d130` — labelmap_load (1,697 bytes)

Inventory name `FUN_00ffd130`; body SHA-256 `8f399f5a654ff408973834cd97a14e4daf6e19073ca39f643f59eb784959f22b`;
509 decoded instructions over 1,697 bytes;
50 direct and 11 indirect call sites.

Direct callers: `0x21d846` (inside `0x21d7d2`), `0x21db41` (inside `0x21db12`).

The label-map loader. It opens the map file and reports `No %s file found`, working from a
496-byte (`0x1f0`) frame with offsets `0x1d4` and the map object `0x1127a2b`.
Two callers are recorded, inside `0x21d7d2` and `0x21db12`.

Final instruction `call 0xe0753e` is a tail call.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21d13c` | `0x338d38` | __EH_prolog3_GS_align | — |
| `0x21d144` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x21d190` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21d1a4` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x21d1e1` | `0x7458d` | memset | — |
| `0x21d1f0` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x21d208` | `0x38bec` | FUN_00e18bec | [T-330-0x38bec-FUN_00e18bec.md](T-330-0x38bec-FUN_00e18bec.md) |
| `0x21d213` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x21d219` | `0x72ea4` | free | — |
| `0x21d258` | `0x26007` | FUN_00e06007 | — |
| `0x21d284` | `0x26007` | FUN_00e06007 | — |
| `0x21d2dc` | `0x33cf7` | FUN_00e13cf7 | [T-333-0x33cf7-FUN_00e13cf7.md](T-333-0x33cf7-FUN_00e13cf7.md) |
| `0x21d2e5` | `0x1856d` | operator= | — |
| `0x21d2f0` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x21d344` | `0x7458d` | memset | — |
| `0x21d354` | `0x25a2d` | FUN_00e05a2d | [T-311-0x25a2d-FUN_00e05a2d.md](T-311-0x25a2d-FUN_00e05a2d.md) |
| `0x21d38a` | `0x39486` | FUN_00e19486 | [T-330-0x39486-FUN_00e19486.md](T-330-0x39486-FUN_00e19486.md) |
| `0x21d39b` | `0x3923f` | FUN_00e1923f | — |
| `0x21d3ab` | `0x26007` | FUN_00e06007 | — |
| `0x21d3e8` | `0x33cf7` | FUN_00e13cf7 | [T-333-0x33cf7-FUN_00e13cf7.md](T-333-0x33cf7-FUN_00e13cf7.md) |
| `0x21d3f1` | `0x1856d` | operator= | — |
| `0x21d3fc` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x21d4cd` | `0x33cf7` | FUN_00e13cf7 | [T-333-0x33cf7-FUN_00e13cf7.md](T-333-0x33cf7-FUN_00e13cf7.md) |
| `0x21d4d6` | `0x1856d` | operator= | — |
| `0x21d4e1` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x21d525` | `0x38d73` | FUN_00e18d73 | [T-524-0x38d73-FUN_00e18d73.md](T-524-0x38d73-FUN_00e18d73.md) |
| `0x21d53b` | `0x3835d` | FUN_00e1835d | [T-542-0x3835d-FUN_00e1835d.md](T-542-0x3835d-FUN_00e1835d.md) |
| `0x21d597` | `0x3835d` | FUN_00e1835d | [T-542-0x3835d-FUN_00e1835d.md](T-542-0x3835d-FUN_00e1835d.md) |
| `0x21d5c2` | `0x38d73` | FUN_00e18d73 | [T-524-0x38d73-FUN_00e18d73.md](T-524-0x38d73-FUN_00e18d73.md) |
| `0x21d5d5` | `0x3835d` | FUN_00e1835d | [T-542-0x3835d-FUN_00e1835d.md](T-542-0x3835d-FUN_00e1835d.md) |
| `0x21d614` | `0x39d70` | FUN_00e19d70 | [T-620-0x39d70-FUN_00e19d70.md](T-620-0x39d70-FUN_00e19d70.md) |
| `0x21d636` | `0x1856d` | operator= | — |
| `0x21d642` | `0x18536` | FID_conflict:operator= | [T-337-0x18536-FID_conflict_operator_.md](T-337-0x18536-FID_conflict_operator_.md) |
| `0x21d65b` | `0x38d4e` | FUN_00e18d4e | [T-333-0x38d4e-FUN_00e18d4e.md](T-333-0x38d4e-FUN_00e18d4e.md) |
| `0x21d674` | `0x21dac4` | FUN_00ffdac4 | [T-337-0x21dac4-FUN_00ffdac4.md](T-337-0x21dac4-FUN_00ffdac4.md) |
| `0x21d68e` | `0x382e4` | FUN_00e182e4 | [T-337-0x382e4-FUN_00e182e4.md](T-337-0x382e4-FUN_00e182e4.md) |
| `0x21d6bf` | `0x39d0b` | FUN_00e19d0b | [T-338-0x39d0b-FUN_00e19d0b.md](T-338-0x39d0b-FUN_00e19d0b.md) |
| `0x21d6cc` | `0x398f5` | FUN_00e198f5 | [T-573-0x398f5-FUN_00e198f5.md](T-573-0x398f5-FUN_00e198f5.md) |
| `0x21d6f4` | `0x39690` | FUN_00e19690 | [T-330-0x39690-FUN_00e19690.md](T-330-0x39690-FUN_00e19690.md) |
| `0x21d724` | `0x397c2` | FUN_00e197c2 | [T-331-0x397c2-FUN_00e197c2.md](T-331-0x397c2-FUN_00e197c2.md) |
| `0x21d72c` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x21d734` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x21d73f` | `0x15749` | FUN_00df5749 | [T-273-0x15749-FUN_00df5749.md](T-273-0x15749-FUN_00df5749.md) |
| `0x21d757` | `0x38d18` | FUN_00e18d18 | [T-333-0x38d18-FUN_00e18d18.md](T-333-0x38d18-FUN_00e18d18.md) |
| `0x21d782` | `0x26007` | FUN_00e06007 | — |
| `0x21d79e` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x21d7a7` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x21d7b2` | `0x38bbc` | FUN_00e18bbc | [T-547-0x38bbc-FUN_00e18bbc.md](T-547-0x38bbc-FUN_00e18bbc.md) |
| `0x21d7c6` | `0x338d13` | FUN_01118d13 | [T-396-0x338d13-FUN_01118d13.md](T-396-0x338d13-FUN_01118d13.md) |
| `0x21d7cc` | `0x2753e` | FUN_00e0753e | [T-549-0x2753e-FUN_00e0753e.md](T-549-0x2753e-FUN_00e0753e.md) |

Referenced strings (exact):

- `Sun Feb 25 22:01:34 2018` at `0x118b598`
- `No %s file found` at `0x11be154`
- `e:\bigboat\bz2\source\utility\labelmap.cpp` at `0x11be168`

### localizewin.cpp

#### `0x21dbc8` — system_language_probe (566 bytes)

Inventory name `FUN_00ffdbc8`; body SHA-256 `34943a9a4ae2fd94b567bc6e56eee77028cb8737615af0862ce41ea272d46e63`;
154 decoded instructions over 566 bytes;
6 direct and 8 indirect call sites.

Direct callers: `0x21db9a` (inside `0x21db9a`).

The system-language probe. It logs `System Language Preference %d:%ls` and reports when the
preference is not supported -- `System Language Preferences not supported, Auto will use
ENGLISH` -- with `Supported System Language Preference is GERMAN` as the one explicitly
supported case named in the literals.
The language slots are `0x1133200`, `0x1133934` and `0x1133938`; the body ends with `jmp
0xffdd19` inside its own span, and it is its own recorded caller at `0x21db9a`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21dc03` | `0x73ae0` | __alloca_probe_16 | — |
| `0x21dc75` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21dd43` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21dd58` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x21dd97` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21dddb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `System Language Preference %d:%ls` at `0x11be260`
- `e:\bigboat\bz2\source\utility\localizewin.cpp` at `0x11be284`
- `Supported System Language Preference is ENGLISH` at `0x11be2b4`
- `Supported System Language Preference is FRENCH` at `0x11be2ec`
- `Supported System Language Preference is GERMAN` at `0x11be324`
- `System Language Preferences not supported, Auto will use ENGLISH` at `0x11be360`

### luamanager.cpp

#### `0x21def2` — lua_panic_handler (86 bytes)

Inventory name `FUN_00ffdef2`; body SHA-256 `961f20a7315560105da96b1a66730df3ab68277f0d6790169a4e2037b947d691`;
19 decoded instructions over 86 bytes;
1 direct and 1 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The Lua panic handler: `PANIC: unprotected error in call to Lua API (%s)`, called with a null
status argument. No direct caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21df3c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Thu Apr 27 16:04:46 2017` at `0x11b68c4`
- `e:\bigboat\bz2\source\utility\luamanager.cpp` at `0x11be3a4`
- `PANIC: unprotected error in call to Lua API (%s)` at `0x11be3dc`

#### `0x21e08b` — lua_file_loader (325 bytes)

Inventory name `FUN_00ffe08b`; body SHA-256 `002495ab7e4a02d851762b4a20d69d89a9c6545193b9ba8e343aaea8f11557c0`;
104 decoded instructions over 325 bytes;
7 direct and 6 indirect call sites.

Direct callers: `0x11df03` (inside `0x11ded8`), `0x11e223` (inside `0x11e1f8`), `0x21de86` (inside `0x21de56`), `0x28d9ac` (inside `0x28d836`).

The Lua file loader: it resolves the script and reports `Lua file '%s' not found`, then
compiles through `0x6502c` / `0x65126` with the reader `0x72e9b` and the cleanup `0x651f3`.
Three callers are recorded, inside `0x11ded8`, `0x11e1f8` and `0x21de56`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21e0a6` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x21e0ea` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21e0f4` | `0x65126` | FUN_00e45126 | [T-335-0x65126-FUN_00e45126.md](T-335-0x65126-FUN_00e45126.md) |
| `0x21e115` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0x21e138` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0x21e1ad` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x21e1c1` | `0x72ea4` | free | — |

Referenced strings (exact):

- `Thu Apr 27 16:04:46 2017` at `0x11b68c4`
- `e:\bigboat\bz2\source\utility\luamanager.cpp` at `0x11be3a4`
- `Lua file '%s' not found` at `0x11be454`

### menu.cpp

#### `0x21f8b0` — menu_read (2,252 bytes)

Inventory name `FUN_00fff8b0`; body SHA-256 `bf89d3702b0787e8805832ecc1b4ef91c16778253c48b91b7b7cd084ddccdd9d`;
491 decoded instructions over 2,252 bytes;
17 direct and 3 indirect call sites.

Direct callers: `0x1012ce` (inside `0x10129b`), `0x11ef92` (inside `0x11eec8`), `0x11f984` (inside `0x11f8fc`), `0x21f486` (inside `0x21f45e`).

The menu reader. It parses the user interface definition and refuses a broken prefs file with
`Invalid prefs file \"%s/%s\"`, using offsets `0x4590`, `0x4594`, `0x4598`, `0x45a4`, `0x45a8`
and `0x45ac` inside a 1,760-byte frame.
The shell hooks are `0x32ef82`, `0x32f078`, `0x32f240` and `0x32f29f`; `ret 8` cleans two
arguments and three callers are recorded, inside `0x10129b`, `0x11eec8` and `0x11f8fc`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x21f8c6` | `0x74530` | __alloca_probe | — |
| `0x21f933` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x21f95d` | `0x32ef82` | FUN_0110ef82 | [T-181-0x32ef82-FUN_0110ef82.md](T-181-0x32ef82-FUN_0110ef82.md) |
| `0x21f97b` | `0x32f240` | FUN_0110f240 | [T-181-0x32f240-FUN_0110f240.md](T-181-0x32f240-FUN_0110f240.md) |
| `0x21f9b8` | `0x32f240` | FUN_0110f240 | [T-181-0x32f240-FUN_0110f240.md](T-181-0x32f240-FUN_0110f240.md) |
| `0x21f9d6` | `0x32f240` | FUN_0110f240 | [T-181-0x32f240-FUN_0110f240.md](T-181-0x32f240-FUN_0110f240.md) |
| `0x21fa1d` | `0x32f240` | FUN_0110f240 | [T-181-0x32f240-FUN_0110f240.md](T-181-0x32f240-FUN_0110f240.md) |
| `0x21fce3` | `0x32f078` | FUN_0110f078 | [FILESYS-CREATE-WIDE-0x32f078.md](FILESYS-CREATE-WIDE-0x32f078.md) |
| `0x21fcf6` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x21fd1e` | `0x32f240` | FUN_0110f240 | [T-181-0x32f240-FUN_0110f240.md](T-181-0x32f240-FUN_0110f240.md) |
| `0x21fd34` | `0x74575` | memcpy | — |
| `0x22000a` | `0x32f240` | FUN_0110f240 | [T-181-0x32f240-FUN_0110f240.md](T-181-0x32f240-FUN_0110f240.md) |
| `0x220023` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x220134` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x220142` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x220155` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x220173` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\utility\menu.cpp` at `0x11be48c`
- `Tue Mar 27 00:02:15 2018` at `0x11be4b4`
- `Invalid prefs file "%s/%s"` at `0x11be658`

#### `0x2201b7` — menu_write_prefs (980 bytes)

Inventory name `FUN_010001b7`; body SHA-256 `1dd2ee488ab1814975e1058e14157e9526ac0d6473226933d66c8c4117c960f5`;
238 decoded instructions over 980 bytes;
23 direct and 6 indirect call sites.

Direct callers: `0xfedae` (inside `0xfed77`), `0x220191` (inside `0x22017c`), `0x220199` (inside `0x22017c`).

Writes the user preferences. Four failures are named:
`Unable to create prefs directory \"%s\"`, `Unable to write prefs file \"%s/%s\"`,
`Unable to write default prefs file \"%s\"` and `UserPrefs file save, failed`.
The 1,088-byte (`0x440`) frame keeps offsets `0x434`, `0x438`, `0x43c` and `0x440`, the
default-file path comes from `0x12619a0`, and three callers are recorded, inside `0xfed77`,
`0x22017c` and a second site in the same owner.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2201c1` | `0x73a29` | __EH_prolog3_GS | — |
| `0x220204` | `0xaf2c` | FUN_00deaf2c | [T-379-0xaf2c-FUN_00deaf2c.md](T-379-0xaf2c-FUN_00deaf2c.md) |
| `0x220225` | `0x32f453` | FUN_0110f453 | [T-506-0x32f453-FUN_0110f453.md](T-506-0x32f453-FUN_0110f453.md) |
| `0x220234` | `0x64275` | FUN_00e44275 | [T-488-0x64275-FUN_00e44275.md](T-488-0x64275-FUN_00e44275.md) |
| `0x2202a8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2202c9` | `0x32f46b` | FUN_0110f46b | [T-539-0x32f46b-FUN_0110f46b.md](T-539-0x32f46b-FUN_0110f46b.md) |
| `0x2202dd` | `0x32f4af` | FUN_0110f4af | [T-532-0x32f4af-FUN_0110f4af.md](T-532-0x32f4af-FUN_0110f4af.md) |
| `0x2202eb` | `0x32efd0` | FUN_0110efd0 | [T-181-0x32efd0-FUN_0110efd0.md](T-181-0x32efd0-FUN_0110efd0.md) |
| `0x220301` | `0x32f026` | FUN_0110f026 | [T-181-0x32f026-FUN_0110f026.md](T-181-0x32f026-FUN_0110f026.md) |
| `0x220321` | `0x32ef82` | FUN_0110ef82 | [T-181-0x32ef82-FUN_0110ef82.md](T-181-0x32ef82-FUN_0110ef82.md) |
| `0x2203d8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2203ff` | `0x32f46b` | FUN_0110f46b | [T-539-0x32f46b-FUN_0110f46b.md](T-539-0x32f46b-FUN_0110f46b.md) |
| `0x220417` | `0x32f4af` | FUN_0110f4af | [T-532-0x32f4af-FUN_0110f4af.md](T-532-0x32f4af-FUN_0110f4af.md) |
| `0x22042c` | `0x32f078` | FUN_0110f078 | [FILESYS-CREATE-WIDE-0x32f078.md](FILESYS-CREATE-WIDE-0x32f078.md) |
| `0x22049b` | `0x32f2d0` | FUN_0110f2d0 | [T-181-0x32f2d0-FUN_0110f2d0.md](T-181-0x32f2d0-FUN_0110f2d0.md) |
| `0x2204ba` | `0x32f2d0` | FUN_0110f2d0 | [T-181-0x32f2d0-FUN_0110f2d0.md](T-181-0x32f2d0-FUN_0110f2d0.md) |
| `0x2204e9` | `0x32f2d0` | FUN_0110f2d0 | [T-181-0x32f2d0-FUN_0110f2d0.md](T-181-0x32f2d0-FUN_0110f2d0.md) |
| `0x220507` | `0x32f2d0` | FUN_0110f2d0 | [T-181-0x32f2d0-FUN_0110f2d0.md](T-181-0x32f2d0-FUN_0110f2d0.md) |
| `0x220519` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x220533` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x220571` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x22057e` | `0x32f29f` | FUN_0110f29f | [T-475-0x32f29f-FUN_0110f29f.md](T-475-0x32f29f-FUN_0110f29f.md) |
| `0x220583` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\utility\menu.cpp` at `0x11be48c`
- `Tue Mar 27 00:02:15 2018` at `0x11be4b4`
- `Unable to write default prefs file "%s"` at `0x11be630`
- `Unable to write prefs file "%s/%s"` at `0x11be674`
- `Unable to create prefs directory "%s"` at `0x11be698`
- `UserPrefs file save, failed` at `0x11be6c0`

### timemanager.cpp

#### `0x222563` — time_manager_init (347 bytes)

Inventory name `FUN_01002563`; body SHA-256 `4b8f3213a637410b49563abaf6a014ce294a5d060facd8ec621fd448ada62bac`;
100 decoded instructions over 347 bytes;
5 direct and 3 indirect call sites.

Direct callers: `0x222b4d` (inside `0x222b2d`).

Time-manager initialisation. It queries the high-precision timer and refuses to run without
one: `ERROR: BZ2 requires a CPU w/ a high-precision timer. QueryPerformanceFrequency()
failed. :(`.
The frequency and counter live at `0x1133640` and `0x1133208`; `0x222c41` continues the setup
and `ret` closes it. One caller is recorded, inside `0x222b2d`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2225ca` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2225d6` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x2225e3` | `0x73e60` | FUN_00e53e60 | [T-494-0x73e60-FUN_00e53e60.md](T-494-0x73e60-FUN_00e53e60.md) |
| `0x222688` | `0x222c41` | FUN_01002c41 | [T-337-0x222c41-FUN_01002c41.md](T-337-0x222c41-FUN_01002c41.md) |
| `0x2226b5` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Sun Feb 25 22:01:34 2018` at `0x118b598`
- `e:\bigboat\bz2\source\utility\timemanager.cpp` at `0x11bea28`
- `ERROR: BZ2 requires a CPU w/ a high-precision timer. QueryPerformanceFrequency() failed. :(` at `0x11bea68`

#### `0x222b5d` — time_resume (124 bytes)

Inventory name `FUN_01002b5d`; body SHA-256 `0bfa248b1c4d46a24a2fa0d60a75f1163db12232b47a06b2fd7494d62df132ab`;
29 decoded instructions over 124 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0xfc44d` (inside `0xfc418`), `0x1197ca`, `0x119b1d` (inside `0x119ae7`), `0x119c22`, `0x119cec` (inside `0x119cb8`), `0x11db9b`, `0x124133` (inside `0x12368d`).

Resumes the clock: it restores the pause offset, logs `Resumed Time: %s` at tag `0x199`, and
recomputes through `0x222a6b`, `0x2227e3` and `0x22273e`.
Three callers are recorded, inside `0xfc418` and `0x119ae7`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x222b70` | `0x222a6b` | FUN_01002a6b | [T-182-0x222a6b-FUN_01002a6b.md](T-182-0x222a6b-FUN_01002a6b.md) |
| `0x222b77` | `0x2227e3` | FUN_010027e3 | [T-494-0x2227e3-FUN_010027e3.md](T-494-0x2227e3-FUN_010027e3.md) |
| `0x222b82` | `0x22273e` | FUN_0100273e | [T-335-0x22273e-FUN_0100273e.md](T-335-0x22273e-FUN_0100273e.md) |
| `0x222bca` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Feb 25 22:01:34 2018` at `0x118b598`
- `e:\bigboat\bz2\source\utility\timemanager.cpp` at `0x11bea28`
- `Resumed Time: %s` at `0x11beac4`

#### `0x222bd9` — time_pause (91 bytes)

Inventory name `FUN_01002bd9`; body SHA-256 `eb20f3cfd8a8fa9e338606690532b53c0ea0c0e3b8b63a8238e641a50c29ad7c`;
17 decoded instructions over 91 bytes;
1 direct and 0 indirect call sites.

Direct callers: `0xfc49e` (inside `0xfc418`), `0x118f38`, `0x119889`, `0x119be7`, `0x119cb2`, `0x119df0`, `0x11db12`, `0x12389e` (inside `0x12368d`).

Pauses the clock: it tests the paused byte at `[ecx + 0xd0]` first, logs `Paused Time: %s` at
tag `0x18c`, and returns with `ret 4`. Three callers are recorded, inside `0xfc418` plus two
sites with no named owner.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x222c28` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Feb 25 22:01:34 2018` at `0x118b598`
- `e:\bigboat\bz2\source\utility\timemanager.cpp` at `0x11bea28`
- `Paused Time: %s` at `0x11bea58`

### watchdogthread.cpp

#### `0x224c35` — watchdog_deadlock_report (654 bytes)

Inventory name `FUN_01004c35`; body SHA-256 `977e7a67d506fece8f6a9e478bfc4c8aa94a163140a91a4992fe52dfb22fc5e4`;
163 decoded instructions over 654 bytes;
16 direct and 7 indirect call sites.

Direct callers: `0x224f7a` (inside `0x224ec3`).

The watchdog's deadlock report. It prints
`Main thread (suspendThread count %d) seems deadlocked! Callstack of main thread:` and walks
the stacks through `0x22511f`, `0x29183c` and `0x29180c`, including the literal
`Callstack of Render Helper Thread skipped it is not started` for an unstarted helper.
The 812-byte (`0x32c`) frame keeps the thread handles at `0x126350c`, `0x1133218` and
`0x113321c`; `ret` closes it and one caller is recorded, inside `0x224ec3`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x224c3f` | `0x73a29` | __EH_prolog3_GS | — |
| `0x224c6e` | `0x22511f` | FUN_0100511f | — |
| `0x224d13` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x224d2e` | `0x1562a` | FUN_00df562a | [T-529-0x1562a-FUN_00df562a.md](T-529-0x1562a-FUN_00df562a.md) |
| `0x224d49` | `0x29183c` | FUN_0107183c | [STACK-WALKER-0x29183c.md](STACK-WALKER-0x29183c.md) |
| `0x224d58` | `0x29180c` | FUN_0107180c | [T-515-0x29180c-FUN_0107180c.md](T-515-0x29180c-FUN_0107180c.md) |
| `0x224d9d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x224dfe` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x224e2c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x224e47` | `0x1562a` | FUN_00df562a | [T-529-0x1562a-FUN_00df562a.md](T-529-0x1562a-FUN_00df562a.md) |
| `0x224e6b` | `0x29183c` | FUN_0107183c | [STACK-WALKER-0x29183c.md](STACK-WALKER-0x29183c.md) |
| `0x224e7a` | `0x29180c` | FUN_0107180c | [T-515-0x29180c-FUN_0107180c.md](T-515-0x29180c-FUN_0107180c.md) |
| `0x224ea3` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x224eae` | `0x225239` | FUN_01005239 | [T-644-0x225239-FUN_01005239.md](T-644-0x225239-FUN_01005239.md) |
| `0x224eb8` | `0x225298` | FUN_01005298 | [T-538-0x225298-FUN_01005298.md](T-538-0x225298-FUN_01005298.md) |
| `0x224ebd` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\utility\watchdogthread.cpp` at `0x11bed70`
- `Main thread (suspendThread count %d) seems deadlocked! Callstack of main thread:` at `0x11bedb8`
- `Callstack of Render Helper Thread (0x%08X, entry 0x%08X), toThread(0x%08X, entry 0x%08X), toMain(0x%08X, entry 0x%08X) skipped as it seems to have exited` at `0x11bee18`
- `Callstack of Render Helper Thread skipped it is not started` at `0x11beeb4`
- `Callstack of Render Helper (suspendThread count %d) Thread (0x%08X), toThread(0x%08X), toMain(0x%08X):` at `0x11beef0`

#### `0x22511f` — watchdog_late_check (282 bytes)

Inventory name `FUN_0100511f`; body SHA-256 `06373f0a1909139aa100115de15c01074d1a7f7eec6e3e80cc1b2ec7aefae79b`;
96 decoded instructions over 282 bytes;
1 direct and 1 indirect call sites.

Direct callers: `0x224c6e` (inside `0x224c35`).

The watchdog's lateness check: `Watchdog uhoh - seems to be %d ms late, will bite at %d.
Checking %d`, with `0x30d4` (12,500) and `0x61a8` (25,000) as the two millisecond bounds.
`ret 4` cleans one argument and one caller is recorded, inside `0x224c35`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x22520d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `Watchdog uhoh - seems to be %d ms late, will bite at %d. Checking %d` at `0x11bed28`
- `e:\bigboat\bz2\source\utility\watchdogthread.cpp` at `0x11bed70`

## Limits

- Module binding is a lower bound: utility code without a utility __FILE__ reference is outside this scope.
- The module closes at fifty procedures; the nine ASCII writer thunks share a tail and are counted as bodies, not as one.
- The load-save format is described only where a body's literals and bounds establish it.
- No body was executed; the heap bounds, overflow limits and timing constants are static readings.

<!-- procedure-contracts:0x2f699 0x368b9 0x36947 0x36a68 0x36b8c 0x36cb0 0x36dd3 0x36ef8 0x3701b 0x37109 0x371f4 0x3ea5b 0x211515 0x211917 0x21198f 0x211a10 0x2131de 0x2132f3 0x213436 0x213548 0x213776 0x21387e 0x213b26 0x213bf9 0x213d1e 0x213e5f 0x213f8d 0x214062 0x214669 0x214ca9 0x214e31 0x215522 0x215baf 0x215eb2 0x216317 0x216637 0x2166ba 0x216844 0x2175f6 0x21d130 0x21dbc8 0x21def2 0x21e08b 0x21f8b0 0x2201b7 0x222563 0x222b5d 0x222bd9 0x224c35 0x22511f -->
