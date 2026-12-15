# FUN_00f8acb8 (0x1aacb8)

- Ticket: T-519
- RVA: `0x1aacb8` / VA: `0xf8acb8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 11 instructions
- Body SHA256: `44267a2b6959124cb493067aadf9572bf33224a333c11d4aab251d54038f8d95`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-519-0x1aacb8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aacb8.txt`

<!-- procedure-contracts: 0x1aacb8 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (8 total): 0xb958c (FUN_00e9935b), 0xb95c4 (FUN_00e9935b), 0x12b27a (FUN_00f0b1e1), 0x12b2b3 (FUN_00f0b1e1), 0x139108 (FUN_00f18ed7), 0x139140 (FUN_00f18ed7), 0x14cc1c (FUN_00f2cb8f), 0x14cc52 (FUN_00f2cb8f)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:1, cmp:1, ja:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf8acd0

## Supported behavioral claims
A 11-instruction body over 28 retained bytes with 8 observed direct callers. Mnemonic profile: mov:6, push:1, cmp:1, ja:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xb958c (FUN_00e9935b), 0xb95c4 (FUN_00e9935b), 0x12b27a (FUN_00f0b1e1), 0x12b2b3 (FUN_00f0b1e1), 0x139108 (FUN_00f18ed7), 0x139140 (FUN_00f18ed7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aacb8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00f8acb8 push ebp
00f8acb9 mov ebp esp
00f8acbb mov edx dword ptr [ebp + 8]
00f8acbe cmp edx 0xa
00f8acc1 ja 0xf8acd0
00f8acc3 mov eax dword ptr [ebp + 0xc]
00f8acc6 mov dword ptr [ecx + edx*4] eax
00f8acc9 mov eax dword ptr [ebp + 0x10]
00f8accc mov dword ptr [ecx + edx*4 + 0x2c] eax
00f8acd0 pop ebp
00f8acd1 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t519.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t519.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-519` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
