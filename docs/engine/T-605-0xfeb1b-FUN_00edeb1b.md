# FUN_00edeb1b (0xfeb1b)

- Ticket: T-605
- RVA: `0xfeb1b` / VA: `0xedeb1b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 7 instructions
- Body SHA256: `0cd664f62c570b9418da37a4193efeed1bc792002906b8ff3af74f8865a7405e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xfeb1b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfeb1b.txt`

<!-- procedure-contracts: 0xfeb1b -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xfeac5 (FUN_00edea38), 0xff699 (FUN_00edf1b3), 0x10127a (unnamed), 0x101350 (FUN_00ee129b)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, test:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xedeb2e

## Supported behavioral claims
A 7-instruction body over 26 retained bytes with 4 observed direct callers. Mnemonic profile: mov:4, test:1, jne:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfeac5 (FUN_00edea38), 0xff699 (FUN_00edf1b3), 0x10127a (unnamed), 0x101350 (FUN_00ee129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfeb1b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00edeb1b mov eax dword ptr [0x12a2ec0]
00edeb20 test dl dl
00edeb22 jne 0xedeb2e
00edeb24 mov byte ptr [eax + 0xe] 1
00edeb28 mov byte ptr [eax + 0xcc1] cl
00edeb2e mov byte ptr [eax + 0x20c0] cl
00edeb34 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
