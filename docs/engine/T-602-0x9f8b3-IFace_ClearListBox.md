# IFace_ClearListBox (0x9f8b3)

- Ticket: T-602
- RVA: `0x9f8b3` / VA: `0xe7f8b3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 12 instructions
- Body SHA256: `3764b7a944293c7a1563b465119fbcd772810419af2f90ff7f5adecbcb1cc620`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9f8b3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f8b3.txt`

<!-- procedure-contracts: 0x9f8b3 -->

## Observed static contract
- Direct callees observed: 0x318e2d (FUN_010f8e2d), 0x318e53 (FUN_010f8e53)
- Direct callers observed (3 total): 0xb0727 (FUN_00e90677), 0xb0b6d (FUN_00e90b67), 0xfcbe1 (FUN_00edcbcc)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, call:2, pop:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x10f8e2d, 0xe7f8ca, 0x10f8e53

## Supported behavioral claims
A 12-instruction body over 26 retained bytes with 3 observed direct callers. Mnemonic profile: mov:3, push:2, call:2, pop:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x318e2d (FUN_010f8e2d), 0x318e53 (FUN_010f8e53). Direct callers (sample): 0xb0727 (FUN_00e90677), 0xb0b6d (FUN_00e90b67), 0xfcbe1 (FUN_00edcbcc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f8b3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00e7f8b3 push ebp
00e7f8b4 mov ebp esp
00e7f8b6 push ecx
00e7f8b7 mov ecx dword ptr [ebp + 8]
00e7f8ba call 0x10f8e2d
00e7f8bf test eax eax
00e7f8c1 je 0xe7f8ca
00e7f8c3 mov ecx eax
00e7f8c5 call 0x10f8e53
00e7f8ca pop ecx
00e7f8cb pop ebp
00e7f8cc ret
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
