# FUN_00e3b9ac (0x5b9ac)

- Ticket: T-333
- RVA: `0x5b9ac` / VA: `0xe3b9ac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 639 bytes, decoded 639 bytes, 225 instructions
- Body SHA256: `b722f45793f6774558700a9c985d94f09d7582dfe79f9941cf6aced642c35a1c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x5b9ac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5b9ac.txt`

<!-- procedure-contracts: 0x5b9ac -->

## Observed static contract
- Direct callees observed: 0x5ca6c (FUN_00e3ca6c), 0x5ca6c (FUN_00e3ca6c), 0x5cac6 (FUN_00e3cac6), 0x5cac6 (FUN_00e3cac6), 0x5cbbe (FUN_00e3cbbe), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 5, "jumps_conditional": 20, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:73, push:25, test:14, call:11, xor:10, je:10, cmp:7, lea:6, add:6, movsd:5, pop:5, sub:4
- SSE/FPU mnemonics: movsd
- Stack memory operands: 57
- Image immediates referenced: 0x123c034, 0xe3b9f1, 0xe3bc12, 0xe3bc1a, 0xe3bbe7, 0xe3bc12, 0xe3bab3, 0xe3ca6c

## Supported behavioral claims
This body a 225-instruction body over 639 retained bytes with 0 observed direct callers. Mnemonic profile: mov:73, push:25, test:14, call:11, xor:10, je:10, cmp:7, lea:6. Branch census: {"calls_direct": 6, "calls_indirect": 5, "jumps_conditional": 20, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x5ca6c (FUN_00e3ca6c), 0x5ca6c (FUN_00e3ca6c), 0x5cac6 (FUN_00e3cac6), 0x5cac6 (FUN_00e3cac6), 0x5cbbe (FUN_00e3cbbe), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x5b9ac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 225 instructions)
```asm
00e3b9ac push ebp
00e3b9ad mov ebp esp
00e3b9af sub esp 0x38
00e3b9b2 mov eax dword ptr [0x123c034]
00e3b9b7 xor eax ebp
00e3b9b9 mov dword ptr [ebp - 4] eax
00e3b9bc mov eax dword ptr [ebp + 8]
00e3b9bf mov ecx dword ptr [ebp + 0xc]
00e3b9c2 mov edx dword ptr [ebp + 0x14]
00e3b9c5 push ebx
00e3b9c6 mov dword ptr [ebp - 0x34] ecx
00e3b9c9 xor ebx ebx
00e3b9cb mov ecx dword ptr [ebp + 0x10]
00e3b9ce push esi
00e3b9cf mov esi dword ptr [eax + 0x68]
00e3b9d2 mov dword ptr [ebp - 0x30] eax
00e3b9d5 mov eax dword ptr [ecx]
00e3b9d7 and dword ptr [ecx] ebx
00e3b9d9 push edi
00e3b9da mov edi dword ptr [ebp + 0x18]
00e3b9dd mov dword ptr [ebp - 0x38] ecx
00e3b9e0 mov dword ptr [ebp - 0x2c] edx
00e3b9e3 mov dword ptr [ebp - 0x20] eax
00e3b9e6 test edi edi
00e3b9e8 je 0xe3b9f1
00e3b9ea xorps xmm0 xmm0
00e3b9ed movsd qword ptr [edi] xmm0
00e3b9f1 mov eax dword ptr [esi + 0x2c]
00e3b9f4 lea edx [ebp - 0x10]
00e3b9f7 push edx
00e3b9f8 push 0
00e3b9fa push eax
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
