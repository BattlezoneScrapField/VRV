# FUN_00e3cecc (0x5cecc)

- Ticket: T-337
- RVA: `0x5cecc` / VA: `0xe3cecc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 363 bytes, decoded 363 bytes, 119 instructions
- Body SHA256: `62fd065d63a951c1c0799a5d1eea3d6a3f61ebf9c55a832334d4f09d09b4f73d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x5cecc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5cecc.txt`

<!-- procedure-contracts: 0x5cecc -->

## Observed static contract
- Direct callees observed: 0x5cc8b (FUN_00e3cc8b), 0x5cd27 (FUN_00e3cd27), 0x5cdbf (FUN_00e3cdbf)
- Direct callers observed (1 total): 0x5bc50 (FUN_00e3bc2b)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 12, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:29, push:9, sub:7, add:7, jbe:7, movzx:6, cmp:6, movss:5, jmp:4, comiss:4, pop:4, call:3
- SSE/FPU mnemonics: addsd, addss, comiss, cvtdq2ps, cvtps2pd, cvttss2si, movss, subss
- Stack memory operands: 16
- Image immediates referenced: 0xe3cc8b, 0xe3cf2c, 0xe3cd27, 0xe3d032, 0xe3d020, 0xe3cf5c, 0xe3cf5c, 0xe3cf6e

## Supported behavioral claims
This body a 119-instruction body over 363 retained bytes with 1 observed direct callers. Mnemonic profile: mov:29, push:9, sub:7, add:7, jbe:7, movzx:6, cmp:6, movss:5. Branch census: {"calls_direct": 3, "jumps_conditional": 12, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x5cc8b (FUN_00e3cc8b), 0x5cd27 (FUN_00e3cd27), 0x5cdbf (FUN_00e3cdbf). Direct callers (sample): 0x5bc50 (FUN_00e3bc2b). SSE/FPU mnemonics: addsd, addss, comiss, cvtdq2ps, cvtps2pd, cvttss2si, movss, subss. These are static observations from the retained linear decode of 0x5cecc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 119 instructions)
```asm
00e3cecc push ebp
00e3cecd mov ebp esp
00e3cecf push ecx
00e3ced0 mov eax dword ptr [0xb6d7a54]
00e3ced5 sub eax dword ptr [ebp + 0x10]
00e3ced8 add eax dword ptr [ebp + 0x18]
00e3cedb push ebx
00e3cedc push esi
00e3cedd mov dword ptr [ebp - 4] edx
00e3cee0 mov ebx ecx
00e3cee2 mov edx dword ptr [ebp + 0xc]
00e3cee5 push edi
00e3cee6 movzx edi ax
00e3cee9 call 0xe3cc8b
00e3ceee mov esi eax
00e3cef0 test esi esi
00e3cef2 jne 0xe3cf2c
00e3cef4 mov edx dword ptr [ebp + 0xc]
00e3cef7 mov ecx ebx
00e3cef9 call 0xe3cd27
00e3cefe mov esi eax
00e3cf00 test esi esi
00e3cf02 je 0xe3d032
00e3cf08 mov eax dword ptr [ebp + 0x10]
00e3cf0b movd xmm0 edi
00e3cf0f add eax edi
00e3cf11 cvtdq2ps xmm0 xmm0
00e3cf14 mov word ptr [esi + 0xe] di
00e3cf18 mov edi dword ptr [ebp - 4]
00e3cf1b mov word ptr [esi + 0xc] ax
00e3cf1f mov eax dword ptr [ebp + 8]
00e3cf22 movss dword ptr [esi + 0x10] xmm0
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
