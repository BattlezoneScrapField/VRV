# FUN_00e0fdfe (0x2fdfe)

- Ticket: T-332
- RVA: `0x2fdfe` / VA: `0xe0fdfe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 17 instructions
- Body SHA256: `5183c40d03e386b1fb22c30ed53c60881e615653c249216cf94e70010b0b823b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x2fdfe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fdfe.txt`

<!-- procedure-contracts: 0x2fdfe -->

## Observed static contract
- Direct callees observed: 0x1f1fcb (FUN_00fd1fcb), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11ba758, 0xfd1fcb, 0xe0fe22, 0xe52e8d

## Supported behavioral claims
This body a 17-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1f1fcb (FUN_00fd1fcb), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fdfe; no runtime behavior is claimed.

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
00e0fdfe push ebp
00e0fdff mov ebp esp
00e0fe01 push esi
00e0fe02 mov esi ecx
00e0fe04 mov dword ptr [esi] 0x11ba758
00e0fe0a call 0xfd1fcb
00e0fe0f test byte ptr [ebp + 8] 1
00e0fe13 je 0xe0fe22
00e0fe15 push 0x7a0
00e0fe1a push esi
00e0fe1b call 0xe52e8d
00e0fe20 pop ecx
00e0fe21 pop ecx
00e0fe22 mov eax esi
00e0fe24 pop esi
00e0fe25 pop ebp
00e0fe26 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
