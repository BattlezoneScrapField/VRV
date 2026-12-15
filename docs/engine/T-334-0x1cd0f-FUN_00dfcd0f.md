# FUN_00dfcd0f (0x1cd0f)

- Ticket: T-334
- RVA: `0x1cd0f` / VA: `0xdfcd0f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 16 instructions
- Body SHA256: `0a959c0997f30ab87ffdebc5720bea25654b50e12d77e605bfc9b373006aabab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x1cd0f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cd0f.txt`

<!-- procedure-contracts: 0x1cd0f -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185dd4, 0xdfcd2b, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 35 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cd0f; no runtime behavior is claimed.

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
00dfcd0f push ebp
00dfcd10 mov ebp esp
00dfcd12 test byte ptr [ebp + 8] 1
00dfcd16 push esi
00dfcd17 mov esi ecx
00dfcd19 mov dword ptr [esi] 0x1185dd4
00dfcd1f je 0xdfcd2b
00dfcd21 push 0xc
00dfcd23 push esi
00dfcd24 call 0xe52e8d
00dfcd29 pop ecx
00dfcd2a pop ecx
00dfcd2b mov eax esi
00dfcd2d pop esi
00dfcd2e pop ebp
00dfcd2f ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
