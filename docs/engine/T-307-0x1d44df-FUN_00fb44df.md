# FUN_00fb44df (0x1d44df)

- Ticket: T-307
- RVA: `0x1d44df` / VA: `0xfb44df`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 25 instructions
- Body SHA256: `3d00fa4089a5bcaede24e12d08e02a71f92dafd73900ed04c6c7958ecc869c93`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x1d44df.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d44df.txt`

<!-- procedure-contracts: 0x1d44df -->

## Observed static contract
- Direct callees observed: 0x1df39d (FUN_00fbf39d), 0x1dca55 (FUN_00fbca55), 0xf7040 (FUN_00ed7040)
- Direct callers observed (1 total): 0x11ba2a (FUN_00efb57d)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:4, call:3, pop:3, cmp:2, je:1, test:1, js:1, jge:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xfb451a, 0xfbf39d, 0xfb4512, 0xfb4512, 0xfbca55, 0xfb451a, 0xed7040

## Supported behavioral claims
This body a 25-instruction body over 63 retained bytes with 1 observed direct callers. Mnemonic profile: push:7, mov:4, call:3, pop:3, cmp:2, je:1, test:1, js:1. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1df39d (FUN_00fbf39d), 0x1dca55 (FUN_00fbca55), 0xf7040 (FUN_00ed7040). Direct callers (sample): 0x11ba2a (FUN_00efb57d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d44df; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00fb44df push ebp
00fb44e0 mov ebp esp
00fb44e2 push ecx
00fb44e3 cmp dword ptr [ebp + 8] 0
00fb44e7 push esi
00fb44e8 mov esi edx
00fb44ea je 0xfb451a
00fb44ec call 0xfbf39d
00fb44f1 test eax eax
00fb44f3 js 0xfb4512
00fb44f5 cmp eax dword ptr [0x129aa58]
00fb44fb jge 0xfb4512
00fb44fd push dword ptr [ebp + 0xc]
00fb4500 mov ecx dword ptr [0x12a1a50]
00fb4506 push dword ptr [ebp + 8]
00fb4509 push esi
00fb450a push eax
00fb450b call 0xfbca55
00fb4510 jmp 0xfb451a
00fb4512 mov ecx dword ptr [ebp + 0xc]
00fb4515 call 0xed7040
00fb451a pop esi
00fb451b pop ecx
00fb451c pop ebp
00fb451d ret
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
