# FUN_00fa6cd8 (0x1c6cd8)

- Ticket: T-539
- RVA: `0x1c6cd8` / VA: `0xfa6cd8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 30 instructions
- Body SHA256: `6665b9f2312f91a08df3164df792d5e3488c5a3f6d0f95ef5a6329a05e5df8c2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-539-0x1c6cd8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c6cd8.txt`

<!-- procedure-contracts: 0x1c6cd8 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x1bd9de (FUN_00f9d989), 0x1bdc08 (FUN_00f9dbb9), 0x1df557 (FUN_00fbf4dd), 0x1df564 (FUN_00fbf4dd)
- Branch census: `{"jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, cmp:3, push:2, xor:2, je:2, inc:2, jb:2, pop:2, lea:2, test:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfa6cf2, 0xfa6d0c, 0xfa6ce8, 0xfa6cf9, 0xfa6cf4

## Supported behavioral claims
A 30-instruction body over 69 retained bytes with 4 observed direct callers. Mnemonic profile: mov:10, cmp:3, push:2, xor:2, je:2, inc:2, jb:2, pop:2, lea:2, test:1, ret:1, jmp:1. Branch census: {"jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1bd9de (FUN_00f9d989), 0x1bdc08 (FUN_00f9dbb9), 0x1df557 (FUN_00fbf4dd), 0x1df564 (FUN_00fbf4dd). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c6cd8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00fa6cd8 push ebp
00fa6cd9 mov ebp esp
00fa6cdb push esi
00fa6cdc mov esi dword ptr [ecx + 0x40]
00fa6cdf xor edx edx
00fa6ce1 test esi esi
00fa6ce3 je 0xfa6cf2
00fa6ce5 mov al byte ptr [ebp + 8]
00fa6ce8 cmp byte ptr [edx + ecx] al
00fa6ceb je 0xfa6d0c
00fa6ced inc edx
00fa6cee cmp edx esi
00fa6cf0 jb 0xfa6ce8
00fa6cf2 xor al al
00fa6cf4 pop esi
00fa6cf5 pop ebp
00fa6cf6 ret 4
00fa6cf9 mov al byte ptr [edx + ecx + 1]
00fa6cfd mov byte ptr [edx + ecx] al
00fa6d00 mov al byte ptr [edx + ecx + 0x21]
00fa6d04 mov byte ptr [edx + ecx + 0x20] al
00fa6d08 inc edx
00fa6d09 mov esi dword ptr [ecx + 0x40]
00fa6d0c lea eax [esi - 1]
00fa6d0f cmp edx eax
00fa6d11 jb 0xfa6cf9
00fa6d13 lea eax [esi - 1]
00fa6d16 mov dword ptr [ecx + 0x40] eax
00fa6d19 mov al 1
00fa6d1b jmp 0xfa6cf4
```

## Acceptance
The per-RVA result in [acceptance-t539.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t539.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-539` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
