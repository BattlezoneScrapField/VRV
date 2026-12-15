# FUN_00ded8e0 (0xd8e0)

- Ticket: T-333
- RVA: `0xd8e0` / VA: `0xded8e0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 23 instructions
- Body SHA256: `ebf19cefbdc157ae8a012c49db34daed5de909a8f05196013c0a571a65d1c307`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd8e0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8e0.txt`

<!-- procedure-contracts: 0xd8e0 -->

## Observed static contract
- Direct callees observed: 0xa163f (FUN_00e8163f), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x118b600, 0xe8163f, 0xded914, 0xded90a, 0x110c88b, 0xded914, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa163f (FUN_00e8163f), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8e0; no runtime behavior is claimed.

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
00ded8e0 push ebp
00ded8e1 mov ebp esp
00ded8e3 push esi
00ded8e4 mov esi ecx
00ded8e6 mov dword ptr [esi] 0x118b600
00ded8ec call 0xe8163f
00ded8f1 test byte ptr [ebp + 8] 1
00ded8f5 je 0xded914
00ded8f7 test byte ptr [ebp + 8] 4
00ded8fb jne 0xded90a
00ded8fd push esi
00ded8fe mov ecx 0x14982c8
00ded903 call 0x110c88b
00ded908 jmp 0xded914
00ded90a push 0x20
00ded90c push esi
00ded90d call 0xdeabb0
00ded912 pop ecx
00ded913 pop ecx
00ded914 mov eax esi
00ded916 pop esi
00ded917 pop ebp
00ded918 ret 4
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
