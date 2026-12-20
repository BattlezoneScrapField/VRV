# GetTeamRelationship (0xd2c24)

- Ticket: T-604
- RVA: `0xd2c24` / VA: `0xeb2c24`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 20 instructions
- Body SHA256: `bc72d5205176964d26210eae5c8fa4518c3c4e8fa64a2d737e99ecd89048470d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2c24.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2c24.txt`

<!-- procedure-contracts: 0xd2c24 -->

## Observed static contract
- Direct callees observed: 0x1f0eb1 (FUN_00fd0eb1), 0x1f0eb1 (FUN_00fd0eb1), 0x1f16ab (FUN_00fd16ab)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:3, call:3, test:2, je:2, pop:2, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfd0eb1, 0xeb2c4c, 0xfd0eb1, 0xeb2c4c, 0xfd16ab, 0xeb2c4e

## Supported behavioral claims
A 20-instruction body over 45 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:3, call:3, test:2, je:2, pop:2, jmp:1, xor:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1f0eb1 (FUN_00fd0eb1), 0x1f0eb1 (FUN_00fd0eb1), 0x1f16ab (FUN_00fd16ab). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2c24; no runtime behavior is claimed.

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
00eb2c24 push ebp
00eb2c25 mov ebp esp
00eb2c27 mov ecx dword ptr [ebp + 8]
00eb2c2a push esi
00eb2c2b call 0xfd0eb1
00eb2c30 mov esi eax
00eb2c32 test esi esi
00eb2c34 je 0xeb2c4c
00eb2c36 mov ecx dword ptr [ebp + 0xc]
00eb2c39 call 0xfd0eb1
00eb2c3e test eax eax
00eb2c40 je 0xeb2c4c
00eb2c42 push eax
00eb2c43 mov ecx esi
00eb2c45 call 0xfd16ab
00eb2c4a jmp 0xeb2c4e
00eb2c4c xor eax eax
00eb2c4e pop esi
00eb2c4f pop ebp
00eb2c50 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
