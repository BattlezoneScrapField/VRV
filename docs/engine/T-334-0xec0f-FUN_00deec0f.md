# FUN_00deec0f (0xec0f)

- Ticket: T-334
- RVA: `0xec0f` / VA: `0xdeec0f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `bf1be0793448b0100f573a53f2fda54af8e300822632748a1ca8f53d7f1d1909`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xec0f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xec0f.txt`

<!-- procedure-contracts: 0xec0f -->

## Observed static contract
- Direct callees observed: 0xbf8ef (FUN_00e9f8ef), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9f8ef, 0xdeec3d, 0xdeec33, 0x110c88b, 0xdeec3d, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbf8ef (FUN_00e9f8ef), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xec0f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00deec0f push ebp
00deec10 mov ebp esp
00deec12 push esi
00deec13 mov esi ecx
00deec15 call 0xe9f8ef
00deec1a test byte ptr [ebp + 8] 1
00deec1e je 0xdeec3d
00deec20 test byte ptr [ebp + 8] 4
00deec24 jne 0xdeec33
00deec26 push esi
00deec27 mov ecx 0x14ad158
00deec2c call 0x110c88b
00deec31 jmp 0xdeec3d
00deec33 push 0x60
00deec35 push esi
00deec36 call 0xdeabb0
00deec3b pop ecx
00deec3c pop ecx
00deec3d mov eax esi
00deec3f pop esi
00deec40 pop ebp
00deec41 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
