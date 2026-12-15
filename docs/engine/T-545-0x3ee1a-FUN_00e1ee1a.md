# FUN_00e1ee1a (0x3ee1a)

- Ticket: T-545
- RVA: `0x3ee1a` / VA: `0xe1ee1a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 149 bytes, decoded 149 bytes, 65 instructions
- Body SHA256: `d978d08c5e9afe5b03be1c6e8ec70994d3cf5988c5987dc9d353c9e5e575c451`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-545-0x3ee1a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3ee1a.txt`

<!-- procedure-contracts: 0x3ee1a -->

## Observed static contract
- Direct callees observed: 0x3f1dd (FUN_00e1f1dd)
- Direct callers observed (2 total): 0x3e5b9 (FUN_00e1e4bf), 0x3f07a (unnamed)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:21, push:11, test:5, and:4, jne:4, jmp:4, pop:4, je:3, xor:2, cmp:2, sub:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0xe1ee33, 0xe1ee35, 0xe1ee45, 0xe1ee4b, 0xe1ee59, 0xe1ee5b, 0xe1ee8b, 0xe1ee69

## Supported behavioral claims
A 65-instruction body over 149 retained bytes with 2 observed direct callers. Mnemonic profile: mov:21, push:11, test:5, and:4, jne:4, jmp:4, pop:4, je:3, xor:2, cmp:2, sub:1, lea:1. Branch census: {"calls_direct": 1, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x3f1dd (FUN_00e1f1dd). Direct callers (sample): 0x3e5b9 (FUN_00e1e4bf), 0x3f07a (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3ee1a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00e1ee1a push ebp
00e1ee1b mov ebp esp
00e1ee1d and esp 0xfffffff8
00e1ee20 mov eax dword ptr [ebp + 0x20]
00e1ee23 sub esp 0xc
00e1ee26 push ebx
00e1ee27 push esi
00e1ee28 mov esi ecx
00e1ee2a push edi
00e1ee2b test eax eax
00e1ee2d jne 0xe1ee33
00e1ee2f xor edx edx
00e1ee31 jmp 0xe1ee35
00e1ee33 mov edx dword ptr [eax]
00e1ee35 mov ecx dword ptr [ebp + 0x14]
00e1ee38 mov eax dword ptr [ebp + 0x28]
00e1ee3b test ecx ecx
00e1ee3d jne 0xe1ee45
00e1ee3f and dword ptr [esp + 0x10] ecx
00e1ee43 jmp 0xe1ee4b
00e1ee45 mov ecx dword ptr [ecx]
00e1ee47 mov dword ptr [esp + 0x10] ecx
00e1ee4b mov ecx dword ptr [ebp + 8]
00e1ee4e mov ebx dword ptr [ebp + 0x1c]
00e1ee51 test ecx ecx
00e1ee53 jne 0xe1ee59
00e1ee55 xor edi edi
00e1ee57 jmp 0xe1ee5b
00e1ee59 mov edi dword ptr [ecx]
00e1ee5b cmp dword ptr [ebp + 0x10] ebx
00e1ee5e je 0xe1ee8b
00e1ee60 cmp ebx eax
```

## Acceptance
The per-RVA result in [acceptance-t545.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t545.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-545` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
