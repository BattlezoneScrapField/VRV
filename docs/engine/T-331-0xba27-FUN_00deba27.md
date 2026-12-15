# FUN_00deba27 (0xba27)

- Ticket: T-331
- RVA: `0xba27` / VA: `0xdeba27`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 16 instructions
- Body SHA256: `5e0c96bcf9311b39bc5e624f25c79f65c0f2544433eceecf6c2392c67703efec`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xba27.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xba27.txt`

<!-- procedure-contracts: 0xba27 -->

## Observed static contract
- Direct callees observed: 0xa163f (FUN_00e8163f), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe8163f, 0xdeba42, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xa163f (FUN_00e8163f), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xba27; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00deba27 push ebp
00deba28 mov ebp esp
00deba2a push esi
00deba2b mov esi ecx
00deba2d call 0xe8163f
00deba32 test byte ptr [ebp + 8] 1
00deba36 je 0xdeba42
00deba38 push 0x1c
00deba3a push esi
00deba3b call 0xe52e8d
00deba40 pop ecx
00deba41 pop ecx
00deba42 mov eax esi
00deba44 pop esi
00deba45 pop ebp
00deba46 ret 4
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
