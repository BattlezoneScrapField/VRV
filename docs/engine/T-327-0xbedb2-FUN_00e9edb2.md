# FUN_00e9edb2 (0xbedb2)

- Ticket: T-327
- RVA: `0xbedb2` / VA: `0xe9edb2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 205 bytes, decoded 205 bytes, 63 instructions
- Body SHA256: `38190f4ffd71b7e55c0b58661bbdc98e6b56bbf34d470775c970e99361c0f57b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0xbedb2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbedb2.txt`

<!-- procedure-contracts: 0xbedb2 -->

## Observed static contract
- Direct callees observed: 0x2714ca (FUN_010514ca), 0x271ac0 (FUN_01051ac0)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:13, mov:9, lea:5, je:4, test:3, movss:3, pop:3, subss:2, mulss:2, comiss:2, seta:2, call:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 8
- Image immediates referenced: 0xe9ee79, 0xe9ee79, 0x11fd5d8, 0xe9ee71, 0xe9ee6c, 0x10514ca, 0x1051ac0, 0xe9ee7b

## Supported behavioral claims
This body a 63-instruction body over 205 retained bytes with 0 observed direct callers. Mnemonic profile: push:13, mov:9, lea:5, je:4, test:3, movss:3, pop:3, subss:2. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x2714ca (FUN_010514ca), 0x271ac0 (FUN_01051ac0). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xbedb2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 63 instructions)
```asm
00e9edb2 push ebp
00e9edb3 mov ebp esp
00e9edb5 sub esp 0x10
00e9edb8 push esi
00e9edb9 mov esi ecx
00e9edbb push edi
00e9edbc mov eax dword ptr [esi + 0x478]
00e9edc2 mov edi dword ptr [eax + 0x45e8]
00e9edc8 test edi edi
00e9edca je 0xe9ee79
00e9edd0 mov edx dword ptr [edi + 0x19c]
00e9edd6 test edx edx
00e9edd8 je 0xe9ee79
00e9edde cmp byte ptr [eax + 0x45dc] 0
00e9ede5 movss xmm0 dword ptr [esi + 0x80]
00e9eded movss xmm1 dword ptr [esi + 0x88]
00e9edf5 subss xmm0 dword ptr [esi + 0x980]
00e9edfd subss xmm1 dword ptr [esi + 0x988]
00e9ee05 mulss xmm0 xmm0
00e9ee09 mulss xmm1 xmm1
00e9ee0d addss xmm1 xmm0
00e9ee11 movss xmm0 dword ptr [0x11fd5d8]
00e9ee19 je 0xe9ee71
00e9ee1b comiss xmm0 xmm1
00e9ee1e push ebx
00e9ee1f seta bl
00e9ee22 test bl bl
00e9ee24 je 0xe9ee6c
00e9ee26 push ecx
00e9ee27 lea eax [ebp - 4]
00e9ee2a push eax
00e9ee2b lea eax [ebp - 8]
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
