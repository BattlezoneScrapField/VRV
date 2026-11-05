# Grid-record builder: `0x25fb70`

The [coverage ledger](COVERAGE.md) attributes a procedure to a module when one of its instructions
references that module's `__FILE__` string. This page documents a single gap procedure whose
bytes never name a source file, so module binding does not place it; the contract is recovered
directly from the native body and its callees.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x25fb70.txt`.

## Contract

#### `0x25fb70` — grid-record builder (1,850 bytes)

Inventory name `FUN_0103fb70`; body SHA-256 `f5cfe36ddc982de7a10aaf0defa4db69820c051933342eb9f0a3b0e8cf6ba7c7`;
465 decoded instructions over 1,850 bytes;
5 direct call sites (5 distinct targets). One direct caller: `0x2632a8` (inside `FUN_01043260`).

This procedure fills a 2D grid of 28-byte (`0x1c`) records and then wraps the filled buffer in a newly
allocated render object. The two signed 16-bit grid dimensions are read from `this + 0xb5c` and
`this + 0xb5e`; the record cursor advances by `0x1c` per cell and the two dims are iterated with
`+0x10` padding. The object it builds is allocated through `FUN_010a6c50` (`0x2c6c50`), whose only
string literal is `VBGetDynamic`; three of its callees (`0x2c6730`, `0x2c6c50`, `0x2c8a30`) are also
called together by `FUN_01014bc0`, `FUN_01014d00`, `FUN_01016090` and `FUN_010402c0`, so the body is
one member of a shared render-object construction family.

**Grid traversal.** A mode byte at `[0x12fae50]` selects one of four traversal branches (values 1, 2,
3 and the default); all four converge on the same per-cell write. Each cell forms a packed index:
each axis is passed through the `[0x123d730]` sign gate (`xor` + `cmovns`), decomposed with `sar 4`
(coarse tile) and `and 0xf` (4-bit sub-cell) and combined by successive `shl 8`/`add`, producing a
table index that reads `[edx*4 + 0x12fb0b0]`. Addresses above the `0xfff` window fall back to the
constant at `[0x12faf60]`.

**Per-record layout (stride `0x1c`).** The write cursor pair (`ebx` for the first dword, `esi = ebx+0x14`
for the tail) advances by `0x1c` together. The first dword (`[ebx]`) and the `[esi-0x10]`/`[esi-0xc]`
pair hold floats scaled by `[0x12facd4]` (the int cell index converted with `cvtdq2ps` and
multiplied). The four tail dwords are set per branch: the default branch writes `1.0` to all four;
the mode-1 branch writes `0.5` to `[esi-8]`/`[esi-4]`/`[esi]` and `1.0` to `[esi+4]`; the mode-2
branch writes `1.0`, the `fsubr`-combined height float, `0` and `1.0`. The mode-3 branch instead reads
three bytes at `[cell + table + 0x458..0x45a]`, uses each as an index into the dword table
`[0xb6b9fd8]`, and stores the three looked-up dwords into `[edx-8]`/`[edx-4]`/`[edx]` with `1.0` at
`[edx+4]` — a per-channel byte-to-dword lookup table. The one float read from `[table + cell*4 + 0x58]`
is scaled by `[0x11fd0cc]` (`0x3b808081`) through `call [0x11337d4]` and combined with `fsubr`; other
branches use the constant at `[0x12fae5c]`.

**Render object.** After the grid is filled the body allocates a `0x140`-byte object with
`FUN_0110df68` (`0x32df68`), initialises it with `FUN_010a8a30` (`0x2c8a30`), installs the vtable at
`0x11ccd70`, adds the incoming vector from `[ebp+8]` into `+0x100..0x108`, copies state words from
`0x13dc09c`/`0x13dc304`/`0x12461c4`/`0x12f8e04` into `+0xac`/`+0x24`/`+0x110`/`+0xb4`, computes a
squared distance from `[0x13dc2a0]+0xc0..0xc8` against `this+0xb64..0xb6c` into `+0x130`, stores the
grid dims (`0x190000`), a tag (`0x20`), the buffer base and `this` into the object, and finishes with
`FUN_010a9500` (`0x2c9500`).

The reference globals live outside `.text` and their exact backing size is not decoded here; the role
of `0x12fb0b0` (the indexed data table the packed cell address reads) is inferred from how the packed
address is consumed. The leading 3 dwords of each record are written as floats and the remaining four
are constant, which is consistent with a position/height vertex plus material/weight fields, but the
exact semantic naming of those fields is a bounded hypothesis: the procedure has no string literals
and no module `__FILE__` reference.

<!-- procedure-contracts: 0x25fb70 -->