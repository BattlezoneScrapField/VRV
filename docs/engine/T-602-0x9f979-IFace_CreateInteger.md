# IFace_CreateInteger (0x9f979)

- Ticket: T-602
- RVA: `0x9f979` / VA: `0xe7f979`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 23 bytes, decoded 23 bytes, 10 instructions
- Body SHA256: `31e5654c1729e48b7f84827b33463a9a1bfce4355d30ad9da4009d8b256cfd1f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9f979.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f979.txt`

<!-- procedure-contracts: 0x9f979 -->

## Observed static contract
- Direct callees observed: 0x3335c8 (FUN_011135c8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11135c8

## Supported behavioral claims
A 10-instruction body over 23 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:1, call:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x3335c8 (FUN_011135c8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f979; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00e7f979 push ebp
00e7f97a mov ebp esp
00e7f97c push 0
00e7f97e push 0
00e7f980 push dword ptr [ebp + 0xc]
00e7f983 push dword ptr [ebp + 8]
00e7f986 call 0x11135c8
00e7f98b add esp 0x10
00e7f98e pop ebp
00e7f98f ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
