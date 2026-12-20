# SaveObjects (0xd58f9)

- Ticket: T-604
- RVA: `0xd58f9` / VA: `0xeb58f9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 11 instructions
- Body SHA256: `a7047426c4cf8ef03223b00c28769b41ccf1b3174a4558093a7b8dba97f217e7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd58f9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd58f9.txt`

<!-- procedure-contracts: 0xd58f9 -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x118d95c, 0x118d834, 0x118d808, 0x110d6a8

## Supported behavioral claims
A 11-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd58f9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00eb58f9 push 0x118d95c
00eb58fe push 0xb642054
00eb5903 mov dword ptr [0xb642060] 0x118d834
00eb590d mov dword ptr [0xb642058] 0x118d808
00eb5917 mov dword ptr [0xb64205c] 0x10c0
00eb5921 mov dword ptr [0xb642064] 1
00eb592b mov byte ptr [0xb642069] 1
00eb5932 call 0x110d6a8
00eb5937 pop ecx
00eb5938 pop ecx
00eb5939 ret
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
