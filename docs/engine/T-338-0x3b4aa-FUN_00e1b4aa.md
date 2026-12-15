# FUN_00e1b4aa (0x3b4aa)

- Ticket: T-338
- RVA: `0x3b4aa` / VA: `0xe1b4aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `0a8e3dd6cdff0120846be65f19d2ffbfdd8f0e9eeffa47cea22fb240f7363168`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x3b4aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3b4aa.txt`

<!-- procedure-contracts: 0x3b4aa -->

## Observed static contract
- Direct callees observed: 0x22c10a (FUN_0100c10a), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x100c10a, 0xe1b4d8, 0xe1b4ce, 0x110c88b, 0xe1b4d8, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x22c10a (FUN_0100c10a), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3b4aa; no runtime behavior is claimed.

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
00e1b4aa push ebp
00e1b4ab mov ebp esp
00e1b4ad push esi
00e1b4ae mov esi ecx
00e1b4b0 call 0x100c10a
00e1b4b5 test byte ptr [ebp + 8] 1
00e1b4b9 je 0xe1b4d8
00e1b4bb test byte ptr [ebp + 8] 4
00e1b4bf jne 0xe1b4ce
00e1b4c1 push esi
00e1b4c2 mov ecx 0x185f7b0
00e1b4c7 call 0x110c88b
00e1b4cc jmp 0xe1b4d8
00e1b4ce push 0x48
00e1b4d0 push esi
00e1b4d1 call 0xdeabb0
00e1b4d6 pop ecx
00e1b4d7 pop ecx
00e1b4d8 mov eax esi
00e1b4da pop esi
00e1b4db pop ebp
00e1b4dc ret 4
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
