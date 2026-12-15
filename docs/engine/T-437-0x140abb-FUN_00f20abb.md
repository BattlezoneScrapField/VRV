# FUN_00f20abb (0x140abb)

- Ticket: T-437
- RVA: `0x140abb` / VA: `0xf20abb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 12 instructions
- Body SHA256: `2522f2dc42d861b2991c03bcdf476765cfdd4e8aff5d081a216411f1ce6add92`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-437-0x140abb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x140abb.txt`

<!-- procedure-contracts: 0x140abb -->

## Observed static contract
- Direct callees observed: 0xf3a43 (FUN_00ed3a43)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:4, call:2, push:1, test:1, je:1, and:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf20adc, 0xed3a43, 0xf34a61

## Supported behavioral claims
This body a 12-instruction body over 41 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, call:2, push:1, test:1, je:1, and:1, pop:1, jmp:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1}. Resolved callees (sample): 0xf3a43 (FUN_00ed3a43). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x140abb; no runtime behavior is claimed.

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
00f20abb push esi
00f20abc mov esi ecx
00f20abe mov eax dword ptr [esi]
00f20ac0 call dword ptr [eax + 0x204]
00f20ac6 mov ecx dword ptr [esi + 0x750]
00f20acc test ecx ecx
00f20ace je 0xf20adc
00f20ad0 call 0xed3a43
00f20ad5 and dword ptr [esi + 0x750] 0
00f20adc mov ecx esi
00f20ade pop esi
00f20adf jmp 0xf34a61
```

## Acceptance
The per-RVA result in [acceptance-t437.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t437.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-437` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
