# FUN_00fd7ba9 (0x1f7ba9)

- Ticket: T-457
- RVA: `0x1f7ba9` / VA: `0xfd7ba9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 24 instructions
- Body SHA256: `ae077e9a84ad8e7418ef7e29c417c2663dcfc6bb6d46e4f4dde48ecd2523a301`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-457-0x1f7ba9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f7ba9.txt`

<!-- procedure-contracts: 0x1f7ba9 -->

## Observed static contract
- Direct callees observed: 0x32dd5e (FUN_0110dd5e)
- Direct callers observed (1 total): 0x1f7b73 (FUN_00fd7b4d)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:6, pop:4, je:2, call:2, cmp:1, test:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfd7bc8, 0xfd7bc8, 0xfd7bcb, 0x110dd5e

## Supported behavioral claims
This body a 24-instruction body over 51 retained bytes with 1 observed direct callers. Mnemonic profile: push:6, mov:6, pop:4, je:2, call:2, cmp:1, test:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32dd5e (FUN_0110dd5e). Direct callers (sample): 0x1f7b73 (FUN_00fd7b4d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f7ba9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00fd7ba9 push ebp
00fd7baa mov ebp esp
00fd7bac cmp byte ptr [ebp + 0xc] 0
00fd7bb0 push esi
00fd7bb1 mov esi ecx
00fd7bb3 je 0xfd7bc8
00fd7bb5 mov ecx dword ptr [esi + 0x5c]
00fd7bb8 test ecx ecx
00fd7bba je 0xfd7bc8
00fd7bbc mov eax dword ptr [ecx]
00fd7bbe push 0
00fd7bc0 push dword ptr [ebp + 8]
00fd7bc3 call dword ptr [eax + 0x24]
00fd7bc6 jmp 0xfd7bcb
00fd7bc8 mov eax dword ptr [ebp + 8]
00fd7bcb push eax
00fd7bcc push 0x5c
00fd7bce pop edx
00fd7bcf mov ecx esi
00fd7bd1 call 0x110dd5e
00fd7bd6 pop ecx
00fd7bd7 pop esi
00fd7bd8 pop ebp
00fd7bd9 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t457.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t457.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-457` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
