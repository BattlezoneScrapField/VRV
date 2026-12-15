# FUN_00f7ba8a (0x19ba8a)

- Ticket: T-335
- RVA: `0x19ba8a` / VA: `0xf7ba8a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 214 bytes, decoded 214 bytes, 66 instructions
- Body SHA256: `8b6a097f9f5445b9d2c0e92f4a0563ab74ea2fe5f0c06b02bc61c3c504fe6e47`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x19ba8a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19ba8a.txt`

<!-- procedure-contracts: 0x19ba8a -->

## Observed static contract
- Direct callees observed: 0x22828 (FUN_00e02828), 0xa309e (FUN_00e8309e), 0xe6ce (FUN_00dee6ce), 0xe868 (FUN_00dee868), 0x15cb50 (FUN_00f3cb50), 0x131298 (FUN_00f11298)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "jumps_conditional": 12, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, test:7, je:7, call:6, cmp:5, push:4, pop:4, jne:2, inc:2, jmp:2, jns:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf7bb59, 0xe02828, 0xf7bb59, 0xf7bac5, 0xf7bb59, 0xf7bb59, 0xf7bb16, 0xf7bb2d

## Supported behavioral claims
This body a 66-instruction body over 214 retained bytes with 0 observed direct callers. Mnemonic profile: mov:16, test:7, je:7, call:6, cmp:5, push:4, pop:4, jne:2. Branch census: {"calls_direct": 6, "jumps_conditional": 12, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x22828 (FUN_00e02828), 0xa309e (FUN_00e8309e), 0xe6ce (FUN_00dee6ce), 0xe868 (FUN_00dee868), 0x15cb50 (FUN_00f3cb50), 0x131298 (FUN_00f11298). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19ba8a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 66 instructions)
```asm
00f7ba8a push ebp
00f7ba8b mov ebp esp
00f7ba8d push esi
00f7ba8e mov esi dword ptr [ebp + 8]
00f7ba91 push edi
00f7ba92 test esi esi
00f7ba94 je 0xf7bb59
00f7ba9a mov ecx esi
00f7ba9c call 0xe02828
00f7baa1 test al al
00f7baa3 jne 0xf7bb59
00f7baa9 cmp dword ptr [esi + 0x2ec] 8
00f7bab0 je 0xf7bac5
00f7bab2 mov eax dword ptr [esi + 0x478]
00f7bab8 cmp dword ptr [eax + 0x20] 0x54555252
00f7babf jne 0xf7bb59
00f7bac5 mov eax dword ptr [esi + 0x478]
00f7bacb mov edi dword ptr [eax + 0x20cc]
00f7bad1 test edi edi
00f7bad3 je 0xf7bb59
00f7bad9 test dword ptr [esi + 0x2e8] 0x1000
00f7bae3 je 0xf7bb16
00f7bae5 cmp byte ptr [edi + 0x16df] 0
00f7baec je 0xf7bb2d
00f7baee mov ecx dword ptr [0x126d8c8]
00f7baf4 call 0xe8309e
00f7baf9 mov edx edi
00f7bafb mov esi dword ptr [eax + 0x18]
00f7bafe mov ecx esi
00f7bb00 call 0xdee6ce
00f7bb05 mov ecx eax
00f7bb07 test ecx ecx
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
