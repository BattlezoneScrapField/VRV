# IFace_SetString (0x9f9ca)

- Ticket: T-335
- RVA: `0x9f9ca` / VA: `0xe7f9ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 12 instructions
- Body SHA256: `383d02e52e14d781a3b0a5a9153f85b025954b638297f5ef51f0f04c3e85960d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x9f9ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f9ca.txt`

<!-- procedure-contracts: 0x9f9ca -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6)
- Direct callers observed (9 total): 0xafe24 (FUN_00e8fb95), 0xafe2f (FUN_00e8fb95), 0xafe3a (FUN_00e8fb95), 0xb03e1 (FUN_00e90366), 0xb05eb (FUN_00e9042f), 0xb05fc (FUN_00e9042f), 0xb060d (FUN_00e9042f), 0x121c1c (unnamed)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, je:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11135b6, 0xe7f9e4, 0x11141a8

## Supported behavioral claims
This body a 12-instruction body over 28 retained bytes with 9 observed direct callers. Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, je:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x3335b6 (FUN_011135b6). Direct callers (sample): 0xafe24 (FUN_00e8fb95), 0xafe2f (FUN_00e8fb95), 0xafe3a (FUN_00e8fb95), 0xb03e1 (FUN_00e90366), 0xb05eb (FUN_00e9042f), 0xb05fc (FUN_00e9042f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f9ca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00e7f9ca push ebp
00e7f9cb mov ebp esp
00e7f9cd mov ecx dword ptr [ebp + 8]
00e7f9d0 call 0x11135b6
00e7f9d5 test eax eax
00e7f9d7 je 0xe7f9e4
00e7f9d9 mov edx dword ptr [ebp + 0xc]
00e7f9dc mov ecx eax
00e7f9de pop ebp
00e7f9df jmp 0x11141a8
00e7f9e4 pop ebp
00e7f9e5 ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
