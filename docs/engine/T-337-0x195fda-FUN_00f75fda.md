# FUN_00f75fda (0x195fda)

- Ticket: T-337
- RVA: `0x195fda` / VA: `0xf75fda`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 55 instructions
- Body SHA256: `700c6dc6c60cd851401b37a618785fa1bdef67d19068face1ed3d97cf7496c69`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x195fda.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x195fda.txt`

<!-- procedure-contracts: 0x195fda -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b)
- Direct callers observed (1 total): 0x196418 (FUN_00f763b7)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 1}`
- Mnemonic profile: mov:15, push:5, pop:5, lea:4, inc:4, test:4, jne:4, sub:4, call:2, add:2, cmp:2, jl:2
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf75fec, 0xe52e9b, 0xf7600a, 0xf75fe1, 0xf76028, 0xe52e9b, 0xf76046, 0xf7601d

## Supported behavioral claims
This body a 55-instruction body over 136 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:5, pop:5, lea:4, inc:4, test:4, jne:4, sub:4. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b). Direct callers (sample): 0x196418 (FUN_00f763b7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x195fda; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00f75fda push esi
00f75fdb push edi
00f75fdc xor esi esi
00f75fde mov edi esi
00f75fe0 push ebx
00f75fe1 mov ebx dword ptr [edi + 0x117a0b0]
00f75fe7 mov ecx ebx
00f75fe9 lea edx [ecx + 1]
00f75fec mov al byte ptr [ecx]
00f75fee inc ecx
00f75fef test al al
00f75ff1 jne 0xf75fec
00f75ff3 sub ecx edx
00f75ff5 lea eax [ecx + 1]
00f75ff8 push eax
00f75ff9 call 0xe52e9b
00f75ffe pop ecx
00f75fff mov ecx dword ptr [0x159e3bc]
00f76005 mov dword ptr [edi + ecx] eax
00f76008 sub eax ebx
00f7600a mov cl byte ptr [ebx]
00f7600c mov byte ptr [eax + ebx] cl
00f7600f inc ebx
00f76010 test cl cl
00f76012 jne 0xf7600a
00f76014 add edi 4
00f76017 cmp edi 0x20
00f7601a jl 0xf75fe1
00f7601c pop ebx
00f7601d mov edi dword ptr [esi + 0x117a0d0]
00f76023 mov ecx edi
00f76025 lea edx [ecx + 1]
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
