# IFace_AddTextItem (0x9f890)

- Ticket: T-467
- RVA: `0x9f890` / VA: `0xe7f890`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 15 instructions
- Body SHA256: `29bea83fb2ce36feb7e44ecadde79597140fa2fefdb876283ee6cdc7eaefbabd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-467-0x9f890.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f890.txt`

<!-- procedure-contracts: 0x9f890 -->

## Observed static contract
- Direct callees observed: 0x318e2d (FUN_010f8e2d), 0x318e7e (FUN_010f8e7e)
- Direct callers observed (1 total): 0xb073b (FUN_00e90677)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, call:2, test:1, je:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x10f8e2d, 0xe7f8b1, 0x10f8e7e

## Supported behavioral claims
This body a 15-instruction body over 35 retained bytes with 1 observed direct callers. Mnemonic profile: push:4, mov:4, call:2, test:1, je:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x318e2d (FUN_010f8e2d), 0x318e7e (FUN_010f8e7e). Direct callers (sample): 0xb073b (FUN_00e90677). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f890; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00e7f890 push ebp
00e7f891 mov ebp esp
00e7f893 mov ecx dword ptr [ebp + 8]
00e7f896 call 0x10f8e2d
00e7f89b test eax eax
00e7f89d je 0xe7f8b1
00e7f89f push ecx
00e7f8a0 mov ecx esp
00e7f8a2 push 0
00e7f8a4 push dword ptr [ebp + 0xc]
00e7f8a7 and dword ptr [ecx] 0
00e7f8aa mov ecx eax
00e7f8ac call 0x10f8e7e
00e7f8b1 pop ebp
00e7f8b2 ret
```

## Acceptance
The per-RVA result in [acceptance-t467.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t467.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-467` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
