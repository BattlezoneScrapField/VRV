# FUN_00e39afc (0x59afc)

- Ticket: T-332
- RVA: `0x59afc` / VA: `0xe39afc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 16 instructions
- Body SHA256: `5c67d3aacccb01a6d7e543f8dab79bf71dfca5f929760b378dcf2d342a813c8c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x59afc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x59afc.txt`

<!-- procedure-contracts: 0x59afc -->

## Observed static contract
- Direct callees observed: 0x31ba60 (FUN_010fba60), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x10fba60, 0xe39b17, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x31ba60 (FUN_010fba60), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x59afc; no runtime behavior is claimed.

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
00e39afc push ebp
00e39afd mov ebp esp
00e39aff push esi
00e39b00 mov esi ecx
00e39b02 call 0x10fba60
00e39b07 test byte ptr [ebp + 8] 1
00e39b0b je 0xe39b17
00e39b0d push 0x38
00e39b0f push esi
00e39b10 call 0xe52e8d
00e39b15 pop ecx
00e39b16 pop ecx
00e39b17 mov eax esi
00e39b19 pop esi
00e39b1a pop ebp
00e39b1b ret 4
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
