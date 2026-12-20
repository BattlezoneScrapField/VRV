# StartAnimation (0xd59b5)

- Ticket: T-604
- RVA: `0xd59b5` / VA: `0xeb59b5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 11 instructions
- Body SHA256: `1916f8bb8a4cbdc20b554c9336138917fdc8689e08de4401061bb33519e53f9b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd59b5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd59b5.txt`

<!-- procedure-contracts: 0xd59b5 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:2, je:2, push:1, call:1, test:1, cmp:1, or:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb59d4, 0xeb59d4

## Supported behavioral claims
A 11-instruction body over 33 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, je:2, push:1, call:1, test:1, cmp:1, or:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd59b5; no runtime behavior is claimed.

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
00eb59b5 push ebp
00eb59b6 mov ebp esp
00eb59b8 mov ecx dword ptr [ebp + 8]
00eb59bb call 0xf36c88
00eb59c0 test eax eax
00eb59c2 je 0xeb59d4
00eb59c4 cmp dword ptr [eax + 0x250] 0
00eb59cb je 0xeb59d4
00eb59cd or dword ptr [eax + 0x24c] 1
00eb59d4 pop ebp
00eb59d5 ret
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
