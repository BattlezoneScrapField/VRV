# Key-gated command dispatcher over state flags and a sibling handler family: `0x21697c`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__`
literal and no printable string operand, so module binding does not place it and its evidence is
numeric. It is the second dispatcher of this shape in the inventory, beside the
[hash-keyed parameter dispatcher](HASH-KEYED-PARAM-DISPATCH.md) (`0x102c45`, 38 keys into global
settings). This one dispatches a larger key space through a deeper compare tree, and its leaves do
not write settings: they flip boolean and word state across a spread of globals, delegate guarded
work into a 22-member sibling family (`0xff709e`–`0xff75a7`), plumb one array element through three
conversion helpers, or return a computed answer. This page documents the measured structure, the
exact counts, and what the bytes do not settle.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x21697c.txt` (421 lines),
census record at `evidence/deep/coverage/scout-t60-0x21697c.json`.
Regenerate both with `python evidence/deep/coverage/scout-t60-capture.py`.

## Contract

#### `0x21697c` — key-gated flag/delegate dispatcher (1,826 bytes)

Inventory name `FUN_00ff697c`; body SHA-256 `54630f9c3ae1a8bb14a79c24ab55bf9988b4c07f49c75f2e04ac0c735b2d2062`;
421 decoded instructions over 1,826 bytes; 27 direct call sites (26 distinct targets, including the
`__security_check_cookie` epilogue call at `0x217097`) and exactly one indirect call — the import
slot `[0x1133978]` at `0x217044`; 107 conditional jumps, 62 direct jumps, one bare `ret`
(`0x21709d`), two `movss`, no string references. One direct caller: `0x21785a` (inside
`FUN_00ff75f6`, itself a member of the delegated sibling family, so the body sits inside the same
call neighbourhood it dispatches into).

**Calling convention (pinned).** Register pair entry, two stack arguments, caller-cleaned: the
32-bit key arrives in `ECX`; the loaded index in `EDX` is saved to `ESI` at `0xff6993`; `[ebp+8]`
is a count and `[ebp+0xc]` a base pointer, reloaded into `EDX` at entry (`0xff6993`) and indexed
`[edx + esi*4]` at three sites (`0xff6b53`, `0xff6dc2`... `0xff6db8`, `0xff6e9d`). Every guarded
leaf opens with the same pair `cmp esi, dword ptr [ebp+8]; jge 0xff708e` — the shared exit at
`0xff708e` returns 1 via `xor eax, eax; inc eax` — so the index must be below the count for the
leaf to do anything. The pair of bare `push ecx` stack locals hold the cookie.

**Key tree (pinned counts).** Dispatch is a balanced-enough compare tree: 15 pivot levels load a
key with `mov eax, <imm>` and branch `cmp ecx, eax; ja/je` (`0x6f29b317`, `0x37042b6e`,
`0x26485e81`, `0x15346d8c`, `0x2a2b1d63`, `0x4cf40b36`, `0x47bbf081`, `0x60f985e5`, `0xc39968ba`,
`0x9e477c8a`, `0x8c9cf4aa`, `0xb4bb0243`, `0xe6ef8f6f`, `0xddfd991b`, `0xfbad40c3`), then 55 leaf
levels compare `cmp ecx, <imm>` with `je`/`jne`-default (`0x49a4d18` through `0xff83df0d`, the
smallest `0x049a4d18`, the largest `0xff83df0d`). Three pivot keys are themselves handled leaves
(their `je` targets do work: `0x15346d8c` → `[0x126b168] = 1`, `0x26485e81` → the selector-5
shared block, `0xddfd991b` → `byte [0x12a2414] = 1`). Every miss lands on the default exit at
`0xff708e`, so unknown keys are indistinguishable from handled flag-leaf returns (both return 1).

**Leaf action classes (pinned counts).** The 55 leaves resolve into five measured classes:

- **State writes (28 leaves).** A byte or dword is written at a fixed global: single-byte writes
  (`0x126b32c`, `0x123dc5e` — both `0` and `1` from different keys, `0x123ce43`, `0x12a23ba`
  — likewise both values, `0x12a23bb`, `0x13bb0b5`, `0xb6ce2db`, `0x1263dd5`, `0x1247377`,
  `0x126d8db`, `0x123d474`, `0x123d475`, `0x12a2415`, `0x12a2414`, `0x126aecc`, `0x123d6d7`,
  `0x126b376`, `0x129aa0e`, `0x129aa12`, `0x129aa10`, `0x129a616`, `0x129a9fb`, `0x12a2e1f`,
  plus through the object pointer `[0x12a2ec0]`: byte `+0xc`, `+0xe`, `+0x4b8`, `+0xda`), dword
  writes (`[0x126b168] = 1`, `[0x126b314] = 1`, `[0x123d734] = 3` and `= 1` from different keys,
  `[0x1263dc8]/[0x1263dc4] = 1` as a pair), and three clear-to-zero stores
  (`and dword [0x123d588], 0`, `[0x123d580], 0`, `[0x123d584], 0`) plus one
  `or dword [0x1861404], 0x10`. Several `0x12a2***` state locations are also the
  [grid record builder's](FUN3D-TESSELLATION-MESH-BUILDER.md) mode byte neighbourhood
  (`0x12fae50` is fifteen bytes away from `0x12fae5c`), but the pages do not connect them beyond
  the address bookkeeping.
- **Guarded delegation (22 leaves, 22 distinct callees).** After the guard, every one of these
  loads `ecx = esi` (or a variant) and calls one sibling: `0xff709e`, `0xff70ea`, `0xff71bc`,
  `0xff71df`, `0xff7236`, `0xff725f`, `0xff7282`, `0xff72a5`, `0xff72c6`, `0xff72fd`, `0xff731b`,
  `0xff7352`, `0xff739b`, `0xff73b4`, `0xff73ed`, `0xff740f`, `0xff743a`, `0xff7494`, `0xff74bf`,
  `0xff7567`, `0xff7596`, `0xff75a7` — each call falls into the exit at `0xff7091` *without*
  overwriting `eax`, so the callee's return value becomes this body's return value. Two argument
  conventions exist inside the delegation: `ecx = esi, edx = [ebp+8]`-reloaded (six sites:
  `0xff7282`, `0xff725f`, `0xff72fd`, and the families keyed by `push edx; mov edx, [ebp+8]` at
  `0xff6a72`, `0xff6e4c`, `0xff6f5f`) and the plain `ecx = esi` form (the rest). Two keys share one
  target (`0x3c482c13` and `0xfd827d5a` both resolve to the `0xff73ed` call at `0xff7079`), and
  `0xff71df`'s site is uniquely guarded a second time on `esi + 1` (`0xff7047`: `lea eax, [esi+1];
  cmp eax, [ebp+8]; jge` — the delegate gets `ecx = esi` but only runs when the *next* index is in
  range). Two more delegates take flags instead of an index: `0x9ea319ae` → `push ecx; call
  0xff743a; pop ecx` and `0xb4bb0243` → `push 1; jmp 0xff6ecc` (the shared `push ecx; call
  0xff7494; pop ecx` block at `0xff6ecd`). One key runs its callee unguarded — `0xadb6dd1` jumps
  straight to `call 0xfb2600` with the entry registers untouched, so `ECX` is still the key.
- **Element plumbing (3 leaves).** Three guarded leaves consume one element of the `[ebp+0xc]`
  array: `0x324bb051` pushes `[edx+esi*4]`, the constant `0x11a1bf8` and an output slot
  (`[ebp-8]`) into `FUN_00ded980` (`0xded980`), then `movss`es the resulting float into the global
  `[0x12a2418]` and exits through `0xff6dc2` (return 2); `0xb11241e0` loads `ecx = [edx+esi*4]`
  and calls `FUN_00fb0e8c` (`0xfb0e8c`), again exiting through `0xff6dc2`; the pivot-keyed
  `0x6f29b317` block pushes `0x7ff`, `[edx+esi*4]` and `0x12a2620` into the import slot
  `[0x1133978]`, then writes `byte [0x12a2e1f] = 0` and exits through `0xff6dc2`. The import slot
  `0x1133978` sits beside the `0x11337a0`/`0x11337d4` slots the sibling pages report; its import
  name is not resolved here.
- **Selector-driven shared call (3 leaves).** Three keys funnel into the same block
  `0xff6dba`–`0xff6dc2`: `mov edx, dword [edx+esi*4]; call FUN_00fb7e42` with the selector still in
  `ecx` — key `0x8bde6bf1` passes `0` (`xor ecx, ecx`), pivot `0x26485e81` passes `5` (push/pop at
  `0xff6a8b`), `0x4fa7edbb` passes `6` (`0xff6c9d`). All three then `push 2; pop eax` — the return
  value 2 is *synthesised*, not carried from `FUN_00fb7e42`.
- **Computed answers (2 leaves).** `0xe29ff6a4` and `0xbe2ac82d` share the block at `0xff6fd9`:
  `xor eax, eax; cmp esi, [ebp+8]; setl al; inc eax` — the return value is `2` when the index is
  below the count and `1` otherwise, i.e. a bounded "has next argument" answer that never calls a
  sibling and writes no state.

**Return protocol (pinned, bounded).** At `0xff7091` (the only exit block besides the cookie
epilogue at `0xff7091`→`0x21709d`) the value in `EAX` leaves the function unchanged: 1 for flag
leaves and misses, 2 for the three plumbing/selector leaves, computed by `setl` on the two
answer leaves, and untouched from the callee for the 22 delegated leaves (with the six
`edx`-convention and two flag-arg sites among them). No key writes a value and also returns
something other than 1 or a callee `eax`.

## Limits

- Key-to-action meaning is not established by these bytes: 55 keys are opaque 32-bit immediates,
  the globals they write carry no printable names, and no call reachers a string-annotated body.
  The address bookkeeping is exact; the semantic naming (flag ⟷ command) is not.
- The delegated sibling family (`0xff709e`–`0xff75a7`, 22 bodies, 203–316 bytes by the
  [procedure descriptions](PROCEDURE-DESCRIPTIONS.md)) is counted, not decoded; this page claims
  call targets, not call order or per-callee behaviour. The one caller inside the family
  (`0x21785a` in `FUN_00ff75f6`) shows the neighbourhood recurses on itself, which is why the
  family members cannot be attributed a layer order from call direction alone.
- `FUN_00ded980`'s literal `0x11a1bf8` and output slot `[ebp-8]` match a string-to-float parse by
  shape (one `movss` of the parsed result); the content of `0x11a1bf8` is not read here.
- The three far operands `0xb6ce2db`, `0x13bb0b5` and `0x1861404` lie outside the module's mapped
  byte span in this capture, exactly as `0x0b6b9fd8` does on the
  [grid-batch page](VB-DYNAMIC-GRID-BATCH-0x121.md); their backing memory is not in the capture
  and their values are not read from these bytes.
- The import slot `[0x1133978]` call shape (`(dst, element, 0x7ff)` with a following `byte
  [0x12a2e1f] = 0`) is bounded by the guard and the store; the import's behaviour is not decoded.
- No instruction was executed; the 1/2 return protocol is a count agreement over the leaves, not a
  runtime observation.

Regenerate the ledger with `python tools/coverage_ledger.py`; verify with
`python tools/verify_coverage.py`, `python tools/verify_gap_top.py`,
`python tools/verify_procedure_descriptions.py` and `python tools/verify_engine_docs.py`.

<!-- procedure-contracts: 0x21697c -->
