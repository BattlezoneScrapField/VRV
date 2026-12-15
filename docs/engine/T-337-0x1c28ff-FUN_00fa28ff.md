# FUN_00fa28ff (0x1c28ff)

- Ticket: T-337
- RVA: `0x1c28ff` / VA: `0xfa28ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 113 bytes, decoded 113 bytes, 45 instructions
- Body SHA256: `de6361f20efa8d1b09074baff041c5f63923e134b3c819311ad684b1166edb01`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1c28ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c28ff.txt`

<!-- procedure-contracts: 0x1c28ff -->

## Observed static contract
- Direct callees observed: 0x24b3c (FUN_00e04b3c), 0x24b8b (FUN_00e04b8b), 0xb26e (FUN_00deb26e)
- Direct callers observed (1 total): 0x1c29d6 (FUN_00fa29c9)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:16, push:14, pop:5, call:3, lea:2, and:2, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x1124285, 0x123c034, 0xe04b3c, 0xe04b8b, 0xdeb26e

## Supported behavioral claims
This body a 45-instruction body over 113 retained bytes with 1 observed direct callers. Mnemonic profile: mov:16, push:14, pop:5, call:3, lea:2, and:2, xor:1, leave:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x24b3c (FUN_00e04b3c), 0x24b8b (FUN_00e04b8b), 0xb26e (FUN_00deb26e). Direct callers (sample): 0x1c29d6 (FUN_00fa29c9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c28ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00fa28ff push ebp
00fa2900 mov ebp esp
00fa2902 push -1
00fa2904 push 0x1124285
00fa2909 mov eax dword ptr fs:[0]
00fa290f push eax
00fa2910 push ecx
00fa2911 push esi
00fa2912 push edi
00fa2913 mov eax dword ptr [0x123c034]
00fa2918 xor eax ebp
00fa291a push eax
00fa291b lea eax [ebp - 0xc]
00fa291e mov dword ptr fs:[0] eax
00fa2924 mov edi ecx
00fa2926 and dword ptr [ebp - 4] 0
00fa292a mov esi dword ptr [edi]
00fa292c push dword ptr [esi + 4]
00fa292f call 0xe04b3c
00fa2934 mov eax dword ptr [edi]
00fa2936 mov ecx edi
00fa2938 mov dword ptr [eax + 4] esi
00fa293b mov eax dword ptr [edi]
00fa293d mov dword ptr [eax] esi
00fa293f mov eax dword ptr [edi]
00fa2941 mov dword ptr [eax + 8] esi
00fa2944 and dword ptr [edi + 4] 0
00fa2948 mov eax dword ptr [edi]
00fa294a push eax
00fa294b push dword ptr [eax]
00fa294d lea eax [ebp - 0x10]
00fa2950 push eax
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
