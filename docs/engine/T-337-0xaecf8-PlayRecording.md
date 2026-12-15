# PlayRecording (0xaecf8)

- Ticket: T-337
- RVA: `0xaecf8` / VA: `0xe8ecf8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 486 bytes, decoded 486 bytes, 109 instructions
- Body SHA256: `8223cfef677a8feafb90c2a44665b537604ea9d9f3f70786ffc1ef312032e109`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xaecf8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaecf8.txt`

<!-- procedure-contracts: 0xaecf8 -->

## Observed static contract
- Direct callees observed: 0xaf17b (FUN_00e8f17b), 0xda755 (SetCameraPosition)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: movss:19, mov:14, mulss:8, subss:7, push:6, addss:6, cmp:4, lea:4, pop:4, jmp:3, movsd:3, and:2
- SSE/FPU mnemonics: addsd, addss, comiss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subsd, subss, ucomiss
- Stack memory operands: 12
- Image immediates referenced: 0x124699c, 0xe8ed2b, 0xe8f17b, 0x124699c, 0xe8ed37, 0x1246530, 0x11fd588, 0x1246538

## Supported behavioral claims
This body a 109-instruction body over 486 retained bytes with 0 observed direct callers. Mnemonic profile: movss:19, mov:14, mulss:8, subss:7, push:6, addss:6, cmp:4, lea:4. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xaf17b (FUN_00e8f17b), 0xda755 (SetCameraPosition). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, addss, comiss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subsd, subss, ucomiss. These are static observations from the retained linear decode of 0xaecf8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 109 instructions)
```asm
00e8ecf8 push ebp
00e8ecf9 mov ebp esp
00e8ecfb and esp 0xfffffff8
00e8ecfe sub esp 0x24
00e8ed01 cmp byte ptr [0x124699c] 1
00e8ed08 push esi
00e8ed09 jne 0xe8ed2b
00e8ed0b mov ecx dword ptr [ebp + 8]
00e8ed0e call 0xe8f17b
00e8ed13 mov ecx dword ptr [0x12a8e18]
00e8ed19 mov byte ptr [0x124699c] 0
00e8ed20 mov edx dword ptr [ecx + 0x68]
00e8ed23 mov dword ptr [0x186926c] edx
00e8ed29 jmp 0xe8ed37
00e8ed2b mov edx dword ptr [0x186926c]
00e8ed31 mov ecx dword ptr [0x12a8e18]
00e8ed37 mov eax dword ptr [ecx + 0x68]
00e8ed3a movsd xmm0 qword ptr [0x1246530]
00e8ed42 sub eax edx
00e8ed44 movd xmm2 eax
00e8ed48 cvtdq2ps xmm2 xmm2
00e8ed4b mulss xmm2 dword ptr [0x11fd588]
00e8ed53 mulss xmm2 dword ptr [ecx + 0xcc]
00e8ed5b cvtps2pd xmm1 xmm2
00e8ed5e subsd xmm1 xmm0
00e8ed62 movsd xmm0 qword ptr [0x1246538]
00e8ed6a addsd xmm0 xmm1
00e8ed6e movsd qword ptr [esp + 8] xmm0
00e8ed74 mov edx dword ptr [esp + 8]
00e8ed78 mov dword ptr [0x18698dc] edx
00e8ed7e cmp edx 0x3e8
00e8ed84 jge 0xe8eec9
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
