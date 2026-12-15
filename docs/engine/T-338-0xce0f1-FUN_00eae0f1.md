# FUN_00eae0f1 (0xce0f1)

- Ticket: T-338
- RVA: `0xce0f1` / VA: `0xeae0f1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 22 instructions
- Body SHA256: `77fc7d5ff7b351675ab2a935409e9beb57443ce7f3e56efbf0212461a70d3f5b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xce0f1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xce0f1.txt`

<!-- procedure-contracts: 0xce0f1 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:7, and:3, push:2, call:2, test:2, je:2, movzx:1, btr:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xeae11d, 0xeae132

## Supported behavioral claims
This body a 22-instruction body over 67 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, and:3, push:2, call:2, test:2, je:2, movzx:1, btr:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xce0f1; no runtime behavior is claimed.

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
00eae0f1 push esi
00eae0f2 mov esi ecx
00eae0f4 mov ecx dword ptr [esi + 0x28]
00eae0f7 call 0xdeb37d
00eae0fc test eax eax
00eae0fe je 0xeae11d
00eae100 mov ecx dword ptr [esi + 0x14]
00eae103 movzx edx word ptr [eax + 0x4a6]
00eae10a mov ecx dword ptr [ecx + 0x2e8]
00eae110 and ecx 0xf
00eae113 btr edx ecx
00eae116 mov word ptr [eax + 0x4a6] dx
00eae11d and dword ptr [esi + 0x28] 0
00eae121 mov ecx dword ptr [esi + 0x18]
00eae124 test ecx ecx
00eae126 je 0xeae132
00eae128 mov eax dword ptr [ecx]
00eae12a push 1
00eae12c call dword ptr [eax]
00eae12e and dword ptr [esi + 0x18] 0
00eae132 pop esi
00eae133 ret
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
