# KeyEncryption (0x29a7f)

- Ticket: T-338
- RVA: `0x29a7f` / VA: `0xe09a7f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 12 instructions
- Body SHA256: `399bc35cfd88823b5c8dd8cf6139066d405ee2e9220388fd485b55723e657e53`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x29a7f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x29a7f.txt`

<!-- procedure-contracts: 0x29a7f -->

## Observed static contract
- Direct callees observed: 0x2a1e73 (FUN_01081e73)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1081e73

## Supported behavioral claims
This body a 12-instruction body over 28 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2a1e73 (FUN_01081e73). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x29a7f; no runtime behavior is claimed.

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
00e09a7f push ebp
00e09a80 mov ebp esp
00e09a82 push ecx
00e09a83 push dword ptr [ebp + 0x10]
00e09a86 push 0
00e09a88 push dword ptr [ebp + 8]
00e09a8b push dword ptr [ecx + 4]
00e09a8e mov ecx dword ptr [ebp + 0xc]
00e09a91 call 0x1081e73
00e09a96 pop ecx
00e09a97 pop ebp
00e09a98 ret 0xc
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
