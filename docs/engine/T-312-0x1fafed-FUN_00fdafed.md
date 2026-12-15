# FUN_00fdafed (0x1fafed)

- Ticket: T-312
- RVA: `0x1fafed` / VA: `0xfdafed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1162 bytes, decoded 1162 bytes, 264 instructions
- Body SHA256: `9b2008c99a33348daf0dcc8932f8e9962902c24da98f2556ad77f8221f93c51f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-312-0x1fafed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fafed.txt`

<!-- procedure-contracts: 0x1fafed -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec)
- Direct callers observed (5 total): 0x1fb7b4 (FUN_00fdb742), 0x1fb806 (FUN_00fdb742), 0x1fe082 (FUN_00fddbf7), 0x203223 (FUN_00fe31b0), 0x203252 (FUN_00fe31b0)
- Branch census: `{"calls_direct": 14, "calls_indirect": 2, "jumps_conditional": 26, "jumps_direct": 8, "returns": 1}`
- Mnemonic profile: mov:71, push:28, je:17, call:16, cmp:13, movss:13, lea:13, test:11, mulss:9, jmp:8, add:8, jne:6
- SSE/FPU mnemonics: addsd, addss, comiss, cvtdq2ps, cvtps2pd, divss, movsd, movss, mulss, subsd, subss
- Stack memory operands: 50
- Image immediates referenced: 0x123c034, 0xfdb446, 0xf36c88, 0xf36c88, 0xfdb068, 0xfdb072, 0xfdb0cd, 0xfdb0a0

## Supported behavioral claims
This body a 264-instruction body over 1162 retained bytes with 5 observed direct callers. Mnemonic profile: mov:71, push:28, je:17, call:16, cmp:13, movss:13, lea:13, test:11. Branch census: {"calls_direct": 14, "calls_indirect": 2, "jumps_conditional": 26, "jumps_direct": 8, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0x7458d (memset). Direct callers (sample): 0x1fb7b4 (FUN_00fdb742), 0x1fb806 (FUN_00fdb742), 0x1fe082 (FUN_00fddbf7), 0x203223 (FUN_00fe31b0), 0x203252 (FUN_00fe31b0). SSE/FPU mnemonics: addsd, addss, comiss, cvtdq2ps, cvtps2pd, divss, movsd, movss, mulss, subsd, subss. These are static observations from the retained linear decode of 0x1fafed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 264 instructions)
```asm
00fdafed push ebp
00fdafee mov ebp esp
00fdaff0 sub esp 0x158
00fdaff6 mov eax dword ptr [0x123c034]
00fdaffb xor eax ebp
00fdaffd mov dword ptr [ebp - 8] eax
00fdb000 push ebx
00fdb001 push esi
00fdb002 mov esi ecx
00fdb004 mov ecx dword ptr [ebp + 8]
00fdb007 push edi
00fdb008 mov dword ptr [ebp - 0x150] ecx
00fdb00e cmp byte ptr [esi + 0x444] 0
00fdb015 mov ebx dword ptr [esi + 0x4a0]
00fdb01b je 0xfdb446
00fdb021 mov eax dword ptr [esi]
00fdb023 push ecx
00fdb024 mov ecx esi
00fdb026 call dword ptr [eax + 0x15c]
00fdb02c mov ecx dword ptr [esi + 0x4c8]
00fdb032 mov dword ptr [ebp - 0x13c] eax
00fdb038 call 0xf36c88
00fdb03d mov ecx dword ptr [esi + 0x4b0]
00fdb043 mov dword ptr [ebp - 0x138] eax
00fdb049 call 0xf36c88
00fdb04e mov ecx dword ptr [ebp - 0x138]
00fdb054 mov edx eax
00fdb056 xor edi edi
00fdb058 mov dword ptr [ebp - 0x140] edx
00fdb05e test ecx ecx
00fdb060 jne 0xfdb068
00fdb062 mov dword ptr [esi + 0x4c8] edi
```

## Acceptance
The per-RVA result in [acceptance-t312.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t312.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-312` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
