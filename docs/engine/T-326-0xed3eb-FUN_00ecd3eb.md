# FUN_00ecd3eb (0xed3eb)

- Ticket: T-326
- RVA: `0xed3eb` / VA: `0xecd3eb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 12 instructions
- Body SHA256: `1105d8886741abd5be3963b9ebfe933b999ef673798251227660d4916be8dd8a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0xed3eb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xed3eb.txt`

<!-- procedure-contracts: 0xed3eb -->

## Observed static contract
- Direct callees observed: 0xf30ff (FUN_00ed30ff), 0xedc8a (FUN_00ecdc8a)
- Direct callers observed (3 total): 0xfc42b (FUN_00edc418), 0x193354 (FUN_00f72e26), 0x2f6fc3 (FUN_010d48d0)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: test:2, jne:2, call:2, push:1, cmp:1, je:1, mov:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecd404, 0xecd404, 0xecd409, 0xed30ff, 0xecdc8a

## Supported behavioral claims
This body a 12-instruction body over 37 retained bytes with 3 observed direct callers. Mnemonic profile: test:2, jne:2, call:2, push:1, cmp:1, je:1, mov:1, pop:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xf30ff (FUN_00ed30ff), 0xedc8a (FUN_00ecdc8a). Direct callers (sample): 0xfc42b (FUN_00edc418), 0x193354 (FUN_00f72e26), 0x2f6fc3 (FUN_010d48d0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xed3eb; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00ecd3eb push ecx
00ecd3ec cmp cl 1
00ecd3ef je 0xecd404
00ecd3f1 mov eax dword ptr [0x186194c]
00ecd3f6 test eax 0x400
00ecd3fb jne 0xecd404
00ecd3fd test eax 0x800
00ecd402 jne 0xecd409
00ecd404 call 0xed30ff
00ecd409 call 0xecdc8a
00ecd40e pop ecx
00ecd40f ret
```

## Acceptance
The per-RVA result in [acceptance-t326.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t326.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-326` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
