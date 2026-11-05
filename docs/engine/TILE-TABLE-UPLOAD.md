# Tile table upload: `0x9b5d0`

The [coverage ledger](COVERAGE.md) attributes a procedure to a module when one of its instructions
references that module's `__FILE__` string. This page documents a single gap procedure whose bytes
never name a source file, so module binding does not place it; the contract is recovered directly
from the native body and its callees. The procedure has two direct call sites — `0x8ef81` and
`0x8f054`, both inside `FUN_00e6ef30` (`0x8ef30`) — and that caller is not contracted by any page,
so nothing here names what drives the upload.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2b9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x9b5d0.txt` (572 lines).

## Contract

#### `0x9b5d0` — two-layout tile table upload (1,844 bytes)

Inventory name `FUN_00e7b5d0`; body SHA-256 `03705447f1072835784593dbc039e126939d57ab24423bd0361a05edccb18efa`;
572 decoded instructions over 1,844 bytes; 10 direct call sites (4 distinct targets); 39 conditional
jumps, 14 direct jumps, 1 indirect jump (the six-entry dispatch table at `0xe7bd04`), 15 indirect
calls, 1 exit (`ret 8` at `0xe7bd01`); no strings. Direct callers: two, `FUN_00e6ef30` at `0x8ef81`
and `0x8f054`.

The body takes `this` in `ECX` and two stack records — record A at `[ebp+8]` and record B at
`[ebp+0xc]` — so the caller passes two pointers in addition to the object. It installs a `/GS`
cookie from `[0x123c034]` (xored with `EBP`, stored at `[ebp-0x10]`) and every exit re-xors and
calls the cookie check routine `0xe52e4c` before `ret 8`. Everything below is read from the decoded
instructions; the *purpose* reading ("copying tile-plane rows into a table object across COM-style
member dispatch") is a bounded hypothesis, named only where the member calls pin it.

**Argument and identity gates (pinned).** Records A and B must each have a non-zero `[rec+0x14]`
(`cmp ... ,0`; `je` exits with `0x80070057`), and each must carry the same object identity: `[A+0]`
equals `[B+0]`, `[A+4]` equals `[B+4]`, both equal `[this+0x10]` and `[this+0x14]` respectively,
`[A+8]` equals `[this+4]>`, and `[B+8]` equals `[this+0]` — any mismatch returns `0x8000ffff`
(`0xe7bcdb`). The dispatch object `[this+0x18]` must be non-null, or `0x80004003` (sites
`0xe7b66d`–`0xe7b676`).

**Dispatch preparation (pinned).** The scalar `[esi+4]` — pinned equal to `[A+4]` by the identity
gate — becomes a `level` argument with one substitution: if it equals `0x1d` the body uses `0x1c`
instead (`cmp ecx,0x1d`; `mov eax,0x1c`; `cmove ecx,eax` at `0xe7b67b`–`0xe7b68a`). The body then
calls two members of `[esi+0x18]`'s vtable. The first, member `+0x14` at `0xe7b6ff`, receives three
stack references: the nine-field struct at `[ebp-0x3c..-0x1c]` (`[A+0]`, `[A+4]`, `1`, `1`, the
level, `1`, `0`, `0`, `8`), the three-field struct at `[ebp-0x84..-0x7c]` (`[A+0x14]`, `[A+0xc]`,
`[A+0x10]`), and the out-object slot `[ebp-0x6c]`; a negative result exits. The second, member
`+0x1c` at `0xe7b75d`, receives the struct at `[ebp-0xa4..-0x90]` (the level, `4`, a zero pair,
`1`), the object produced by the first call, and the out-object slot `[ebp-0x64]`; its `HRESULT`
is kept in `[ebp-0x48]`, and a negative result exits through `0xe7bca1`, which releases the
out-object and returns it as the function value. Both out-objects are released through the member
`+8` (release) of their own vtables at `0xe7bcb6` and `0xe7bcd4` on every exit that reaches the
cleanup.

**Tile discriminator (pinned).** The dword `[esi]` (pinned equal to `[A+0]`) must lie in
`0x5e..0x63`: the body computes `[esi]-0x5e`, rejects anything above `5` with `0x8000ffff`
(`0xe7b774`–`0xe7b777`), and dispatches through a six-entry jump table at `0xe7bd04`. Values
`0x5e`–`0x60` enter at `0xe7b788` with the layout flag `[ebp-0x41]` clear; values `0x61`–`0x63`
enter at `0xe7b784`, which sets the flag clear before continuing — so the two layouts differ
exactly in what the flag later selects.

**Per-tile descriptors (pinned).** The table object is `[esi+0x1c]`, required non-null or
`0x8000ffff`. The body derives `TileX = max(1, ([esi+0x10]+3)>>2)` and
`TileY = max(1, ([esi+0x14]+3)>>2))`, takes `total = TileX*TileY` (sites `0xe7b7ab`–`0xe7b7c9`),
and loops over the total in chunks of at most `0x40` (`0xe7b7d9`–`0xe7b7d1`). Each chunk calls the
table object's `Map` member `+0x38` (arguments `[esi+0x44], 0, 4, 0, &[ebp-0xb0]`) and writes one
32-byte descriptor — two `movups` stores (`0xe7b82b`–`0xe7b850`) carrying `[A+0]` (dword), `TileX`,
`[esi]`, the running offset `[ebp-0x5c]`, the float `[esi+8]` at `[ebp-0x18]`, and the whole-total
counter `[ebp-0x4c]` — then calls the `Unmap` member `+0x3c` (`0xe7b85a`). The running offset
advances by the chunk and the remaining count is decremented at `0xe7bbca`–`0xe7bbcf`.

**Two layout paths (pinned).** The layout flag selects between two fills. When set
(`0xe7b86a`), the body first calls its helper `FUN_00e7c2b0` (`0xe7c2b0`) with
`(table, [esi+0x54], &[ebp-0x74], 2, [esi+0x44], [esi+0x24], max(1,(chunk+3)>>2))`; if byte
`[esi+0xd]` is set it then loops three times (`0xe7b8b7`–`0xe7b976`), each iteration mapping the
same table, filling a descriptor in which field `+0x14` is read from the three-dword table
`[0x1178274]` (`mov eax,[eax*4+0x1178274]` at `0xe7b9fa`), unmapping, and calling the helper with
args from `[esi+0x58]`, `[esi+0x24]`, `[esi+0x30]`, `[esi+0x28]`, `[esi+0x34]` and the
chunk-derived row count, with the width/height pair swapped by the loop index parity; if byte
`[esi+0xc]` is set it loops twice (`0xe7b990`–`0xe7ba4f`) with the two-dword table `[0x1178280]`
(`0xe7b9d3`) and target `[esi+0x5c]`, and the same parity-swapped pair; it finishes with a helper
call through `[esi+0x60]`/`[esi+0x40]` (`0xe7ba8a`–`0xe7babe`). When the flag is clear
(`0xe7ba8f`), it instead calls the helper through `[esi+0x48]` first (same argument shape), loops
ten times (`0xe7bad0`–`0xe7bb91`) with target `[esi+0x4c]` and a row count of
`max(1, (chunk+1)>>1)`, and finishes through `[esi+0x50]`/`[esi+0x40]` (`0xe7bbb8`). The helper
itself is an inventory entry (`FUN_00e7c2b0`, 124 bytes) that drives further members (`+0x10c`,
`+0x110`, `+0x114`) of the table object's vtable; it is not contracted here.

**Row copy out of a mapped buffer (pinned).** When the loop exhausts (or the path skips to the
release at `0xe7bbda`), the body calls `FUN_00e7c230` (`0xe7c230`, 123 bytes) on the table object,
then calls the member `+0xbc` (args `[esi+0x3c]`, `[esi+0x38]`) and maps through `+0x38` again
(args `[esi+0x3c], 0, 1, 0, &[ebp-0xd4]`). The source stride is `TileX` shifted four bits left
(`shl eax,4` at `0xe7bc1c`), i.e. `TileX*16` bytes; the row count is
`max(1, ([B+4]+3)>>2)` (`0xe7bc23`–`0xe7bc4b`), and the loop at `0xe7bc60` copies each row with
`memcpy` (`0xe54575`, the six-byte inventory thunk) — destination the running pointer from
`[B+0x14]` advancing `[B+0xc]` bytes per row, source the mapped buffer advancing `TileX*16` bytes
per row, size `[B+0xc]`. It unmaps through `+0x3c` (args `0`, `[esi+0x3c]`) at `0xe7bc95`.

**Exit lanes.** Any failure after the out-objects exist escapes through `0xe7bca1`, which calls
the release member on `[ebp-0x64]` when it is set and returns the failing `HRESULT` kept in
`[ebp-0x48]` (`0x8000ffff` on the mismatches, `0x80070057` on the null-record gates,
`0x80004003` on the null dispatch object). Success returns `0` through the same cleanup; there is
one exit instruction, and both cleanup lanes converge on it through the cookie check.

## Limits

Direct evidence ends at the two calling frames: `FUN_00e6ef30` is not contracted by any page, so
what supplys records A and B is not named. The member dispatch targets (`+0x14`, `+0x1c`, `+0x38`,
`+0x3c`, `+0xbc` and the release `+8`) are read off vtables held in the object graph, so no member
address is named. The 4-by-4 tiling arithmetic is pinned by the `+3>>2` shifts; what the six
discriminator values `0x5e..0x63` mean, and what the three-dword and two-dword tables at
`[0x1178274]` and `[0x1178280]` enumerate, is not in the bytes this page reads — the page records
the reads and stops there. The helpers `FUN_00e7c2b0` and `FUN_00e7c230` are inventory entries
whose bodies this page does not re-contract.

Regenerate with `python tools/coverage_ledger.py`; verify with `python tools/verify_coverage.py`.
