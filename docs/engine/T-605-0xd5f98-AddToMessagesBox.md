# AddToMessagesBox (0xd5f98)

- Ticket: T-605
- RVA: `0xd5f98` / VA: `0xeb5f98`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 20 bytes, decoded 20 bytes, 10 instructions
- Body SHA256: `7308359fd24e64b7f8557b4900bcab6bb6f4aaf8e261ddad40c612f9cf84b746`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5f98.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5f98.txt`

<!-- procedure-contracts: 0xd5f98 -->

## Observed static contract
- Direct callees observed: 0x1eba04 (FUN_00fcba04)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, pop:2, and:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfcba04

## Supported behavioral claims
A 10-instruction body over 20 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, pop:2, and:1, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1eba04 (FUN_00fcba04). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5f98; no runtime behavior is claimed.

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
00eb5f98 push ebp
00eb5f99 mov ebp esp
00eb5f9b push ecx
00eb5f9c mov ecx dword ptr [ebp + 8]
00eb5f9f mov eax esp
00eb5fa1 and dword ptr [eax] 0
00eb5fa4 call 0xfcba04
00eb5fa9 pop ecx
00eb5faa pop ebp
00eb5fab ret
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
