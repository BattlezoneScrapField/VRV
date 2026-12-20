# IFace_ExecScaled (0x9fa75)

- Ticket: T-602
- RVA: `0x9fa75` / VA: `0xe7fa75`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 220 bytes, decoded 220 bytes, 71 instructions
- Body SHA256: `5a9fde711f3c2b650ee3a7c0d16644cbb95873f5bc70f5d4daa00a3f41fb2375`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9fa75.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9fa75.txt`

<!-- procedure-contracts: 0x9fa75 -->

## Observed static contract
- Direct callees observed: 0x11e1f8 (FUN_00efe1f8), 0x70dd8 (FUN_00e50dd8), 0x11e1f8 (FUN_00efe1f8), 0x70dd8 (FUN_00e50dd8), 0x70dd8 (FUN_00e50dd8), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:18, mov:12, call:8, test:5, lea:4, add:4, xor:3, je:3, pop:3, jmp:2, and:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x123c034, 0x1133958, 0x11335f0, 0xe7fb2d, 0x1258a26, 0xe7fafd, 0xe50c57, 0x1258a26

## Supported behavioral claims
A 71-instruction body over 220 retained bytes with 0 observed direct callers. Mnemonic profile: push:18, mov:12, call:8, test:5, lea:4, add:4, xor:3, je:3, pop:3, jmp:2, and:1, sub:1. Branch census: {"calls_direct": 6, "calls_indirect": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x11e1f8 (FUN_00efe1f8), 0x70dd8 (FUN_00e50dd8), 0x11e1f8 (FUN_00efe1f8), 0x70dd8 (FUN_00e50dd8), 0x70dd8 (FUN_00e50dd8), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9fa75; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 71 instructions)
```asm
00e7fa75 push ebp
00e7fa76 mov ebp esp
00e7fa78 and esp 0xfffffff8
00e7fa7b sub esp 0x108
00e7fa81 mov eax dword ptr [0x123c034]
00e7fa86 xor eax esp
00e7fa88 mov dword ptr [esp + 0x104] eax
00e7fa8f push ebx
00e7fa90 push esi
00e7fa91 mov esi dword ptr [ebp + 8]
00e7fa94 lea eax [esp + 8]
00e7fa98 push -1
00e7fa9a push esi
00e7fa9b push 0x100
00e7faa0 push eax
00e7faa1 call dword ptr [0x1133958]
00e7faa7 lea eax [esp + 0x18]
00e7faab push 0x2e
00e7faad push eax
00e7faae call dword ptr [0x11335f0]
00e7fab4 add esp 0x18
00e7fab7 test eax eax
00e7fab9 je 0xe7fb2d
00e7fabb mov bl byte ptr [0x1258a26]
00e7fac1 xor ecx ecx
00e7fac3 mov byte ptr [eax] 0
00e7fac6 movzx eax bl
00e7fac9 cmp byte ptr [ebp + 0xc] cl
00e7facc je 0xe7fafd
00e7face inc ecx
00e7facf test bl bl
00e7fad1 push ecx
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
