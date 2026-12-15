# FUN_00f84dac (0x1a4dac)

- Ticket: T-524
- RVA: `0x1a4dac` / VA: `0xf84dac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 22 bytes, decoded 22 bytes, 5 instructions
- Body SHA256: `d83c0b92cff324b61e6b5e164ffd3f2a72d5913758f23289d8d673151708e2cc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-524-0x1a4dac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1a4dac.txt`

<!-- procedure-contracts: 0x1a4dac -->

## Observed static contract
- Direct callees observed: 0x1a2ac8 (FUN_00f82ac8)
- Direct callers observed (6 total): 0xd9938 (SetGroup), 0xda8d5 (SetBestGroup), 0xda926 (SetBestGroup), 0x189855 (FUN_00f697e2), 0x1de03a (FUN_00fbdfd7), 0x1de214 (FUN_00fbdfd7)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: cmp:1, je:1, call:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf84dc1, 0xf82ac8

## Supported behavioral claims
A 5-instruction body over 22 retained bytes with 6 observed direct callers. Mnemonic profile: cmp:1, je:1, call:1, and:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1a2ac8 (FUN_00f82ac8). Direct callers (sample): 0xd9938 (SetGroup), 0xda8d5 (SetBestGroup), 0xda926 (SetBestGroup), 0x189855 (FUN_00f697e2), 0x1de03a (FUN_00fbdfd7), 0x1de214 (FUN_00fbdfd7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1a4dac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 5 instructions)
```asm
00f84dac cmp dword ptr [0x128585c] 0
00f84db3 je 0xf84dc1
00f84db5 call 0xf82ac8
00f84dba and dword ptr [0x128585c] 0
00f84dc1 ret
```

## Acceptance
The per-RVA result in [acceptance-t524.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t524.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-524` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
