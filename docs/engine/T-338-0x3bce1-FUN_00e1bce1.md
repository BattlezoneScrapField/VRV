# FUN_00e1bce1 (0x3bce1)

- Ticket: T-338
- RVA: `0x3bce1` / VA: `0xe1bce1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `bb1366052d67bf4e91526256542e66bd8f967eb7beaaf3b2f049b877c53d5ca1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x3bce1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3bce1.txt`

<!-- procedure-contracts: 0x3bce1 -->

## Observed static contract
- Direct callees observed: 0x22e781 (FUN_0100e781), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x100e781, 0xe1bd12, 0xe1bd05, 0x110c88b, 0xe1bd12, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x22e781 (FUN_0100e781), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3bce1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00e1bce1 push ebp
00e1bce2 mov ebp esp
00e1bce4 push esi
00e1bce5 mov esi ecx
00e1bce7 call 0x100e781
00e1bcec test byte ptr [ebp + 8] 1
00e1bcf0 je 0xe1bd12
00e1bcf2 test byte ptr [ebp + 8] 4
00e1bcf6 jne 0xe1bd05
00e1bcf8 push esi
00e1bcf9 mov ecx 0x1860da8
00e1bcfe call 0x110c88b
00e1bd03 jmp 0xe1bd12
00e1bd05 push 0x544
00e1bd0a push esi
00e1bd0b call 0xdeabb0
00e1bd10 pop ecx
00e1bd11 pop ecx
00e1bd12 mov eax esi
00e1bd14 pop esi
00e1bd15 pop ebp
00e1bd16 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
