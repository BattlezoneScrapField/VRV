# FUN_00ed54af (0xf54af)

- Ticket: T-640
- RVA: `0xf54af` / VA: `0xed54af`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 35 instructions
- Body SHA256: `451dee85eaabb44bc629f55734f41b5030b8d74f2da0d5cb62fd39f73522e8b8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-640-0xf54af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf54af.txt`

<!-- procedure-contracts: 0xf54af -->

## Observed static contract
- Direct callees observed: 0x74575 (memcpy)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:8, push:7, pop:4, add:3, xor:2, cmp:2, imul:1, sub:1, sbb:1, jl:1, jg:1, jbe:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xed54e0, 0xed54dc, 0xed54e0, 0xe54575

## Supported behavioral claims
A 35-instruction body over 90 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:7, pop:4, add:3, xor:2, cmp:2, imul:1, sub:1, sbb:1, jl:1, jg:1, jbe:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x74575 (memcpy). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf54af; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00ed54af push ebp
00ed54b0 mov ebp esp
00ed54b2 push ebx
00ed54b3 push esi
00ed54b4 mov esi dword ptr [ebp + 0x14]
00ed54b7 xor ecx ecx
00ed54b9 push edi
00ed54ba mov edi dword ptr [ebp + 0xc]
00ed54bd xor ebx ebx
00ed54bf imul edi dword ptr [ebp + 0x10]
00ed54c3 mov eax dword ptr [esi + 0x1c]
00ed54c6 sub eax dword ptr [esi + 0x2f8]
00ed54cc sbb ecx dword ptr [esi + 0x2fc]
00ed54d2 cmp ebx ecx
00ed54d4 jl 0xed54e0
00ed54d6 jg 0xed54dc
00ed54d8 cmp edi eax
00ed54da jbe 0xed54e0
00ed54dc mov edi eax
00ed54de mov ebx ecx
00ed54e0 mov ecx dword ptr [esi + 0x18]
00ed54e3 add ecx dword ptr [esi + 0x2f8]
00ed54e9 push edi
00ed54ea push ecx
00ed54eb push dword ptr [ebp + 8]
00ed54ee call 0xe54575
00ed54f3 add esp 0xc
00ed54f6 mov eax edi
00ed54f8 add dword ptr [esi + 0x2f8] edi
00ed54fe adc dword ptr [esi + 0x2fc] ebx
00ed5504 pop edi
00ed5505 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t640.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t640.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-640` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
