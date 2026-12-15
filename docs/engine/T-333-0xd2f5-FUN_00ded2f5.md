# FUN_00ded2f5 (0xd2f5)

- Ticket: T-333
- RVA: `0xd2f5` / VA: `0xded2f5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `3bf89ab9433e8ea81ba17a2039972f1512d09df70fb0fa2162a07c341027c2be`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd2f5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2f5.txt`

<!-- procedure-contracts: 0xd2f5 -->

## Observed static contract
- Direct callees observed: 0xa163f (FUN_00e8163f), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe8163f, 0xded323, 0xded319, 0x110c88b, 0xded323, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa163f (FUN_00e8163f), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2f5; no runtime behavior is claimed.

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
00ded2f5 push ebp
00ded2f6 mov ebp esp
00ded2f8 push esi
00ded2f9 mov esi ecx
00ded2fb call 0xe8163f
00ded300 test byte ptr [ebp + 8] 1
00ded304 je 0xded323
00ded306 test byte ptr [ebp + 8] 4
00ded30a jne 0xded319
00ded30c push esi
00ded30d mov ecx 0x1498270
00ded312 call 0x110c88b
00ded317 jmp 0xded323
00ded319 push 0x20
00ded31b push esi
00ded31c call 0xdeabb0
00ded321 pop ecx
00ded322 pop ecx
00ded323 mov eax esi
00ded325 pop esi
00ded326 pop ebp
00ded327 ret 4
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
