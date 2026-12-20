# fun3d/sniperinterface.cpp contracts: the scope mesh build and its vertex cap

The [coverage ledger](COVERAGE.md) attributes a procedure to `fun3d` when one of its instructions
references a `fun3d` `__FILE__` string. The module has
**244 procedures / 157,450 bytes**.
This page contracts the **1 / 2,710 bytes** of
them bound to `sniperinterface.cpp`, so that file is fully covered while the module does not close here:
`6` procedures remain uncited elsewhere in `fun3d`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| sniperinterface.cpp | 1 | 2,710 |

## Contracts

### sniperinterface.cpp

#### `0x1b7386` — build_scope_mesh (2,710 bytes)

Inventory name `FUN_00f97386`; body SHA-256 `0b57c778af40f42c66ed940bbdc68afbe51ea8098a60b3a0119afa3b8af01892`;
632 decoded instructions over 2,710 bytes;
52 direct and 2 indirect call sites.

Direct callers: `0xfb2a6` (inside `0xfb248`), `0xfb3c4` (inside `0xfb2ef`), `0xfb509` (inside `0xfb434`), `0xfb64f` (inside `0xfb57a`).

The scope mesh builder: it indexes a per-view table through `0x123d730` (`cmp dword ptr
[eax*4 + 0xb65b730], 0`) and bails out early when that entry is already built, clearing the
flag byte `0x1299fce` on the way in.
It caps the mesh with `SniperInterface mesh has %d vertices, max = %d` (`0x11aba90`) and works
on a `0xed8` frame with the cookie at `0x123c034`.
The geometry is built through the Core helpers `0x10ad5a0`, `0x10adcc0` and `0x10ade60`, with
the device calls `0x106182f` five times, `0x1095f70` twice and `0x10a76c0` twice, and vertices
are copied with `memcpy` (`0x74575`).
Its tables are `0x11fd27c`, `0x11fd5d8`, `0x11fd194`, `0x11ff180` and the globals `0x13dc058`
through `0x13dc06c`, `0x12581d0`/`0x12581f4`, `0x126af10`, `0x12a2ec0` and `0x12fae54`.
Four call sites reach it (`0xfb2a6`, `0xfb3c4`, `0xfb509`, `0xfb64f`) and the body ends in a
tail jump to `0xf97dfd`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x1b73d7` | `0x1b712d` | FUN_00f9712d | [T-337-0x1b712d-FUN_00f9712d.md](T-337-0x1b712d-FUN_00f9712d.md) |
| `0x1b73ec` | `0x1b709d` | FUN_00f9709d | [T-337-0x1b709d-FUN_00f9709d.md](T-337-0x1b709d-FUN_00f9709d.md) |
| `0x1b7477` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x1b7489` | `0x32d53a` | FUN_0110d53a | [LOG-FATAL-ABORT-0x32d53a.md](LOG-FATAL-ABORT-0x32d53a.md) |
| `0x1b74cb` | `0x2b7180` | FUN_01097180 | [T-608-0x2b7180-FUN_01097180.md](T-608-0x2b7180-FUN_01097180.md) |
| `0x1b74d6` | `0x2bcc50` | FUN_0109cc50 | [GAP-CONTRACTS.md](GAP-CONTRACTS.md) |
| `0x1b7556` | `0x231f2` | FUN_00e031f2 | — |
| `0x1b768f` | `0x280901` | FUN_01060901 | [T-624-0x280901-FUN_01060901.md](T-624-0x280901-FUN_01060901.md) |
| `0x1b76ef` | `0x2be180` | FUN_0109e180 | [T-210-0x2be180-FUN_0109e180.md](T-210-0x2be180-FUN_0109e180.md) |
| `0x1b772f` | `0x2be0b0` | FUN_0109e0b0 | [T-210-0x2be0b0-FUN_0109e0b0.md](T-210-0x2be0b0-FUN_0109e0b0.md) |
| `0x1b7740` | `0x2be5b0` | FUN_0109e5b0 | [T-608-0x2be5b0-FUN_0109e5b0.md](T-608-0x2be5b0-FUN_0109e5b0.md) |
| `0x1b774b` | `0xfb8bf` | FUN_00edb8bf | [T-520-0xfb8bf-FUN_00edb8bf.md](T-520-0xfb8bf-FUN_00edb8bf.md) |
| `0x1b7761` | `0x2b5f70` | FUN_01095f70 | [T-183-0x2b5f70-FUN_01095f70.md](T-183-0x2b5f70-FUN_01095f70.md) |
| `0x1b7775` | `0x2b5da0` | FUN_01095da0 | [T-336-0x2b5da0-FUN_01095da0.md](T-336-0x2b5da0-FUN_01095da0.md) |
| `0x1b7784` | `0x2c5de0` | FUN_010a5de0 | [T-564-0x2c5de0-FUN_010a5de0.md](T-564-0x2c5de0-FUN_010a5de0.md) |
| `0x1b77ae` | `0xf9ea7` | FUN_00ed9ea7 | [T-332-0xf9ea7-FUN_00ed9ea7.md](T-332-0xf9ea7-FUN_00ed9ea7.md) |
| `0x1b77b9` | `0x2638d0` | FUN_010438d0 | [T-563-0x2638d0-FUN_010438d0.md](T-563-0x2638d0-FUN_010438d0.md) |
| `0x1b77c9` | `0x1f0d4b` | FUN_00fd0d4b | [T-414-0x1f0d4b-FUN_00fd0d4b.md](T-414-0x1f0d4b-FUN_00fd0d4b.md) |
| `0x1b77d8` | `0x2702d7` | FUN_010502d7 | [T-335-0x2702d7-FUN_010502d7.md](T-335-0x2702d7-FUN_010502d7.md) |
| `0x1b77ea` | `0x270339` | FUN_01050339 | [T-335-0x270339-FUN_01050339.md](T-335-0x270339-FUN_01050339.md) |
| `0x1b77fc` | `0x14f451` | FUN_00f2f451 | [T-544-0x14f451-FUN_00f2f451.md](T-544-0x14f451-FUN_00f2f451.md) |
| `0x1b783b` | `0xa6285` | FUN_00e86285 | [T-290-0xa6285-FUN_00e86285.md](T-290-0xa6285-FUN_00e86285.md) |
| `0x1b78ba` | `0x2bdb80` | FUN_0109db80 | [T-258-0x2bdb80-FUN_0109db80.md](T-258-0x2bdb80-FUN_0109db80.md) |
| `0x1b78c0` | `0x2bc3f0` | FUN_0109c3f0 | [T-258-0x2bc3f0-FUN_0109c3f0.md](T-258-0x2bc3f0-FUN_0109c3f0.md) |
| `0x1b78e8` | `0x335d60` | FUN_01115d60 | [T-148-0x335d60-FUN_01115d60.md](T-148-0x335d60-FUN_01115d60.md) |
| `0x1b78f5` | `0x2bc9f0` | FUN_0109c9f0 | [T-502-0x2bc9f0-FUN_0109c9f0.md](T-502-0x2bc9f0-FUN_0109c9f0.md) |
| `0x1b79b1` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x1b79b7` | `0x281570` | FUN_01061570 | [T-161-0x281570-FUN_01061570.md](T-161-0x281570-FUN_01061570.md) |
| `0x1b79e9` | `0x227b1` | FUN_00e027b1 | [T-486-0x227b1-FUN_00e027b1.md](T-486-0x227b1-FUN_00e027b1.md) |
| `0x1b79fc` | `0xe881` | FUN_00dee881 | [T-335-0xe881-FUN_00dee881.md](T-335-0xe881-FUN_00dee881.md) |
| `0x1b7a80` | `0x2c7410` | FUN_010a7410 | [T-486-0x2c7410-FUN_010a7410.md](T-486-0x2c7410-FUN_010a7410.md) |
| `0x1b7a96` | `0x2cd5a0` | FUN_010ad5a0 | [T-487-0x2cd5a0-FUN_010ad5a0.md](T-487-0x2cd5a0-FUN_010ad5a0.md) |
| `0x1b7ab9` | `0x2c7680` | FUN_010a7680 | [T-159-0x2c7680-FUN_010a7680.md](T-159-0x2c7680-FUN_010a7680.md) |
| `0x1b7ae7` | `0x2cdcc0` | FUN_010adcc0 | [T-175-0x2cdcc0-FUN_010adcc0.md](T-175-0x2cdcc0-FUN_010adcc0.md) |
| `0x1b7b90` | `0x74575` | memcpy | — |
| `0x1b7b9c` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |
| `0x1b7ba5` | `0x2cde60` | FUN_010ade60 | [CORE-INDEXBUFFER.md](CORE-INDEXBUFFER.md) |
| `0x1b7baf` | `0x32df68` | FUN_0110df68 | [T141-0x32df68-FUN_0110df68.md](T141-0x32df68-FUN_0110df68.md) |
| `0x1b7bbe` | `0x2c93c0` | FUN_010a93c0 | [T-291-0x2c93c0-FUN_010a93c0.md](T-291-0x2c93c0-FUN_010a93c0.md) |
| `0x1b7bd6` | `0x2c9440` | FUN_010a9440 | [T-467-0x2c9440-FUN_010a9440.md](T-467-0x2c9440-FUN_010a9440.md) |
| `0x1b7c26` | `0x2c9320` | FUN_010a9320 | [T-470-0x2c9320-FUN_010a9320.md](T-470-0x2c9320-FUN_010a9320.md) |
| `0x1b7c4f` | `0x2c93e0` | FUN_010a93e0 | [T-465-0x2c93e0-FUN_010a93e0.md](T-465-0x2c93e0-FUN_010a93e0.md) |
| `0x1b7c54` | `0x2c9500` | FUN_010a9500 | [T-159-0x2c9500-FUN_010a9500.md](T-159-0x2c9500-FUN_010a9500.md) |
| `0x1b7cd4` | `0x28182f` | FUN_0106182f | [T-161-0x28182f-FUN_0106182f.md](T-161-0x28182f-FUN_0106182f.md) |
| `0x1b7d0d` | `0x28182f` | FUN_0106182f | [T-161-0x28182f-FUN_0106182f.md](T-161-0x28182f-FUN_0106182f.md) |
| `0x1b7d40` | `0x28182f` | FUN_0106182f | [T-161-0x28182f-FUN_0106182f.md](T-161-0x28182f-FUN_0106182f.md) |
| `0x1b7d75` | `0x28182f` | FUN_0106182f | [T-161-0x28182f-FUN_0106182f.md](T-161-0x28182f-FUN_0106182f.md) |
| `0x1b7dd5` | `0x28182f` | FUN_0106182f | [T-161-0x28182f-FUN_0106182f.md](T-161-0x28182f-FUN_0106182f.md) |
| `0x1b7ddf` | `0x2c8fa0` | FUN_010a8fa0 | [T-168-0x2c8fa0-FUN_010a8fa0.md](T-168-0x2c8fa0-FUN_010a8fa0.md) |
| `0x1b7df7` | `0x2b5f70` | FUN_01095f70 | [T-183-0x2b5f70-FUN_01095f70.md](T-183-0x2b5f70-FUN_01095f70.md) |
| `0x1b7e08` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |
| `0x1b7e15` | `0x2c76c0` | FUN_010a76c0 | [T-463-0x2c76c0-FUN_010a76c0.md](T-463-0x2c76c0-FUN_010a76c0.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\fun3d\sniperinterface.cpp` at `0x11aba60`
- `SniperInterface mesh has %d vertices, max = %d` at `0x11aba90`

## Limits

- This is a file cluster, not a module closure: fun3d keeps the procedures bound to its remaining files.
- The vertex cap is a literal bound; the buffer it protects is not sized here.
- The per-view table is indexed through `0x123d730`; the table's own dimensions are not stated by these bytes.
- No body was executed; the build order is a static reading.

<!-- procedure-contracts:0x1b7386 -->
