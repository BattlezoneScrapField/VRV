# FUN_00e2cbc0 (0x4cbc0)

- Ticket: T-331
- RVA: `0x4cbc0` / VA: `0xe2cbc0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 30 instructions
- Body SHA256: `e7c460d5ac1adab53238543c5592edf983b963fd3d59644a678ead449692b5b3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x4cbc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4cbc0.txt`

<!-- procedure-contracts: 0x4cbc0 -->

## Observed static contract
- Direct callees observed: 0x2b7040 (FUN_01097040), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "returns": 2}`
- Mnemonic profile: mov:9, push:4, pop:4, test:3, call:2, je:2, ret:2, jne:1, cmp:1, jbe:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1097040, 0xe2cc08, 0xe2cbfa, 0xe2cc08, 0xe2cbe6, 0xdeabb0

## Supported behavioral claims
This body a 30-instruction body over 79 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:4, pop:4, test:3, call:2, je:2, ret:2, jne:1. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "returns": 2}. Resolved callees (sample): 0x2b7040 (FUN_01097040), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4cbc0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00e2cbc0 push ebp
00e2cbc1 mov ebp esp
00e2cbc3 push esi
00e2cbc4 mov esi ecx
00e2cbc6 call 0x1097040
00e2cbcb mov eax dword ptr [ebp + 8]
00e2cbce test al 1
00e2cbd0 je 0xe2cc08
00e2cbd2 test al 4
00e2cbd4 jne 0xe2cbfa
00e2cbd6 test esi esi
00e2cbd8 je 0xe2cc08
00e2cbda cmp dword ptr [0x65ff330] 0
00e2cbe1 jbe 0xe2cbe6
00e2cbe3 mov byte ptr [esi] 0
00e2cbe6 mov eax dword ptr [0x65ff344]
00e2cbeb mov dword ptr [esi] eax
00e2cbed mov eax esi
00e2cbef mov dword ptr [0x65ff344] esi
00e2cbf5 pop esi
00e2cbf6 pop ebp
00e2cbf7 ret 4
00e2cbfa push 0x150
00e2cbff push esi
00e2cc00 call 0xdeabb0
00e2cc05 add esp 8
00e2cc08 mov eax esi
00e2cc0a pop esi
00e2cc0b pop ebp
00e2cc0c ret 4
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
