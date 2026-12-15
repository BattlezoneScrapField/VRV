# FUN_00e3b8bc (0x5b8bc)

- Ticket: T-333
- RVA: `0x5b8bc` / VA: `0xe3b8bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 107 bytes, decoded 107 bytes, 38 instructions
- Body SHA256: `86a9e93bfbf93f24111e1294412ba2e98267f4acff58ae0bb6e97da08d43196c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x5b8bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5b8bc.txt`

<!-- procedure-contracts: 0x5b8bc -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:5, call:3, xor:2, movsd:2, fld:2, jmp:2, pop:2, sub:1, cmp:1, jne:1, lea:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0xe3b918, 0xe3b8f6, 0xe3b91b, 0x11fd220, 0x11337a8, 0xe3b91b, 0xe52e4c

## Supported behavioral claims
This body a 38-instruction body over 107 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:5, call:3, xor:2, movsd:2, fld:2, jmp:2, pop:2. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x5b8bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00e3b8bc push ebp
00e3b8bd mov ebp esp
00e3b8bf sub esp 0xc
00e3b8c2 mov eax dword ptr [0x123c034]
00e3b8c7 xor eax ebp
00e3b8c9 mov dword ptr [ebp - 4] eax
00e3b8cc cmp dword ptr [ebp + 0xc] 2
00e3b8d0 mov eax dword ptr [ebp + 8]
00e3b8d3 mov eax dword ptr [eax + 0x68]
00e3b8d6 jne 0xe3b918
00e3b8d8 mov eax dword ptr [eax + 8]
00e3b8db lea edx [ebp - 8]
00e3b8de push edx
00e3b8df push eax
00e3b8e0 mov ecx dword ptr [eax]
00e3b8e2 call dword ptr [ecx + 0x18]
00e3b8e5 test eax eax
00e3b8e7 jns 0xe3b8f6
00e3b8e9 xorps xmm0 xmm0
00e3b8ec movsd qword ptr [ebp - 0xc] xmm0
00e3b8f1 fld qword ptr [ebp - 0xc]
00e3b8f4 jmp 0xe3b91b
00e3b8f6 movd xmm0 dword ptr [ebp - 8]
00e3b8fb cvtdq2pd xmm0 xmm0
00e3b8ff push ecx
00e3b900 push ecx
00e3b901 mulsd xmm0 qword ptr [0x11fd220]
00e3b909 movsd qword ptr [esp] xmm0
00e3b90e call dword ptr [0x11337a8]
00e3b914 pop ecx
00e3b915 pop ecx
00e3b916 jmp 0xe3b91b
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
