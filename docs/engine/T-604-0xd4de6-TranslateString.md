# TranslateString (0xd4de6)

- Ticket: T-604
- RVA: `0xd4de6` / VA: `0xeb4de6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 17 bytes, decoded 17 bytes, 6 instructions
- Body SHA256: `b5e24b1dff28ce4fa2ada75561c5e5558a0e01d6d5650083ccd93503bbee41e3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4de6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4de6.txt`

<!-- procedure-contracts: 0xd4de6 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: mov:3, push:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x118d9c4, 0xffdb72

## Supported behavioral claims
A 6-instruction body over 17 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:1, pop:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4de6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00eb4de6 push ebp
00eb4de7 mov ebp esp
00eb4de9 mov edx dword ptr [ebp + 8]
00eb4dec mov ecx 0x118d9c4
00eb4df1 pop ebp
00eb4df2 jmp 0xffdb72
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
