# FUN_00e2fff0 (0x4fff0)

- Ticket: T-660
- RVA: `0x4fff0` / VA: `0xe2fff0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 20 instructions
- Body SHA256: `0e83a671d53dd736420002edeb326283df3ca16f3c5bb7560d5a6cebee28c2b4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-660-0x4fff0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4fff0.txt`

<!-- procedure-contracts: 0x4fff0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x2d05a7 (FUN_010b0230)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:3, pop:3, test:2, je:2, call:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1245d01, 0xe30011, 0x1133140, 0x1245d01, 0xe3002d, 0x1133144

## Supported behavioral claims
A 20-instruction body over 65 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, push:3, pop:3, test:2, je:2, call:1, jmp:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2d05a7 (FUN_010b0230). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4fff0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00e2fff0 push ebp
00e2fff1 mov ebp esp
00e2fff3 mov dl byte ptr [0x1245d01]
00e2fff9 push esi
00e2fffa mov esi ecx
00e2fffc test dl dl
00e2fffe je 0xe30011
00e30000 push 0x13dc3c8
00e30005 call dword ptr [0x1133140]
00e3000b mov dl byte ptr [0x1245d01]
00e30011 mov al byte ptr [ebp + 8]
00e30014 mov byte ptr [esi + 0xd9] al
00e3001a pop esi
00e3001b test dl dl
00e3001d je 0xe3002d
00e3001f mov dword ptr [ebp + 8] 0x13dc3c8
00e30026 pop ebp
00e30027 jmp dword ptr [0x1133144]
00e3002d pop ebp
00e3002e ret 4
```

## Acceptance
The per-RVA result in [acceptance-t660.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t660.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-660` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
