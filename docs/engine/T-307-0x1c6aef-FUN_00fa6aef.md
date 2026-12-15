# FUN_00fa6aef (0x1c6aef)

- Ticket: T-307
- RVA: `0x1c6aef` / VA: `0xfa6aef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 152 bytes, decoded 152 bytes, 43 instructions
- Body SHA256: `88fc16abe01a2a16fe77c8b6814cbe7a224629a740e6a6184c2617caf227d420`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x1c6aef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c6aef.txt`

<!-- procedure-contracts: 0x1c6aef -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x735f8 (`eh_vector_constructor_iterator'), 0x1c6b87 (FUN_00fa6b87), 0x178c0 (operator=), 0x178c0 (operator=), 0x178c0 (operator=), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x5337 (unnamed), 0x53f0 (unnamed)
- Branch census: `{"calls_direct": 7, "returns": 1}`
- Mnemonic profile: mov:19, push:10, call:7, lea:4, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x1124429, 0xe539f5, 0xe05966, 0xe05981, 0xe535f8, 0xfa6b87, 0xdf78c0, 0xdf78c0

## Supported behavioral claims
This body a 43-instruction body over 152 retained bytes with 2 observed direct callers. Mnemonic profile: mov:19, push:10, call:7, lea:4, xor:1, pop:1, ret:1. Branch census: {"calls_direct": 7, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x735f8 (`eh_vector_constructor_iterator'), 0x1c6b87 (FUN_00fa6b87), 0x178c0 (operator=), 0x178c0 (operator=), 0x178c0 (operator=). Direct callers (sample): 0x5337 (unnamed), 0x53f0 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c6aef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00fa6aef push 4
00fa6af1 mov eax 0x1124429
00fa6af6 call 0xe539f5
00fa6afb mov esi ecx
00fa6afd mov dword ptr [ebp - 0x10] esi
00fa6b00 push 0xe05966
00fa6b05 push 0xe05981
00fa6b0a push 0x20
00fa6b0c push 0x48
00fa6b0e lea eax [esi + 8]
00fa6b11 push eax
00fa6b12 call 0xe535f8
00fa6b17 xor ecx ecx
00fa6b19 lea ebx [esi + 0x908]
00fa6b1f push 0xf
00fa6b21 mov dword ptr [ebp - 4] ecx
00fa6b24 pop eax
00fa6b25 mov dword ptr [ebx + 0x10] ecx
00fa6b28 mov dword ptr [ebx + 0x14] eax
00fa6b2b mov byte ptr [ebx] cl
00fa6b2d lea edi [esi + 0x920]
00fa6b33 mov dword ptr [edi + 0x10] ecx
00fa6b36 mov dword ptr [edi + 0x14] eax
00fa6b39 mov byte ptr [edi] cl
00fa6b3b mov dword ptr [esi + 0x948] ecx
00fa6b41 mov dword ptr [esi + 0x94c] eax
00fa6b47 mov byte ptr [esi + 0x938] cl
00fa6b4d mov ecx esi
00fa6b4f mov byte ptr [ebp - 4] 3
00fa6b53 call 0xfa6b87
00fa6b58 push dword ptr [ebp + 8]
00fa6b5b mov ecx ebx
```

## Acceptance
The per-RVA result in [acceptance-t307.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t307.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-307` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
