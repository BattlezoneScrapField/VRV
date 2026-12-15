# FUN_00f58fef (0x178fef)

- Ticket: T-332
- RVA: `0x178fef` / VA: `0xf58fef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 119 bytes, decoded 119 bytes, 34 instructions
- Body SHA256: `6c168539186e6f2b0f379c5b58a5fb7e11a0b01aa24171b21f33ff7966243d15`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x178fef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x178fef.txt`

<!-- procedure-contracts: 0x178fef -->

## Observed static contract
- Direct callees observed: 0x178c17 (FUN_00f58c17)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, cmp:5, jne:4, je:3, and:3, push:2, test:2, pop:2, call:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf59061, 0xf58c17, 0xf59061, 0xf59061, 0xf5902f, 0xf59061, 0xf59061, 0xf59061

## Supported behavioral claims
This body a 34-instruction body over 119 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, cmp:5, jne:4, je:3, and:3, push:2, test:2, pop:2. Branch census: {"calls_direct": 1, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x178c17 (FUN_00f58c17). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x178fef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00f58fef push esi
00f58ff0 push edi
00f58ff1 mov edi ecx
00f58ff3 mov esi dword ptr [edi + 0x478]
00f58ff9 cmp dword ptr [esi + 0x39fc] 0
00f59000 je 0xf59061
00f59002 call 0xf58c17
00f59007 mov edx eax
00f59009 test edx edx
00f5900b je 0xf59061
00f5900d cmp dword ptr [edx + 0x2ec] 0xb
00f59014 jne 0xf59061
00f59016 mov ecx dword ptr [edx + 0x810]
00f5901c test ecx ecx
00f5901e je 0xf5902f
00f59020 mov eax dword ptr [edi + 0x2e0]
00f59026 and eax 0xfffff
00f5902b cmp ecx eax
00f5902d jne 0xf59061
00f5902f mov ecx dword ptr [edx + 0x478]
00f59035 mov eax dword ptr [esi + 0x39e4]
00f5903b and eax dword ptr [ecx + 0x2750]
00f59041 cmp eax dword ptr [ecx + 0x2754]
00f59047 jne 0xf59061
00f59049 mov eax dword ptr [esi + 0x39dc]
00f5904f and eax dword ptr [ecx + 0x2758]
00f59055 cmp eax dword ptr [esi + 0x39e0]
00f5905b jne 0xf59061
00f5905d mov al 1
00f5905f jmp 0xf59063
00f59061 xor al al
00f59063 pop edi
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
