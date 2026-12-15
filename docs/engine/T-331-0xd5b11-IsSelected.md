# IsSelected (0xd5b11)

- Ticket: T-331
- RVA: `0xd5b11` / VA: `0xeb5b11`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 14 instructions
- Body SHA256: `b54376531c1647e57f40b84e292f87635ca06df797c6f58c24b76f4bf0f43698`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd5b11.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5b11.txt`

<!-- procedure-contracts: 0xd5b11 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, jne:1, xor:1, shr:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb5b24

## Supported behavioral claims
This body a 14-instruction body over 32 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, jne:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5b11; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb5b11 push ebp
00eb5b12 mov ebp esp
00eb5b14 mov ecx dword ptr [ebp + 8]
00eb5b17 call 0xf36c88
00eb5b1c test eax eax
00eb5b1e jne 0xeb5b24
00eb5b20 xor al al
00eb5b22 pop ebp
00eb5b23 ret
00eb5b24 mov eax dword ptr [eax + 0x46c]
00eb5b2a shr eax 4
00eb5b2d and al 1
00eb5b2f pop ebp
00eb5b30 ret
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
