# SetTeamColors (0xd313d)

- Ticket: T-604
- RVA: `0xd313d` / VA: `0xeb313d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 8 instructions
- Body SHA256: `949b1fed534f3d0bc5b37785ebaea02bcd5595da4b9978e816cfa674d23b4d6b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd313d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd313d.txt`

<!-- procedure-contracts: 0xd313d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x192f59 (FUN_00f72e26), 0x1bd6cc (unnamed), 0x1bd6e7 (unnamed), 0x1bd702 (unnamed)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 2}`
- Mnemonic profile: pop:2, jmp:2, push:1, mov:1, cmp:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeb314f, 0xeb3361, 0xeb32bb

## Supported behavioral claims
A 8-instruction body over 24 retained bytes with 4 observed direct callers. Mnemonic profile: pop:2, jmp:2, push:1, mov:1, cmp:1, je:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 2}. Resolved callees (sample): none. Direct callers (sample): 0x192f59 (FUN_00f72e26), 0x1bd6cc (unnamed), 0x1bd6e7 (unnamed), 0x1bd702 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd313d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00eb313d push ebp
00eb313e mov ebp esp
00eb3140 cmp byte ptr [0x188fe1e] 0
00eb3147 je 0xeb314f
00eb3149 pop ebp
00eb314a jmp 0xeb3361
00eb314f pop ebp
00eb3150 jmp 0xeb32bb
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
