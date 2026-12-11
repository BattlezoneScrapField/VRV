# GOD mesh records: the two readers of `graphics/meshload.cpp`

This page contracts the two GOD readers of `graphics/meshload.cpp`:
**2 procedures / 3,128 bytes**, leaving the
file at `5/5` bound procedures cited.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Both bodies share one shape: a clamped `0x40`-byte name copy, a flags dword that records state, three
counted arrays reallocated at `0x10` and `0x20` byte strides, a magic dword that selects the branch and
an assert pair that reports `Corrupt GOD file`. The second reader delegates the nested record to the
first, so the walk is one pipeline.

Core module after this page: `305/321` bound procedures cited, 16 still uncited.

## Contracts

## `0x2fa5d0` — read_god_record (1,333 bytes)

Inventory name `FUN_010da5d0`; body SHA-256 `2e31dc934c8040bee93cf59401b53cfb63b3b83e966e3d101ee6aa1a3272aad9`;
323 decoded instructions over 1,333 bytes.

Direct callers: `0x2fa89f`, `0x2faac6`, `0x2fb408`.

The GOD record reader. It stores its second argument at `+0x1c0` and works on the record at `+4`:
it reads a 16-bit length from the stream, keeps `0x40` when the length is larger (`cmp cx, dx` and
`cmova ecx, eax`), copies that many bytes with `0xe54575` (memcpy) and writes a zero byte at `+0x3f`.
It passes the name block to `0x110dd81`, reads two dwords into `+0x1cc` and `+0x1c4`, writes the
record into the table reached through `+0x2a4` twice, and or-s the value 5 into the flags dword with
`or dword ptr [esi + 0xfc], 5`.
It then copies a `0x40`-byte block into `+0x50` as four 16-byte moves and reads three counts: a dword
list into `+0x1dc`, 16-byte records into `+0x218` (`shl eax, 4`) and 32-byte records into `+0x228`
(`shl eax, 5`), releasing and reallocating each array through `0x111250b` and `0x110fedb` only when the
stored count differs from the new one.
It tests the magic `0xf74c51ee`: on a match it allocates `0x230` bytes through `0x110c613`; the other
branch tests `0xa93eb864` and then the nested dword `0xb8990880`. Both branches can reach the assert
pair `0x110f78a`/`0x110f7af` with `Corrupt GOD file` and line `0x23b`.
The reader calls itself at `0x2fa89f` and `0x2faac6` for nested records, so the walk is recursive; the
record layout behind the fields it touches is not established.

| measured | value |
|---|---|
| constants | `0x10`, `0x40`, `0xa93eb864`, `0xf74c51ee` |
| recursive | yes — the body calls itself |
| contracted calls | `0x2fa5d0` |
| clear | `0x7458d` |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\core\graphics\meshload.cpp` at `0x11d258c`
- `Corrupt GOD file` at `0x11d25c0`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2fa607` | `0x74575` | memcpy | — |
| `0x2fa618` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2fa6c1` | `0x58640` | FUN_00e38640 | [T-336-0x58640-FUN_00e38640.md](T-336-0x58640-FUN_00e38640.md) |
| `0x2fa704` | `0x33250b` | FUN_0111250b | [CORE-DLMALLOC.md](CORE-DLMALLOC.md) |
| `0x2fa72d` | `0x32fedb` | FUN_0110fedb | [T-186-0x32fedb-FUN_0110fedb.md](T-186-0x32fedb-FUN_0110fedb.md) |
| `0x2fa78e` | `0x33250b` | FUN_0111250b | [CORE-DLMALLOC.md](CORE-DLMALLOC.md) |
| `0x2fa7b7` | `0x32fedb` | FUN_0110fedb | [T-186-0x32fedb-FUN_0110fedb.md](T-186-0x32fedb-FUN_0110fedb.md) |
| `0x2fa80c` | `0x58350` | FUN_00e38350 | [T-336-0x58350-FUN_00e38350.md](T-336-0x58350-FUN_00e38350.md) |
| `0x2fa819` | `0x58500` | FUN_00e38500 | [T-336-0x58500-FUN_00e38500.md](T-336-0x58500-FUN_00e38500.md) |
| `0x2fa820` | `0x2f0bd0` | FUN_010d0bd0 | [T-324-0x2f0bd0-FUN_010d0bd0.md](T-324-0x2f0bd0-FUN_010d0bd0.md) |
| `0x2fa840` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2fa856` | `0x7458d` | memset | — |
| `0x2fa860` | `0x20306` | FUN_00e00306 | [T-330-0x20306-FUN_00e00306.md](T-330-0x20306-FUN_00e00306.md) |
| `0x2fa893` | `0x2b6bc0` | FUN_01096bc0 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x2fa89f` | `0x2fa5d0` | FUN_010da5d0 | — |
| `0x2fa8df` | `0x32c613` | FUN_0110c613 | [REDMEMORYPOOL-ALLOCATE-0x32c613.md](REDMEMORYPOOL-ALLOCATE-0x32c613.md) |
| `0x2fa8f9` | `0x7458d` | memset | — |
| `0x2fa903` | `0x2b6e10` | FUN_01096e10 | [T-310-0x2b6e10-FUN_01096e10.md](T-310-0x2b6e10-FUN_01096e10.md) |
| `0x2fa92e` | `0x7458d` | memset | — |
| `0x2faa5c` | `0x2b6690` | FUN_01096690 | [T-310-0x2b6690-FUN_01096690.md](T-310-0x2b6690-FUN_01096690.md) |
| `0x2faabb` | `0x2b6bc0` | FUN_01096bc0 | [OBJECT-MOTION.md](OBJECT-MOTION.md) |
| `0x2faac6` | `0x2fa5d0` | FUN_010da5d0 | — |
| `0x2faaf3` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2fab00` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## `0x2fad50` — read_god_record_variant (1,795 bytes)

Inventory name `FUN_010dad50`; body SHA-256 `94d0068524a0f7652494b6ae2fecde556846d7dafabcf001440a2d19a9a5958d`;
557 decoded instructions over 1,795 bytes.

Direct callers: `0x2fc6b4`.

The second GOD reader. It clamps an incoming length the same way the first reader does, copies a `0x40`
header with `0xe54575` (memcpy) and clears one stack block with `0x7458d` (memset).
It derives four flag bits from one dword -- `and eax, 1`, `and ecx, 2`, `and ecx, 4` and `and ecx, 0x10`
-- and xors each into the flags dword at `+0x328`, so those four bits are toggled per load.
It tests the magic `0xf18f2bde`, then `0xe3bb47f1`; when the second matches it or-s 8 into the same
dword with `or dword ptr [ebx + 0x328], 8` and returns 1.
It hands the nested record to `0x2fa5d0`, calls `0x2f0af0` and `0x2fbe10`, and reports `Corrupt GOD file`
through `0x110f78a`/`0x110f7af` with line `0x1e5`; the body ends with `ret 4`.

| measured | value |
|---|---|
| constants | `0x10`, `0x40`, `0xe3bb47f1` |
| contracted calls | `0x2fa5d0` |
| clear | `0x7458d` |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\core\graphics\meshload.cpp` at `0x11d258c`
- `Corrupt GOD file` at `0x11d25c0`

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2fad82` | `0x74575` | memcpy | — |
| `0x2fad96` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2fadac` | `0x7458d` | memset | — |
| `0x2faea0` | `0x581a0` | FUN_00e381a0 | [T-336-0x581a0-FUN_00e381a0.md](T-336-0x581a0-FUN_00e381a0.md) |
| `0x2faead` | `0x581a0` | FUN_00e381a0 | [T-336-0x581a0-FUN_00e381a0.md](T-336-0x581a0-FUN_00e381a0.md) |
| `0x2faece` | `0x58580` | FUN_00e38580 | [T-336-0x58580-FUN_00e38580.md](T-336-0x58580-FUN_00e38580.md) |
| `0x2faf13` | `0x58640` | FUN_00e38640 | [T-336-0x58640-FUN_00e38640.md](T-336-0x58640-FUN_00e38640.md) |
| `0x2faf4c` | `0x40890` | FUN_00e20890 | [T-331-0x40890-FUN_00e20890.md](T-331-0x40890-FUN_00e20890.md) |
| `0x2fafc2` | `0x581f0` | FUN_00e381f0 | [T-333-0x581f0-FUN_00e381f0.md](T-333-0x581f0-FUN_00e381f0.md) |
| `0x2fafed` | `0x33250b` | FUN_0111250b | [CORE-DLMALLOC.md](CORE-DLMALLOC.md) |
| `0x2fb022` | `0x32fedb` | FUN_0110fedb | [T-186-0x32fedb-FUN_0110fedb.md](T-186-0x32fedb-FUN_0110fedb.md) |
| `0x2fb02e` | `0x33212a` | FUN_0111212a | [CORE-DLMALLOC.md](CORE-DLMALLOC.md) |
| `0x2fb0e6` | `0x58350` | FUN_00e38350 | [T-336-0x58350-FUN_00e38350.md](T-336-0x58350-FUN_00e38350.md) |
| `0x2fb0f3` | `0x58500` | FUN_00e38500 | [T-336-0x58500-FUN_00e38500.md](T-336-0x58500-FUN_00e38500.md) |
| `0x2fb11b` | `0x33250b` | FUN_0111250b | [CORE-DLMALLOC.md](CORE-DLMALLOC.md) |
| `0x2fb149` | `0x32fedb` | FUN_0110fedb | [T-186-0x32fedb-FUN_0110fedb.md](T-186-0x32fedb-FUN_0110fedb.md) |
| `0x2fb155` | `0x33212a` | FUN_0111212a | [CORE-DLMALLOC.md](CORE-DLMALLOC.md) |
| `0x2fb1a2` | `0x54260` | FUN_00e34260 | [T-333-0x54260-FUN_00e34260.md](T-333-0x54260-FUN_00e34260.md) |
| `0x2fb1eb` | `0x57c30` | FUN_00e37c30 | [T-333-0x57c30-FUN_00e37c30.md](T-333-0x57c30-FUN_00e37c30.md) |
| `0x2fb209` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2fb21e` | `0x7458d` | memset | — |
| `0x2fb2bd` | `0x74575` | memcpy | — |
| `0x2fb2f8` | `0x57c30` | FUN_00e37c30 | [T-333-0x57c30-FUN_00e37c30.md](T-333-0x57c30-FUN_00e37c30.md) |
| `0x2fb313` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2fb364` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2fb3bc` | `0x57c30` | FUN_00e37c30 | [T-333-0x57c30-FUN_00e37c30.md](T-333-0x57c30-FUN_00e37c30.md) |
| `0x2fb3d5` | `0x2f0af0` | FUN_010d0af0 | [T-522-0x2f0af0-FUN_010d0af0.md](T-522-0x2f0af0-FUN_010d0af0.md) |
| `0x2fb3f5` | `0x2fbe10` | FUN_010dbe10 | [T-332-0x2fbe10-FUN_010dbe10.md](T-332-0x2fbe10-FUN_010dbe10.md) |
| `0x2fb408` | `0x2fa5d0` | FUN_010da5d0 | — |
| `0x2fb441` | `0x32f78a` | FUN_0110f78a | [T-335-0x32f78a-FUN_0110f78a.md](T-335-0x32f78a-FUN_0110f78a.md) |
| `0x2fb44e` | `0x32f7af` | FUN_0110f7af | [DEBUG-ASSERT-REPORT-0x32f7af.md](DEBUG-ASSERT-REPORT-0x32f7af.md) |

## Limits

- The two readers are contracted at their length clamp, flag bits, array strides, magic dwords and assert line; the GOD record layout is not established.
- `0xe38640`, `0xe38350`, `0xe38500` and `0x10d0bd0` are recorded as call targets only.
- The meaning of bits 1 and 4 at `+0xfc` and of bits 1, 2, 4, 8 and 16 at `+0x328` is not established, only that they are written.
- The nested records recursed into by `0x2fa5d0` are not followed past the second level.

<!-- procedure-contracts:0x2fa5d0 0x2fad50 -->
