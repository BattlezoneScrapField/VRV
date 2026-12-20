# FUN_00f8bfd3 (0x1abfd3)

- Ticket: T-612
- RVA: `0x1abfd3` / VA: `0xf8bfd3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 163 bytes, decoded 163 bytes, 43 instructions
- Body SHA256: `85a65664cd4d6cda9f8e2228fdbce58abeaa6cc010e1221410fb1bdae3ff3fd2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-612-0x1abfd3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1abfd3.txt`

<!-- procedure-contracts: 0x1abfd3 -->

## Observed static contract
- Direct callees observed: 0xa8352 (FUN_00e88352)
- Direct callers observed (1 total): 0x1ad42e (FUN_00f8d3b2)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:22, push:6, call:2, pop:2, cmp:2, add:1, xor:1, test:1, jne:1, jmp:1, cmovl:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe88352, 0x1133958, 0xf8c02a, 0xf8c05e

## Supported behavioral claims
A 43-instruction body over 163 retained bytes with 1 observed direct caller. Mnemonic profile: mov:22, push:6, call:2, pop:2, cmp:2, add:1, xor:1, test:1, jne:1, jmp:1, cmovl:1, sub:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa8352 (FUN_00e88352). Direct callers (sample): 0x1ad42e (FUN_00f8d3b2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1abfd3; no runtime behavior is claimed.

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
00f8bfd3 push esi
00f8bfd4 mov esi ecx
00f8bfd6 mov ecx dword ptr [0x1290ddc]
00f8bfdc mov dword ptr [0xb65cae8] ecx
00f8bfe2 call 0xe88352
00f8bfe7 push -1
00f8bfe9 push dword ptr [ecx + 4]
00f8bfec mov dword ptr [0xb65caec] eax
00f8bff1 push 0x40
00f8bff3 push 0xb65caf0
00f8bff8 call dword ptr [0x1133958]
00f8bffe mov edx dword ptr [0xb65caec]
00f8c004 add esp 0x10
00f8c007 xor ecx ecx
00f8c009 test edx edx
00f8c00b jne 0xf8c02a
00f8c00d mov byte ptr [0xb65c2df] cl
00f8c013 mov al 1
00f8c015 mov byte ptr [0xb65cb30] cl
00f8c01b mov byte ptr [0xb65cb31] 1
00f8c022 mov dword ptr [0xb65cb34] ecx
00f8c028 jmp 0xf8c05e
00f8c02a mov al byte ptr [edx + 8]
00f8c02d mov byte ptr [0xb65cb30] al
00f8c032 mov al byte ptr [edx + 9]
00f8c035 mov byte ptr [0xb65cb31] al
00f8c03a mov eax dword ptr [edx + 0xc]
00f8c03d mov dword ptr [0xb65cb34] eax
00f8c042 push 0x64
00f8c044 pop eax
00f8c045 cmp dword ptr [edx + 0x10] eax
00f8c048 mov byte ptr [0xb65c2df] 1
```

## Acceptance
The per-RVA result in [acceptance-t612.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t612.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-612` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
