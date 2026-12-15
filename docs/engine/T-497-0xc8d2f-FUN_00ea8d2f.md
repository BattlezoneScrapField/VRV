# FUN_00ea8d2f (0xc8d2f)

- Ticket: T-497
- RVA: `0xc8d2f` / VA: `0xea8d2f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 34 instructions
- Body SHA256: `5e511aa385d7ef5c9a6619251622ea9b22d9116f33f8cbdc91664398b24c18c8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-497-0xc8d2f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc8d2f.txt`

<!-- procedure-contracts: 0xc8d2f -->

## Observed static contract
- Direct callees observed: 0xc74eb (FUN_00ea74eb)
- Direct callers observed (9 total): 0xaab4b (FUN_00e8a92d), 0xb19d9 (FUN_00e9188c), 0xb2993 (FUN_00e92846), 0xc13e2 (FUN_00ea120b), 0xe5709 (FUN_00ec5634), 0xe849e (FUN_00ec7cbc), 0x24b945 (FUN_0102b741), 0x24da62 (FUN_0102d882)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:22, push:4, pop:4, movss:2, call:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 4
- Image immediates referenced: 0xea74eb

## Supported behavioral claims
A 34-instruction body over 90 retained bytes with 9 observed direct callers. Mnemonic profile: mov:22, push:4, pop:4, movss:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xc74eb (FUN_00ea74eb). Direct callers (sample): 0xaab4b (FUN_00e8a92d), 0xb19d9 (FUN_00e9188c), 0xb2993 (FUN_00e92846), 0xc13e2 (FUN_00ea120b), 0xe5709 (FUN_00ec5634), 0xe849e (FUN_00ec7cbc). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xc8d2f; no runtime behavior is claimed.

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
00ea8d2f push ebp
00ea8d30 mov ebp esp
00ea8d32 movss xmm0 dword ptr [ebp + 0x10]
00ea8d37 push esi
00ea8d38 push edi
00ea8d39 mov edi ecx
00ea8d3b mov ecx dword ptr [ebp + 0xc]
00ea8d3e push 0
00ea8d40 mov esi dword ptr [edi + 0x748]
00ea8d46 mov dword ptr [esi] 4
00ea8d4c mov eax dword ptr [edx]
00ea8d4e mov dword ptr [esi + 4] eax
00ea8d51 mov eax dword ptr [edx + 4]
00ea8d54 mov edx dword ptr [ebp + 8]
00ea8d57 mov dword ptr [esi + 8] eax
00ea8d5a mov eax dword ptr [edx]
00ea8d5c mov dword ptr [esi + 0x14] eax
00ea8d5f mov eax dword ptr [edx + 4]
00ea8d62 mov edx esi
00ea8d64 mov dword ptr [esi + 0x18] eax
00ea8d67 mov eax dword ptr [ecx]
00ea8d69 mov dword ptr [esi + 0xc] eax
00ea8d6c mov eax dword ptr [ecx + 4]
00ea8d6f mov ecx edi
00ea8d71 mov dword ptr [esi + 0x10] eax
00ea8d74 mov eax dword ptr [ebp + 0x14]
00ea8d77 mov dword ptr [esi + 0x20] eax
00ea8d7a movss dword ptr [esi + 0x1c] xmm0
00ea8d7f call 0xea74eb
00ea8d84 pop ecx
00ea8d85 pop edi
00ea8d86 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t497.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t497.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-497` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
