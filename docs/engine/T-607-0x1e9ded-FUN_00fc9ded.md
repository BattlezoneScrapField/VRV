# FUN_00fc9ded (0x1e9ded)

- Ticket: T-607
- RVA: `0x1e9ded` / VA: `0xfc9ded`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 44 instructions
- Body SHA256: `02c68cff8191c62d6f7c9ae9d3271bf61172870a5f0c796ea6fa7c3381c10d5f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e9ded.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e9ded.txt`

<!-- procedure-contracts: 0x1e9ded -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x1d46d8 (FUN_00fb451e), 0x1ec9f5 (FUN_00fcc91e)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:13, push:6, add:3, cmp:3, jne:3, sub:3, xor:2, jmp:2, call:2, test:1, jle:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x123c034, 0xfc9e24, 0xfc9e1a, 0xfc9e10, 0xfc9e3a, 0xfc9e4b, 0xfc9e31, 0xe52e4c

## Supported behavioral claims
A 44-instruction body over 125 retained bytes with 2 observed direct callers. Mnemonic profile: mov:13, push:6, add:3, cmp:3, jne:3, sub:3, xor:2, jmp:2, call:2, test:1, jle:1, lea:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1d46d8 (FUN_00fb451e), 0x1ec9f5 (FUN_00fcc91e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e9ded; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
00fc9ded push ebp
00fc9dee mov ebp esp
00fc9df0 push ecx
00fc9df1 mov eax dword ptr [0x123c034]
00fc9df6 xor eax ebp
00fc9df8 mov dword ptr [ebp - 4] eax
00fc9dfb mov edx dword ptr [0x129aa58]
00fc9e01 push esi
00fc9e02 mov esi ecx
00fc9e04 test edx edx
00fc9e06 jle 0xfc9e24
00fc9e08 mov eax dword ptr [0x129aa54]
00fc9e0d add eax 8
00fc9e10 cmp dword ptr [eax] esi
00fc9e12 jne 0xfc9e1a
00fc9e14 mov dword ptr [eax] 0xfffffc22
00fc9e1a add eax 0xf70
00fc9e1f sub edx 1
00fc9e22 jne 0xfc9e10
00fc9e24 mov ecx dword ptr [0x16adcfc]
00fc9e2a mov eax dword ptr [0x16adcf8]
00fc9e2f jmp 0xfc9e3a
00fc9e31 lea edx [eax + 4]
00fc9e34 cmp esi dword ptr [eax]
00fc9e36 je 0xfc9e4b
00fc9e38 mov eax edx
00fc9e3a cmp eax ecx
00fc9e3c jne 0xfc9e31
00fc9e3e mov ecx dword ptr [ebp - 4]
00fc9e41 xor ecx ebp
00fc9e43 pop esi
00fc9e44 call 0xe52e4c
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
