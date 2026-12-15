# FUN_00ded2bd (0xd2bd)

- Ticket: T-334
- RVA: `0xd2bd` / VA: `0xded2bd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `5c0b76184bf44303e4643b612979fc357bee6fc1982cef6012d796ec1f922286`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xd2bd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2bd.txt`

<!-- procedure-contracts: 0xd2bd -->

## Observed static contract
- Direct callees observed: 0xadbec (FUN_00e8dbec), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe8dbec, 0xded2ee, 0xded2e1, 0x110c88b, 0xded2ee, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xadbec (FUN_00e8dbec), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2bd; no runtime behavior is claimed.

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
00ded2bd push ebp
00ded2be mov ebp esp
00ded2c0 push esi
00ded2c1 mov esi ecx
00ded2c3 call 0xe8dbec
00ded2c8 test byte ptr [ebp + 8] 1
00ded2cc je 0xded2ee
00ded2ce test byte ptr [ebp + 8] 4
00ded2d2 jne 0xded2e1
00ded2d4 push esi
00ded2d5 mov ecx 0x1498218
00ded2da call 0x110c88b
00ded2df jmp 0xded2ee
00ded2e1 push 0x180
00ded2e6 push esi
00ded2e7 call 0xdeabb0
00ded2ec pop ecx
00ded2ed pop ecx
00ded2ee mov eax esi
00ded2f0 pop esi
00ded2f1 pop ebp
00ded2f2 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
