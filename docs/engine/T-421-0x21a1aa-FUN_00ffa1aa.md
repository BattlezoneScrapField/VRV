# FUN_00ffa1aa (0x21a1aa)

- Ticket: T-421
- RVA: `0x21a1aa` / VA: `0xffa1aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 13 instructions
- Body SHA256: `d5626d7ea889d08a62baf74cb612e92408ad916ca7d65d564133744838495173`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-421-0x21a1aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21a1aa.txt`

<!-- procedure-contracts: 0x21a1aa -->

## Observed static contract
- Direct callees observed: 0x72ea4 (free)
- Direct callers observed (1 total): 0x37a55 (FUN_00e17a26)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: and:3, push:2, pop:2, dec:1, mov:1, cmp:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xffa1c6, 0xe52ea4

## Supported behavioral claims
This body a 13-instruction body over 37 retained bytes with 1 observed direct callers. Mnemonic profile: and:3, push:2, pop:2, dec:1, mov:1, cmp:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72ea4 (free). Direct callers (sample): 0x37a55 (FUN_00e17a26). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21a1aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00ffa1aa dec dword ptr [0x12a2e30]
00ffa1b0 push esi
00ffa1b1 mov esi ecx
00ffa1b3 cmp dword ptr [esi + 8] 0
00ffa1b7 je 0xffa1c6
00ffa1b9 push dword ptr [esi + 8]
00ffa1bc call 0xe52ea4
00ffa1c1 and dword ptr [esi + 8] 0
00ffa1c5 pop ecx
00ffa1c6 and dword ptr [esi] 0
00ffa1c9 and dword ptr [esi + 4] 0
00ffa1cd pop esi
00ffa1ce ret
```

## Acceptance
The per-RVA result in [acceptance-t421.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t421.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-421` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
