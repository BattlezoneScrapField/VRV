# KeyEncryption (0x29a63)

- Ticket: T-338
- RVA: `0x29a63` / VA: `0xe09a63`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 12 instructions
- Body SHA256: `61bf7fadf89a7de9d7e0d958e34cdae1c17af6deb2de13d7ea80592a4aac05a0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x29a63.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x29a63.txt`

<!-- procedure-contracts: 0x29a63 -->

## Observed static contract
- Direct callees observed: 0x2a1e73 (FUN_01081e73)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1081e73

## Supported behavioral claims
This body a 12-instruction body over 28 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2a1e73 (FUN_01081e73). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x29a63; no runtime behavior is claimed.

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
00e09a63 push ebp
00e09a64 mov ebp esp
00e09a66 push ecx
00e09a67 push dword ptr [ebp + 0x10]
00e09a6a push 1
00e09a6c push dword ptr [ebp + 8]
00e09a6f push dword ptr [ecx + 4]
00e09a72 mov ecx dword ptr [ebp + 0xc]
00e09a75 call 0x1081e73
00e09a7a pop ecx
00e09a7b pop ebp
00e09a7c ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
