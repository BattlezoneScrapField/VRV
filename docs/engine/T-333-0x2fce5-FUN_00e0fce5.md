# FUN_00e0fce5 (0x2fce5)

- Ticket: T-333
- RVA: `0x2fce5` / VA: `0xe0fce5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `04a4a0c00ac120caccac3cacf3c708cf445426d02baaa60edc23e6cf02e27bcf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2fce5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fce5.txt`

<!-- procedure-contracts: 0x2fce5 -->

## Observed static contract
- Direct callees observed: 0x2041c2 (FUN_00fe41c2), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11b7178, 0xfe41c2, 0xe0fd1f, 0xe0fd12, 0xfceb03, 0xe0fd1f, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2041c2 (FUN_00fe41c2), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fce5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00e0fce5 push ebp
00e0fce6 mov ebp esp
00e0fce8 push esi
00e0fce9 mov esi ecx
00e0fceb mov dword ptr [esi] 0x11b7178
00e0fcf1 call 0xfe41c2
00e0fcf6 test byte ptr [ebp + 8] 1
00e0fcfa je 0xe0fd1f
00e0fcfc test byte ptr [ebp + 8] 4
00e0fd00 jne 0xe0fd12
00e0fd02 and dword ptr [esi + 0x2e0] 0
00e0fd09 mov ecx esi
00e0fd0b call 0xfceb03
00e0fd10 jmp 0xe0fd1f
00e0fd12 push 0x4c0
00e0fd17 push esi
00e0fd18 call 0xdeabb0
00e0fd1d pop ecx
00e0fd1e pop ecx
00e0fd1f mov eax esi
00e0fd21 pop esi
00e0fd22 pop ebp
00e0fd23 ret 4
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
