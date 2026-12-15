# PlayRecording (0xaeede)

- Ticket: T-337
- RVA: `0xaeede` / VA: `0xe8eede`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 476 bytes, decoded 476 bytes, 107 instructions
- Body SHA256: `c423c47b09631f08d856c655b9f47eb486ed84fc6668ae4e401df7ab15a1b913`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xaeede.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaeede.txt`

<!-- procedure-contracts: 0xaeede -->

## Observed static contract
- Direct callees observed: 0xaf17b (FUN_00e8f17b), 0xda755 (SetCameraPosition)
- Direct callers observed (1 total): 0xb0d57 (FUN_00e90cd5)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: movss:19, mov:14, mulss:8, subss:7, push:6, addss:6, lea:4, pop:4, cmp:3, jmp:3, movsd:3, and:2
- SSE/FPU mnemonics: addsd, addss, comiss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subsd, subss, ucomiss
- Stack memory operands: 11
- Image immediates referenced: 0x124699c, 0xe8ef11, 0xe8f17b, 0x124699c, 0xe8ef1d, 0x1246530, 0x11fd588, 0x1246538

## Supported behavioral claims
This body a 107-instruction body over 476 retained bytes with 1 observed direct callers. Mnemonic profile: movss:19, mov:14, mulss:8, subss:7, push:6, addss:6, lea:4, pop:4. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xaf17b (FUN_00e8f17b), 0xda755 (SetCameraPosition). Direct callers (sample): 0xb0d57 (FUN_00e90cd5). SSE/FPU mnemonics: addsd, addss, comiss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subsd, subss, ucomiss. These are static observations from the retained linear decode of 0xaeede; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 107 instructions)
```asm
00e8eede push ebp
00e8eedf mov ebp esp
00e8eee1 and esp 0xfffffff8
00e8eee4 sub esp 0x24
00e8eee7 cmp byte ptr [0x124699c] 1
00e8eeee push esi
00e8eeef jne 0xe8ef11
00e8eef1 mov ecx dword ptr [ebp + 8]
00e8eef4 call 0xe8f17b
00e8eef9 mov ecx dword ptr [0x12a8e18]
00e8eeff mov byte ptr [0x124699c] 0
00e8ef06 mov edx dword ptr [ecx + 0x68]
00e8ef09 mov dword ptr [0x186926c] edx
00e8ef0f jmp 0xe8ef1d
00e8ef11 mov edx dword ptr [0x186926c]
00e8ef17 mov ecx dword ptr [0x12a8e18]
00e8ef1d mov eax dword ptr [ecx + 0x68]
00e8ef20 movsd xmm0 qword ptr [0x1246530]
00e8ef28 sub eax edx
00e8ef2a movd xmm2 eax
00e8ef2e cvtdq2ps xmm2 xmm2
00e8ef31 mulss xmm2 dword ptr [0x11fd588]
00e8ef39 mulss xmm2 dword ptr [ecx + 0xcc]
00e8ef41 cvtps2pd xmm1 xmm2
00e8ef44 subsd xmm1 xmm0
00e8ef48 movsd xmm0 qword ptr [0x1246538]
00e8ef50 addsd xmm0 xmm1
00e8ef54 movsd qword ptr [esp + 8] xmm0
00e8ef5a mov edx dword ptr [esp + 8]
00e8ef5e mov dword ptr [0x18698dc] edx
00e8ef64 cmp edx 0x3e8
00e8ef6a jge 0xe8f0a5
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
