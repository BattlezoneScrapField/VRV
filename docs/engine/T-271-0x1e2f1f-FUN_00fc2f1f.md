# FUN_00fc2f1f (0x1e2f1f)

- Ticket: T-271
- RVA: `0x1e2f1f` / VA: `0xfc2f1f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 155 bytes, decoded 155 bytes, 51 instructions
- Body SHA256: `d3ee7cc9627b46c1e2f6a35236fc9f034e41e31b9c4fa591f3c1642b72bd25ad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-271-0x1e2f1f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e2f1f.txt`

<!-- procedure-contracts: 0x1e2f1f -->

## Observed static contract
- Direct callees observed: 0x1e2fba (FUN_00fc2fba), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x1e7437 (FUN_00fc742a)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:14, push:8, cmp:5, xor:3, lea:3, call:3, pop:3, je:2, add:2, inc:2, jl:2, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0x123c034, 0xfc2fae, 0xfc2fba, 0xfc2fab, 0x123db24, 0xfc2f9c, 0xfc2f7c, 0xfc2f5c

## Supported behavioral claims
This body a 51-instruction body over 155 retained bytes with 1 observed direct callers. Mnemonic profile: mov:14, push:8, cmp:5, xor:3, lea:3, call:3, pop:3, je:2. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x1e2fba (FUN_00fc2fba), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1e7437 (FUN_00fc742a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e2f1f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00fc2f1f push ebp
00fc2f20 mov ebp esp
00fc2f22 sub esp 0x290
00fc2f28 mov eax dword ptr [0x123c034]
00fc2f2d xor eax ebp
00fc2f2f mov dword ptr [ebp - 4] eax
00fc2f32 mov eax ecx
00fc2f34 mov dword ptr [ebp - 0x28c] eax
00fc2f3a cmp dword ptr [eax + 0x1c] 0
00fc2f3e je 0xfc2fae
00fc2f40 push esi
00fc2f41 push edi
00fc2f42 lea ecx [ebp - 0x284]
00fc2f48 call 0xfc2fba
00fc2f4d xor edi edi
00fc2f4f lea esi [ebp - 0x284]
00fc2f55 mov dword ptr [ebp - 0x288] edi
00fc2f5b push ebx
00fc2f5c cmp byte ptr [esi] 0
00fc2f5f je 0xfc2fab
00fc2f61 mov eax dword ptr [0x123db24]
00fc2f66 lea ebx [eax - 0xa]
00fc2f69 add eax 0x14
00fc2f6c mov dword ptr [ebp - 0x290] eax
00fc2f72 cmp ebx eax
00fc2f74 jge 0xfc2f9c
00fc2f76 mov edi dword ptr [ebp - 0x28c]
00fc2f7c mov ecx dword ptr [edi + 0x1c]
00fc2f7f push 0
00fc2f81 push 0
00fc2f83 push ebx
00fc2f84 mov eax dword ptr [ecx]
```

## Acceptance
The per-RVA result in [acceptance-t271.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t271.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-271` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
