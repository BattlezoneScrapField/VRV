# SetMusicIntensity (0x1683be)

- Ticket: T-481
- RVA: `0x1683be` / VA: `0xf483be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 12 bytes, decoded 12 bytes, 5 instructions
- Body SHA256: `917119336c1d180f689b8de2386ffe267b01a1ec0391fb89318b0499bbce5a92`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-481-0x1683be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1683be.txt`

<!-- procedure-contracts: 0x1683be -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: mov:2, push:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf483a8

## Supported behavioral claims
A 5-instruction body over 12 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, pop:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1683be; no runtime behavior is claimed.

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
00f483be push ebp
00f483bf mov ebp esp
00f483c1 mov ecx dword ptr [ebp + 8]
00f483c4 pop ebp
00f483c5 jmp 0xf483a8
```

## Acceptance
The per-RVA result in [acceptance-t481.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t481.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-481` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
