# fun3d/selectiondisplay.cpp contracts: the selection overlay and its draw body

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **2 / 5,630 bytes** of
them bound to `selectiondisplay.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| selectiondisplay.cpp | 2 | 5,630 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x1290ecc` | 2 | `0x1b58e4`, `0x1b5ac4` |
| `0x1299fc0` | 2 | `0x1b58e4`, `0x1b5ac4` |

## Contracts

### selectiondisplay.cpp

#### `0x1b58e4` — selection_display_update (480 bytes)

Inventory name `FUN_00f958e4`; body SHA-256 `1e6c64e76a2e2d32ee844ad31f7cc4f74f225f28880bddeb8678052f94d12271`;
122 decoded instructions over 480 bytes;
7 direct and 1 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

A 480-byte selection-display helper with no recorded caller: it takes the selection record at
`0x1608330` (`mov ecx, 0x1608330`) and logs under the file's own literal at `0x11ab930` from
line `0x32a`.
It reads the per-selection tables at `0x126d88c`, `0x1290ecc` and `0x1299fc0` and the fields at
`0x30`, `0x34`, `0x38`, `0x40`, `0x44`, `0x48`, `0x6c`, `0x70`, `0x7c`, `0x80`, `0x84`, `0x88`
and `0x3e4`.
Its whole call reach is the frame timer `0x32e538` (twice), the draw helpers `0x1b6fdf`,
`0x1b5666`, `0x1b55b3` and `0x1f0eb1`, and `0x2bcc50`; it ends with `leave` and `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1b58fc` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x1b590c` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x1b5917` | `0x2bcc50` | FUN_0109cc50 | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x1b5938` | `0x1f0eb1` | FUN_00fd0eb1 | [T-480-0x1f0eb1-FUN_00fd0eb1.md](T-480-0x1f0eb1-FUN_00fd0eb1.md) |
| `0x1b5948` | `0x1b6fdf` | FUN_00f96fdf | [T-606-0x1b6fdf-FUN_00f96fdf.md](T-606-0x1b6fdf-FUN_00f96fdf.md) |
| `0x1b59f1` | `0x1b5666` | FUN_00f95666 | [T-337-0x1b5666-FUN_00f95666.md](T-337-0x1b5666-FUN_00f95666.md) |
| `0x1b5a4b` | `0x1b55b3` | FUN_00f955b3 | [T-337-0x1b55b3-FUN_00f955b3.md](T-337-0x1b55b3-FUN_00f955b3.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\selectiondisplay.cpp` at `0x11ab930`

#### `0x1b5ac4` — selection_display_draw (5,150 bytes)

Inventory name `FUN_00f95ac4`; body SHA-256 `5a69793ad371a88f72b8cfef47e068cc1bbcaaba5f565e4656faf3c25aedad25`;
1287 decoded instructions over 5,150 bytes;
52 direct and 34 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The main selection-display body: a `0x4034` frame (`mov eax, 0x4034`, `call 0xe54530`) under the
stack cookie at `0x123c034`, with no recorded caller, so the renderer reaches it through a
stored pointer.
It walks the selected-object set through `0x1b6fdf` eight times and the position helpers
`0x227b1`, `0x1d32b` and `0xabb1` eight, eight and one times, reading the display tables at
`0x11fd1a0`, `0x11fd1c4`, `0x11fd1d4`, `0x11fd200`, `0x11fd218` and `0x11fd674`.
The per-selection state sits at `0x1608318`, `0x160831c`, `0x1608320`, `0x1608324`,
`0x1608328`, `0x160832c`, `0x1290e0c`, `0x1290e10`, `0x1290ec4`, `0x1290ecc`, `0x1299fc0`,
`0x1299fc4`, `0x1299fc8` and the four words `0x13dc270` through `0x13dc27c`, with the object
fields at `0x28`, `0x2c`, `0x40`, `0x78`, `0xb0`, `0x2e0`, `0x430` and `0x570`.
It calls `0x1b58ac` seven times, the mission-state helper `0x156c88` six times and the frame
timer `0x32e538` twice, and returns with `ret`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1b5acf` | `0x74530` | __alloca_probe | — |
| `0x1b5af5` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x1b5b05` | `0x32e538` | FUN_0110e538 | [GUARDEDBUFFER-VERIFY-0x32e538.md](GUARDEDBUFFER-VERIFY-0x32e538.md) |
| `0x1b5b1a` | `0xabb1` | FUN_00deabb1 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x1b5b2c` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x1b5b35` | `0x11749` | FUN_00df1749 | [T-404-0x11749-FUN_00df1749.md](T-404-0x11749-FUN_00df1749.md) |
| `0x1b5b60` | `0x1d5e2c` | FUN_00fb5e2c | [T-307-0x1d5e2c-FUN_00fb5e2c.md](T-307-0x1d5e2c-FUN_00fb5e2c.md) |
| `0x1b5c5a` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x1b5c6b` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x1b5c7c` | `0x1b58ac` | FUN_00f958ac | [T-517-0x1b58ac-FUN_00f958ac.md](T-517-0x1b58ac-FUN_00f958ac.md) |
| `0x1b5d0f` | `0x1b6fdf` | FUN_00f96fdf | [T-606-0x1b6fdf-FUN_00f96fdf.md](T-606-0x1b6fdf-FUN_00f96fdf.md) |
| `0x1b5d24` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x1b5e5f` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x1b5ed4` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x1b5f2c` | `0x1bbc10` | FUN_00f9bc10 | [T-508-0x1bbc10-FUN_00f9bc10.md](T-508-0x1bbc10-FUN_00f9bc10.md) |
| `0x1b5f3f` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x1b5f50` | `0x1b58ac` | FUN_00f958ac | [T-517-0x1b58ac-FUN_00f958ac.md](T-517-0x1b58ac-FUN_00f958ac.md) |
| `0x1b5fea` | `0x1b6fdf` | FUN_00f96fdf | [T-606-0x1b6fdf-FUN_00f96fdf.md](T-606-0x1b6fdf-FUN_00f96fdf.md) |
| `0x1b5fff` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x1b6177` | `0x1b58ac` | FUN_00f958ac | [T-517-0x1b58ac-FUN_00f958ac.md](T-517-0x1b58ac-FUN_00f958ac.md) |
| `0x1b6204` | `0x1b6fdf` | FUN_00f96fdf | [T-606-0x1b6fdf-FUN_00f96fdf.md](T-606-0x1b6fdf-FUN_00f96fdf.md) |
| `0x1b6219` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x1b62e5` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x1b6362` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x1b63f3` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x1b6404` | `0x1b58ac` | FUN_00f958ac | [T-517-0x1b58ac-FUN_00f958ac.md](T-517-0x1b58ac-FUN_00f958ac.md) |
| `0x1b6495` | `0x1b6fdf` | FUN_00f96fdf | [T-606-0x1b6fdf-FUN_00f96fdf.md](T-606-0x1b6fdf-FUN_00f96fdf.md) |
| `0x1b64aa` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x1b6558` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x1b65cd` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x1b663c` | `0x1ab3bb` | FUN_00f8b3bb | [T-559-0x1ab3bb-FUN_00f8b3bb.md](T-559-0x1ab3bb-FUN_00f8b3bb.md) |
| `0x1b664a` | `0x1ab3d5` | FUN_00f8b3d5 | [T-548-0x1ab3d5-FUN_00f8b3d5.md](T-548-0x1ab3d5-FUN_00f8b3d5.md) |
| `0x1b6653` | `0x156c88` | FUN_00f36c88 | [MISSION-STATE.md](MISSION-STATE.md) |
| `0x1b6662` | `0x1ab1bf` | FUN_00f8b1bf | [T-649-0x1ab1bf-FUN_00f8b1bf.md](T-649-0x1ab1bf-FUN_00f8b1bf.md) |
| `0x1b666e` | `0x1b58ac` | FUN_00f958ac | [T-517-0x1b58ac-FUN_00f958ac.md](T-517-0x1b58ac-FUN_00f958ac.md) |
| `0x1b66ff` | `0x1b6fdf` | FUN_00f96fdf | [T-606-0x1b6fdf-FUN_00f96fdf.md](T-606-0x1b6fdf-FUN_00f96fdf.md) |
| `0x1b6714` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x1b67a9` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x1b681e` | `0x1d32b` | FUN_00dfd32b | [T-482-0x1d32b-FUN_00dfd32b.md](T-482-0x1d32b-FUN_00dfd32b.md) |
| `0x1b68d5` | `0x1b58ac` | FUN_00f958ac | [T-517-0x1b58ac-FUN_00f958ac.md](T-517-0x1b58ac-FUN_00f958ac.md) |
| `0x1b69c7` | `0x1b6fdf` | FUN_00f96fdf | [T-606-0x1b6fdf-FUN_00f96fdf.md](T-606-0x1b6fdf-FUN_00f96fdf.md) |
| `0x1b69dc` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x1b6b19` | `0x1b58ac` | FUN_00f958ac | [T-517-0x1b58ac-FUN_00f958ac.md](T-517-0x1b58ac-FUN_00f958ac.md) |
| `0x1b6c0b` | `0x1b6fdf` | FUN_00f96fdf | [T-606-0x1b6fdf-FUN_00f96fdf.md](T-606-0x1b6fdf-FUN_00f96fdf.md) |
| `0x1b6c20` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x1b6d1d` | `0xa614c` | FUN_00e8614c | [T-288-0xa614c-FUN_00e8614c.md](T-288-0xa614c-FUN_00e8614c.md) |
| `0x1b6d2b` | `0xa611e` | FUN_00e8611e | [T-476-0xa611e-FUN_00e8611e.md](T-476-0xa611e-FUN_00e8611e.md) |
| `0x1b6e19` | `0x1b6fdf` | FUN_00f96fdf | [T-606-0x1b6fdf-FUN_00f96fdf.md](T-606-0x1b6fdf-FUN_00f96fdf.md) |
| `0x1b6e2e` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x1b6ebb` | `0xa611e` | FUN_00e8611e | [T-476-0xa611e-FUN_00e8611e.md](T-476-0xa611e-FUN_00e8611e.md) |
| `0x1b6ec8` | `0x1b5881` | FUN_00f95881 | — |
| `0x1b6ed9` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\fun3d\selectiondisplay.cpp` at `0x11ab930`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- No caller is recorded for either body, so how the renderer reaches them is not established by these bytes.
- The tables are read, not interpreted: which selection state each one holds is open.
- No body was executed; the draw order is a static reading.

<!-- procedure-contracts:0x1b58e4 0x1b5ac4 -->
