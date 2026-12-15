# FUN_00fceab1 (0x1eeab1)

- Ticket: T-336
- RVA: `0x1eeab1` / VA: `0xfceab1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 29 instructions
- Body SHA256: `ad4bdc812a74cc50a8522c1da5a6f07d3eaf56c23d80094a2b0f9905f9e453c0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1eeab1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eeab1.txt`

<!-- procedure-contracts: 0x1eeab1 -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x1eebf8 (FUN_00fcebf8)
- Direct callers observed (6 total): 0x1190e5 (unnamed), 0x11afd9 (FUN_00efaf33), 0x11b307 (FUN_00efb1e5), 0x1928f1 (FUN_00f728e1), 0x1eed2b (unnamed), 0x1f0aa2 (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:5, and:4, call:2, pop:2, test:1, je:1, add:1, sub:1, jne:1, jmp:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe52e9b, 0xfceae7, 0xfceacd, 0xfceae9, 0xfcebf8

## Supported behavioral claims
This body a 29-instruction body over 82 retained bytes with 6 observed direct callers. Mnemonic profile: mov:7, push:5, and:4, call:2, pop:2, test:1, je:1, add:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x1eebf8 (FUN_00fcebf8). Direct callers (sample): 0x1190e5 (unnamed), 0x11afd9 (FUN_00efaf33), 0x11b307 (FUN_00efb1e5), 0x1928f1 (FUN_00f728e1), 0x1eed2b (unnamed), 0x1f0aa2 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eeab1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00fceab1 push ebp
00fceab2 mov ebp esp
00fceab4 push ecx
00fceab5 push ecx
00fceab6 push 0x1a4
00fceabb call 0xe52e9b
00fceac0 mov dword ptr [ebp - 4] eax
00fceac3 pop ecx
00fceac4 test eax eax
00fceac6 je 0xfceae7
00fceac8 push 0x15
00fceaca mov ecx eax
00fceacc pop edx
00fceacd and dword ptr [ecx + 0xc] 0
00fcead1 mov dword ptr [ecx] ecx
00fcead3 mov dword ptr [ecx + 8] ecx
00fcead6 mov dword ptr [ecx + 4] ecx
00fcead9 and dword ptr [ecx + 0x10] 0
00fceadd add ecx 0x14
00fceae0 sub edx 1
00fceae3 jne 0xfceacd
00fceae5 jmp 0xfceae9
00fceae7 xor eax eax
00fceae9 mov dword ptr [0x12a23cc] eax
00fceaee call 0xfcebf8
00fceaf3 and dword ptr [0xb690d34] 0
00fceafa and dword ptr [0xb684bfc] 0
00fceb01 leave
00fceb02 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
