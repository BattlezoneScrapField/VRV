# FUN_00fcb6d3 (0x1eb6d3)

- Ticket: T-417
- RVA: `0x1eb6d3` / VA: `0xfcb6d3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 129 bytes, decoded 129 bytes, 41 instructions
- Body SHA256: `277cd4bc315efbffe760df5db62e5a3902559d63f8aa8b51349dec2e8a71efdb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-417-0x1eb6d3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eb6d3.txt`

<!-- procedure-contracts: 0x1eb6d3 -->

## Observed static contract
- Direct callees observed: 0x16fb9 (FUN_00df6fb9), 0x16fb9 (FUN_00df6fb9), 0x3164bb (FUN_010f64bb)
- Direct callers observed (3 total): 0x1bca10 (FUN_00f9c78b), 0x1bcaab (FUN_00f9ca2a), 0x1bcb50 (FUN_00f9cac7)
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, test:5, call:5, je:4, cmp:3, push:3, xor:2, cmove:2, jne:2, pop:2, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcb708, 0xfcb752, 0xdf6fb9, 0xfcb752, 0x10f64bb, 0xfcb752, 0xdf6fb9, 0xfcb738

## Supported behavioral claims
This body a 41-instruction body over 129 retained bytes with 3 observed direct callers. Mnemonic profile: mov:11, test:5, call:5, je:4, cmp:3, push:3, xor:2, cmove:2, jne:2, pop:2, jmp:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x16fb9 (FUN_00df6fb9), 0x16fb9 (FUN_00df6fb9), 0x3164bb (FUN_010f64bb). Direct callers (sample): 0x1bca10 (FUN_00f9c78b), 0x1bcaab (FUN_00f9ca2a), 0x1bcb50 (FUN_00f9cac7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eb6d3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00fcb6d3 cmp byte ptr [0x129a58c] 0
00fcb6da push esi
00fcb6db je 0xfcb708
00fcb6dd mov edx dword ptr [0x12a2378]
00fcb6e3 test edx edx
00fcb6e5 je 0xfcb752
00fcb6e7 mov ecx 0x18691bc
00fcb6ec call 0xdf6fb9
00fcb6f1 mov ecx dword ptr [0x18691c4]
00fcb6f7 xor esi esi
00fcb6f9 test al al
00fcb6fb cmove ecx esi
00fcb6fe cmp edx ecx
00fcb700 jne 0xfcb752
00fcb702 pop esi
00fcb703 jmp 0x10f64bb
00fcb708 mov edx dword ptr [0x12a2380]
00fcb70e test edx edx
00fcb710 je 0xfcb752
00fcb712 mov ecx 0x18691bc
00fcb717 call 0xdf6fb9
00fcb71c mov ecx dword ptr [0x18691c4]
00fcb722 xor esi esi
00fcb724 test al al
00fcb726 cmove ecx esi
00fcb729 cmp edx ecx
00fcb72b jne 0xfcb738
00fcb72d call 0x10f64bb
00fcb732 mov edx dword ptr [0x12a2380]
00fcb738 mov eax dword ptr [edx]
00fcb73a mov ecx edx
00fcb73c push 1
```

## Acceptance
The per-RVA result in [acceptance-t417.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t417.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-417` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
