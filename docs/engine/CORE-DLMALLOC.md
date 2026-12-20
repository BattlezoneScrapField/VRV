# core/system/dlmalloc.cpp contracts: bins, chunk splits and heap growth

The [coverage ledger](COVERAGE.md) attributes a procedure to `core` when one of its instructions
references a `core` `__FILE__` string. The module has
**321 procedures / 184,906 bytes**.
This page contracts the **10 / 9,311 bytes** of
them bound to `system/dlmalloc.cpp`, so that file is fully covered while the module does not close here:
`16` procedures remain uncited elsewhere in `core`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| system/dlmalloc.cpp | 10 | 9,311 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x123c034` | 4 | `0x330a50`, `0x331181`, `0x331f1d`, `0x33250b` |
| `0x113308c` | 3 | `0x330a50`, `0x331181`, `0x33250b` |
| `0x11331c0` | 3 | `0x330a50`, `0x331181`, `0x33250b` |
| `0xb6d7830` | 3 | `0x330031`, `0x33212a`, `0x33250b` |
| `0xb6d7834` | 3 | `0x330031`, `0x33212a`, `0x33250b` |
| `0xb6d7838` | 3 | `0x330031`, `0x33212a`, `0x33250b` |
| `0xb6d783c` | 3 | `0x330031`, `0x33212a`, `0x33250b` |
| `0xb6d7840` | 3 | `0x330031`, `0x33212a`, `0x33250b` |
| `0xb6d7844` | 3 | `0x330031`, `0x33212a`, `0x33250b` |
| `0xb6d7848` | 3 | `0x330031`, `0x33212a`, `0x33250b` |
| `0xb6d79ec` | 3 | `0x331f1d`, `0x33212a`, `0x33250b` |
| `0xb6d7818` | 2 | `0x331f1d`, `0x33212a` |

## Contracts

### system/dlmalloc.cpp

#### `0x330031` — alloc_chunk (963 bytes)

Inventory name `FUN_01110031`; body SHA-256 `11f3f55bd7c0a9d73484525c1614435093b591eaa3eb475cd4a99c39e2674840`;
287 decoded instructions over 963 bytes;
8 direct and 0 indirect call sites.

Direct callers: `0x3324aa` (inside `0x332439`).

The chunk path: it computes over the fields at `0x10`, `0x14`, `0x18`, `0x1c` and `0x20`
and can grow the heap through `0x330a50`.
Tags `0x1307` and `0x1317` mark its asserts, five sites report through `0x32d53a`, and one
caller is recorded, inside `0x332439`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x33008c` | `0x331cd3` | FUN_01111cd3 | — |
| `0x33022a` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x3302be` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330322` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x33035f` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330389` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x3303d1` | `0x330a50` | FUN_01110a50 | — |
| `0x3303e5` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\system\dlmalloc.cpp` at `0x11fc334`

#### `0x3303f4` — split_chunk (588 bytes)

Inventory name `FUN_011103f4`; body SHA-256 `a35ff4868689ea123939df4356be5e9e8fc04bd2bdb1dbc87fb59908cc8080f2`;
209 decoded instructions over 588 bytes;
6 direct and 0 indirect call sites.

Direct callers: `0x33234d` (inside `0x33212a`).

The 588-byte split helper: it works on `0x10`, `0x14`, `0x18`, `0x1c` and `0x28`, with
`0x130` and `0x11b0` as its other constants.
All six call sites go to the same report sink `0x32d53a`. One caller is recorded, in a body
outside this file.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x3304dd` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330530` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330562` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330585` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330600` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330634` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\system\dlmalloc.cpp` at `0x11fc334`

#### `0x330640` — bin_scan (1,040 bytes)

Inventory name `FUN_01110640`; body SHA-256 `c5402bda8005c7019544e3887c5f83834c2de7198cab4c93486d052794f2023f`;
372 decoded instructions over 1,040 bytes;
7 direct and 0 indirect call sites.

Direct callers: `0x332374` (inside `0x33212a`).

The bin scan, and the only body in the file that uses `0xffff` and `0x1f`; `0x19` and
`0x130` appear beside them, and the chunk lives at `0x10`, `0x14` and `0x20`.
All seven call sites are reports to `0x32d53a`. One caller is recorded, inside `0x33212a`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x330811` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330867` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x33089c` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x3308c2` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330934` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330a30` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330a44` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\system\dlmalloc.cpp` at `0x11fc334`

#### `0x330a50` — grow_heap (1,533 bytes)

Inventory name `FUN_01110a50`; body SHA-256 `b051bbd29043a0ed93ef73491cf6d5f4bc404ddf3a85410808f0330388295586`;
515 decoded instructions over 1,533 bytes;
13 direct and 2 indirect call sites.

Direct callers: `0x32ffcd` (inside `0x32fedb`), `0x33000f` (inside `0x32fedb`), `0x3303d1` (inside `0x330031`).

The heap-growth path: `0x1000` is the page-sized request, and the span is described by the
offsets `0x1c`, `0x20`, `0x24`, `0x28`, `0x30` and `0x34`.
Three callers are recorded, two inside `0x32fedb` and one inside `0x330031`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x330b65` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330bdf` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330c7b` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330cad` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330cd7` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330d98` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330e1f` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330e75` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330eaa` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330ed0` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x330f36` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x331039` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x331046` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\system\dlmalloc.cpp` at `0x11fc334`

#### `0x331181` — continue_into_0x331411 (845 bytes)

Inventory name `FUN_01111181`; body SHA-256 `833f0f1952b166cf74a42d823f8d48f97fc86c1601d2a4bf8c327089c4168894`;
299 decoded instructions over 845 bytes;
6 direct and 2 indirect call sites.

Direct callers: `0x331153` (inside `0x33104d`), `0x332c3d` (inside `0x33250b`).

It does not return: the last instruction is `jmp 0x1111411`, so the body continues into
`0x331411` in the same file.
It logs through `0x72e4c` and uses `0x1c4` and `0x40`. Two callers are recorded, inside
`0x33104d` and `0x33250b`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x331289` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x3312dc` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x33130e` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x331331` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x33143b` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x3314bc` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\system\dlmalloc.cpp` at `0x11fc334`

#### `0x3316c1` — tree_link (525 bytes)

Inventory name `FUN_011116c1`; body SHA-256 `b5dbbba889d5e0e937a5dd950279a0553d06361d9fad4a59023ed7fd744bd4ad`;
196 decoded instructions over 525 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x33168a` (inside `0x3314ce`).

Table work bounded by the immediates `0x2f` and `0x1c4`, calling `0x331fff` and `0x331c91`
and reporting through `0x32d53a`.
One caller is recorded, inside `0x3314ce`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x3316da` | `0x331fff` | FUN_01111fff | [T-631-0x331fff-FUN_01111fff.md](T-631-0x331fff-FUN_01111fff.md) |
| `0x33171a` | `0x331c91` | FUN_01111c91 | [T-337-0x331c91-FUN_01111c91.md](T-337-0x331c91-FUN_01111c91.md) |
| `0x3317c3` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x3318c4` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\system\dlmalloc.cpp` at `0x11fc334`

#### `0x3318ce` — tree_sweep (942 bytes)

Inventory name `FUN_011118ce`; body SHA-256 `950333db7fc1d86b6a330438537e64283e7a567723ac4ef5d685a3a50b4b5e96`;
332 decoded instructions over 942 bytes;
6 direct and 0 indirect call sites.

Direct callers: `0x33167a` (inside `0x3314ce`).

A 942-byte sweep over the `0x10`-`0x20` field band, with `0xf82` and `0x130` as its other
constants and six reports through `0x32d53a`.
One caller is recorded, inside `0x3314ce`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x331a56` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x331ab2` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x331ae7` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x331b0d` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x331b65` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x331c6c` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\system\dlmalloc.cpp` at `0x11fc334`

#### `0x331f1d` — small_helper (193 bytes)

Inventory name `FUN_01111f1d`; body SHA-256 `15654c7c86d06822ba60f6809eff19a0df5f289e82931c9ab1bdabfeff12e796`;
59 decoded instructions over 193 bytes;
3 direct and 2 indirect call sites.

Direct callers: `0x33106f` (inside `0x33104d`), `0x3314e5` (inside `0x3314ce`), `0x331df2` (inside `0x331dc0`), `0x332140` (inside `0x33212a`).

A small helper that calls `0x33201f` and logs through `0x72e4c`, with `0x24`, `0x28` and
`0xc47` as its immediates.
Three callers are recorded, inside `0x33104d`, `0x3314ce` and `0x331dc0`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x331f3e` | `0x33201f` | FUN_0111201f | [T-525-0x33201f-FUN_0111201f.md](T-525-0x33201f-FUN_0111201f.md) |
| `0x331f76` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x331fd7` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\system\dlmalloc.cpp` at `0x11fc334`

#### `0x33212a` — dispatch_size (783 bytes)

Inventory name `FUN_0111212a`; body SHA-256 `1c1c8d0cea926ef1423fa9d31ee33e924d89299338081f62b3e6c8c85b88c15b`;
238 decoded instructions over 783 bytes;
8 direct and 0 indirect call sites.

Direct callers: `0x408df` (inside `0x40890`), `0x57c8a` (inside `0x57c30`), `0x58251` (inside `0x581f0`), `0x583b1` (inside `0x58350`), `0x21aaa6` (inside `0x21aa19`), `0x27f674` (inside `0x27f2a0`), `0x2b81bd` (inside `0x2b8160`), `0x2df2d2` (inside `0x2df230`), `0x2f0cfb` (inside `0x2f0c60`), `0x2f167d` (inside `0x2f1610`), `0x2f907e` (inside `0x2f9060`), `0x2fb02e` (inside `0x2fad50`), `0x2fb155` (inside `0x2fad50`), `0x32e41c` (inside `0x32e409`), `0x32e43b` (inside `0x32e438`), `0x32ff26` (inside `0x32fedb`), `0x33244c` (inside `0x332439`), `0x3324ce` (inside `0x332439`).

A dispatch that reaches `0x331f1d`, `0x33201f`, `0x3303f4` and `0x330640`, with `0xf4`,
`0x40` and the tags `0xb`, `0x11ee`, `0x1200` and `0x1209`.
Its three recorded callers are outside the file (`0x40890`, `0x57c30`, `0x581f0`), so the
rest of the engine enters the allocator here too.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x332140` | `0x331f1d` | FUN_01111f1d | — |
| `0x33215e` | `0x33201f` | FUN_0111201f | [T-525-0x33201f-FUN_0111201f.md](T-525-0x33201f-FUN_0111201f.md) |
| `0x3321ef` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332290` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332311` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x33234d` | `0x3303f4` | FUN_011103f4 | — |
| `0x332374` | `0x330640` | FUN_01110640 | — |
| `0x332416` | `0x3314ce` | FUN_011114ce | [T-337-0x3314ce-FUN_011114ce.md](T-337-0x3314ce-FUN_011114ce.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\system\dlmalloc.cpp` at `0x11fc334`

#### `0x33250b` — release_chunk (1,899 bytes)

Inventory name `FUN_0111250b`; body SHA-256 `ea6be4e792e2242f4810a8d1d8fae0b4bbaff492b6d27900e23e8d00202d9d30`;
545 decoded instructions over 1,899 bytes;
17 direct and 2 indirect call sites.

Direct callers: `0x18e5f` (inside `0x18e55`), `0x20224` (inside `0x20214`), `0x202cb` (inside `0x202bb`), `0x404c5` (inside `0x404aa`), `0x40683` (inside `0x40550`), `0x40746` (inside `0x40550`), `0x408b0` (inside `0x40890`), `0x522d9` (inside `0x522be`), `0x52359` (inside `0x5233e`), `0x53650` (inside `0x53640`), `0x53680` (inside `0x53670`), `0x536f0` (inside `0x536e0`), `0x53720` (inside `0x53710`), `0x53750` (inside `0x53740`), `0x53780` (inside `0x53770`), `0x537b0` (inside `0x537a0`), `0x537e0` (inside `0x537d0`), `0x53883` (inside `0x53870`), `0x538d3` (inside `0x538c0`), `0x53923` (inside `0x53910`), `0x53973` (inside `0x53960`), `0x539c3` (inside `0x539b0`), `0x53a13` (inside `0x53a00`), `0x53a63` (inside `0x53a50`), `0x53ab3` (inside `0x53aa0`), `0x54280` (inside `0x54260`), `0x57c58` (inside `0x57c30`), `0x58220` (inside `0x581f0`), `0x58380` (inside `0x58350`), `0x58520` (inside `0x58500`), `0x585a0` (inside `0x58580`), `0x58600` (inside `0x585e0`), `0x58660` (inside `0x58640`), `0xfc9f8` (inside `0xfc76a`), `0x15c9df` (inside `0x15c933`), `0x1874d0` (inside `0x187429`), `0x1edb8e` (inside `0x1edb6c`), `0x1edbac` (inside `0x1edb6c`), `0x1edbe2` (inside `0x1edbd5`), `0x1eebda` (inside `0x1eeb8e`), `0x1f1fde` (inside `0x1f1fcb`), `0x20f1ca`, `0x21a510` (inside `0x21a459`), `0x21df55` (inside `0x21df48`), `0x27a6ac` (inside `0x27a565`), `0x27f0bd` (inside `0x27ef90`), `0x27f180` (inside `0x27ef90`), `0x27f636` (inside `0x27f2a0`), `0x2b8185` (inside `0x2b8160`), `0x2b9853` (inside `0x2b9760`), `0x2b9880` (inside `0x2b9760`), `0x2df265` (inside `0x2df230`), `0x2df29d` (inside `0x2df230`), `0x2ecdd5` (inside `0x2ecce0`), `0x2ed130` (inside `0x2ecce0`), `0x2ed172` (inside `0x2ecce0`), `0x2ed23d` (inside `0x2ecce0`), `0x2ed27d` (inside `0x2ecce0`), `0x2ef55d` (inside `0x2ef520`), `0x2ef63a` (inside `0x2ef520`), `0x2ef671` (inside `0x2ef520`), `0x2ef6a8` (inside `0x2ef520`), `0x2ef6df` (inside `0x2ef520`), `0x2ef716` (inside `0x2ef520`), `0x2ef74d` (inside `0x2ef520`), `0x2ef784` (inside `0x2ef520`), `0x2ef7bb` (inside `0x2ef520`), `0x2ef7f2` (inside `0x2ef520`), `0x2ef829` (inside `0x2ef520`), `0x2ef860` (inside `0x2ef520`), `0x2ef897` (inside `0x2ef520`), `0x2ef8ce` (inside `0x2ef520`), `0x2f0cb3` (inside `0x2f0c60`), `0x2f14a6` (inside `0x2f1370`), `0x2f14d3` (inside `0x2f1370`), `0x2f1500` (inside `0x2f1370`), `0x2f152d` (inside `0x2f1370`), `0x2f155a` (inside `0x2f1370`), `0x2f1587` (inside `0x2f1370`), `0x2f15de` (inside `0x2f1370`), `0x2f1648` (inside `0x2f1610`), `0x2f1dbd` (inside `0x2f1db0`), `0x2f1dea` (inside `0x2f1db0`), `0x2f1e17` (inside `0x2f1db0`), `0x2f1e44` (inside `0x2f1db0`), `0x2f1e71` (inside `0x2f1db0`), `0x2f9047` (inside `0x2f9040`), `0x2fa704` (inside `0x2fa5d0`), `0x2fa78e` (inside `0x2fa5d0`), `0x2fafed` (inside `0x2fad50`), `0x2fb11b` (inside `0x2fad50`), `0x32c4d7` (inside `0x32c4c0`), `0x32c4eb` (inside `0x32c4c0`), `0x32c5b8` (inside `0x32c5a8`), `0x32c844` (inside `0x32c7d5`), `0x32ddd0` (inside `0x32ddbc`), `0x32ddf2` (inside `0x32ddbc`), `0x32e47b` (inside `0x32e451`), `0x3324ff` (inside `0x332439`).

Chunk-release entry, not allocation: the existing allocation pointer arrives in ECX.
Null ECX reaches the epilogue without accessing allocator state; otherwise the header is ECX-8
(`lea esi, [ecx - 8]`), its size is masked by `0xfffffff8`, and the flags select the path.
Conditional previous and following free-chunk coalescing updates boundary tags; small bins and
tree bins are unlinked or relinked, with separate top/designated-chunk paths.
The conditional mapped-region path calls VirtualQuery through `0x11331c0`, checks base/allocation
base, state `0x1000` and region span, then attempts VirtualFree through `0x113308c` with
`0x8000`, zero size and the region base. Query or release failure bypasses successful-release
accounting; ordinary chunk release does not necessarily return pages to the OS.
Conditional lock acquisition/release depends on flag bit 2 at `0xb6d79ec`; `0x33201f` is the wait
helper. Calls to `0x33104d` and `0x331181` remain conditional. Caller count is static reach, not purpose.
No useful return-value contract or upstream ABI/version is established from this capture.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x332549` | `0x33201f` | FUN_0111201f | [T-525-0x33201f-FUN_0111201f.md](T-525-0x33201f-FUN_0111201f.md) |
| `0x332701` | `0x33104d` | FUN_0111104d | [T-148-0x33104d-FUN_0111104d.md](T-148-0x33104d-FUN_0111104d.md) |
| `0x332728` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x3327a9` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332809` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332842` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332868` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x33294c` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x3329df` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332a43` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332a80` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332aaa` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332b23` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332c2a` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332c3d` | `0x331181` | FUN_01111181 | — |
| `0x332c4e` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x332c6d` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\core\system\dlmalloc.cpp` at `0x11fc334`

## Limits

- This is a file cluster, not a module closure: core keeps the procedures bound to its other files.
- The file name identifies it as Doug Lea's allocator; this page does not assert which upstream version the 2018 build embedded.
- Bin counts, tree shapes and page sizes are reported as measured immediates (0x2f, 0xffff, 0x1f, 0x1000); the page does not claim the corresponding dlmalloc macros.
- No body was executed; the continuation at 0x331411, the heap-growth path and the two entry points are static readings.

<!-- procedure-contracts:0x330031 0x3303f4 0x330640 0x330a50 0x331181 0x3316c1 0x3318ce 0x331f1d 0x33212a 0x33250b -->
