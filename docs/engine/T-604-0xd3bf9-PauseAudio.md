# PauseAudio (0xd3bf9)

- Ticket: T-604
- RVA: `0xd3bf9` / VA: `0xeb3bf9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 12 instructions
- Body SHA256: `88cf630b63c3d8ed74454c179bdf60bc563e80662de0eb2bb2ee3ad3b67951b1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3bf9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3bf9.txt`

<!-- procedure-contracts: 0xd3bf9 -->

## Observed static contract
- Direct callees observed: 0xf36fa (FUN_00ed36fa)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, je:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xed36fa, 0xeb3c12, 0xed3723

## Supported behavioral claims
A 12-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, je:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xf36fa (FUN_00ed36fa). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3bf9; no runtime behavior is claimed.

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
00eb3bf9 push ebp
00eb3bfa mov ebp esp
00eb3bfc mov ecx dword ptr [ebp + 8]
00eb3bff call 0xed36fa
00eb3c04 test eax eax
00eb3c06 je 0xeb3c12
00eb3c08 mov dl 1
00eb3c0a mov ecx eax
00eb3c0c pop ebp
00eb3c0d jmp 0xed3723
00eb3c12 pop ebp
00eb3c13 ret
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
