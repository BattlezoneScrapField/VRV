# portable_cos (0xd4db6)

- Ticket: T-476
- RVA: `0xd4db6` / VA: `0xeb4db6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 9 instructions
- Body SHA256: `1e360d20129dbaa3ae7345a1dc7a83b46d5e9ffa62fb742aae8fe9b7a2f86709`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-476-0xd4db6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4db6.txt`

<!-- procedure-contracts: 0xd4db6 -->

## Observed static contract
- Direct callees observed: 0x3372a0 (FUN_011172a0)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:2, movss:2, mov:1, call:1, fld:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0x11172a0

## Supported behavioral claims
A 9-instruction body over 24 retained bytes with 0 observed direct callers. Mnemonic profile: push:2, movss:2, mov:1, call:1, fld:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x3372a0 (FUN_011172a0). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd4db6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00eb4db6 push ebp
00eb4db7 mov ebp esp
00eb4db9 push ecx
00eb4dba movss xmm0 dword ptr [ebp + 8]
00eb4dbf call 0x11172a0
00eb4dc4 movss dword ptr [ebp - 4] xmm0
00eb4dc9 fld dword ptr [ebp - 4]
00eb4dcc leave
00eb4dcd ret
```

## Acceptance
The per-RVA result in [acceptance-t476.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t476.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-476` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
