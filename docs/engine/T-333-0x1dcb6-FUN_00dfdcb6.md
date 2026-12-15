# FUN_00dfdcb6 (0x1dcb6)

- Ticket: T-333
- RVA: `0x1dcb6` / VA: `0xdfdcb6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 17 instructions
- Body SHA256: `819a205b35dc805a45bdc2f8b152cd37a1b44a7a46703e192d71b3f9837dc5d1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1dcb6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dcb6.txt`

<!-- procedure-contracts: 0x1dcb6 -->

## Observed static contract
- Direct callees observed: 0x161387 (FUN_00f41387), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11a0ffc, 0xf41387, 0xdfdcda, 0xe52e8d

## Supported behavioral claims
This body a 17-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x161387 (FUN_00f41387), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dcb6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00dfdcb6 push ebp
00dfdcb7 mov ebp esp
00dfdcb9 push esi
00dfdcba mov esi ecx
00dfdcbc mov dword ptr [esi] 0x11a0ffc
00dfdcc2 call 0xf41387
00dfdcc7 test byte ptr [ebp + 8] 1
00dfdccb je 0xdfdcda
00dfdccd push 0x4530
00dfdcd2 push esi
00dfdcd3 call 0xe52e8d
00dfdcd8 pop ecx
00dfdcd9 pop ecx
00dfdcda mov eax esi
00dfdcdc pop esi
00dfdcdd pop ebp
00dfdcde ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
