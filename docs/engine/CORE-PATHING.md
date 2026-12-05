# Pathing module contracts: neighbour avoidance and the strip database

The [coverage ledger](COVERAGE.md) attributes a procedure to `pathing` when one of its instructions
references a `pathing` `__FILE__` string. The module has
**2 procedures / 420 bytes** and this page
contracts **all 2 / 420 bytes** of them, so the
module closes at its binding lower bound with `0` procedures left.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| avoidneighbor.cpp | 1 | 222 |
| path.cpp | 1 | 198 |

## Contracts

### avoidneighbor.cpp

#### `0x24e696` — avoid_neighbor_pass (222 bytes)

Inventory name `FUN_0102e696`; body SHA-256 `93b1759ffd13ddfe61564290c8048016016de31b6de9d7f7cbcb3e483d3a4163`;
68 decoded instructions over 222 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x24ff2c` (inside `0x24fc46`), `0x2502d6` (inside `0x24ff9c`).

The neighbour-avoidance pass. It enters through the global at `0x12f8d34` (`mov esi, dword
ptr [0x12f8d34]`) and reads the count from `[esi + 0x20]`, then walks the list calling
`0x24b081` and `0x24b664` per entry, with `0x32d6a8` and `0x32d53a` formatting the diagnostics.
The only failure literal is `Can't dereference NULL :(`, logged at line `0x1e4` and `0x1e5`,
so the body's guard reports a null list rather than an empty one. The two recorded callers are
sites inside `0x24fc46` and `0x24ff9c`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x24e727` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x24e738` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x24e74b` | `0x24b081` | FUN_0102b081 | [T-337-0x24b081-FUN_0102b081.md](T-337-0x24b081-FUN_0102b081.md) |
| `0x24e756` | `0x24b664` | FUN_0102b664 | [T-315-0x24b664-FUN_0102b664.md](T-315-0x24b664-FUN_0102b664.md) |

Referenced strings (exact):

- `Tue Mar 27 00:02:15 2018` at `0x11be4b4`
- `e:\bigboat\bz2\source\pathing\avoidneighbor.cpp` at `0x11c4544`
- `Can't dereference NULL :(` at `0x11c4574`

### path.cpp

#### `0x2589db` — strip_allocator_probe (198 bytes)

Inventory name `FUN_010389db`; body SHA-256 `406f2715bec422825eb9bf90e46451fc8a1bc587396c0b6eedaf1a3a76a1c7a1`;
54 decoded instructions over 198 bytes;
2 direct and 0 indirect call sites.

Direct callers: `0x2554ed` (inside `0x255307`), `0x2580d0` (inside `0x2580bb`), `0x25812e` (inside `0x258119`), `0x25860d` (inside `0x258556`), `0x258859` (inside `0x258684`), `0x25a8ce` (inside `0x25a7bd`).

The strip allocator's capacity probe. It loads the database head with `mov edx, dword ptr
[0xb6926f4]` and compares the two cursors -- `cmp dword ptr [edx], eax` against
`mov eax, dword ptr [edx + 4]` -- then takes the caller's flag in `cl` (`mov bl, cl`) before
branching on whether the free list is exhausted.
Exhaustion is a logged refusal, not a silent wrap:
`PATHING DATABASE IS FULL! %d allocated strips. Reduce map complexity!` is emitted at line
`0x490` and `0x492`, with `0x100000` (1,048,576) as the recorded capacity constant and
`0x188fe70` as the strip array base the body indexes. Six call sites reach it, inside
`0x255307`, `0x2580bb`, `0x258119`, `0x258556`, `0x258684` and `0x25a7bd`, so every path
allocation goes through this one probe.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x258a34` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x258a48` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `PATHING DATABASE IS FULL! %d allocated strips. Reduce map complexity!` at `0x11c4718`
- `e:\bigboat\bz2\source\pathing\path.cpp` at `0x11c4760`

## Limits

- Module binding is a lower bound: pathing code without a pathing __FILE__ reference is outside this scope.
- The module closes at two procedures; the strip record layout and the search heuristic are not established here.
- No body was executed; the capacity constant and the cursor comparison are static readings.

<!-- procedure-contracts:0x24e696 0x2589db -->
