# AddMaxPower (0xd303a)

- Ticket: T-338
- RVA: `0xd303a` / VA: `0xeb303a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 16 instructions
- Body SHA256: `edadff79574e3b55fbdaa22446b1a6a0bea9f45981c7e20167d6554167ee7b17`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd303a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd303a.txt`

<!-- procedure-contracts: 0xd303a -->

## Observed static contract
- Direct callees observed: 0x18275c (FUN_00f6275c)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, cmp:1, ja:1, jmp:1, xor:1, test:1, je:1, add:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb304e, 0xeb3050, 0xeb3060, 0xf6275c

## Supported behavioral claims
This body a 16-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:2, cmp:1, ja:1, jmp:1, xor:1, test:1, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x18275c (FUN_00f6275c). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd303a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00eb303a push ebp
00eb303b mov ebp esp
00eb303d mov ecx dword ptr [ebp + 8]
00eb3040 cmp ecx 0xf
00eb3043 ja 0xeb304e
00eb3045 mov ecx dword ptr [ecx*4 + 0x126d940]
00eb304c jmp 0xeb3050
00eb304e xor ecx ecx
00eb3050 test ecx ecx
00eb3052 je 0xeb3060
00eb3054 mov eax dword ptr [ecx + 0xc]
00eb3057 add eax dword ptr [ebp + 0xc]
00eb305a push eax
00eb305b call 0xf6275c
00eb3060 pop ebp
00eb3061 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
