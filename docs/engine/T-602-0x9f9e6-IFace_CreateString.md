# IFace_CreateString (0x9f9e6)

- Ticket: T-602
- RVA: `0x9f9e6` / VA: `0xe7f9e6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 22 bytes, decoded 22 bytes, 11 instructions
- Body SHA256: `20af464940d0ed549aa4beea5f742198c2a60506dfbc4d685e974076924864d6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9f9e6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f9e6.txt`

<!-- procedure-contracts: 0x9f9e6 -->

## Observed static contract
- Direct callees observed: 0x33353a (FUN_0111353a)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, mov:3, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111353a

## Supported behavioral claims
A 11-instruction body over 22 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, mov:3, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x33353a (FUN_0111353a). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f9e6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00e7f9e6 push ebp
00e7f9e7 mov ebp esp
00e7f9e9 mov edx dword ptr [ebp + 0xc]
00e7f9ec mov ecx dword ptr [ebp + 8]
00e7f9ef push 0
00e7f9f1 push 0
00e7f9f3 call 0x111353a
00e7f9f8 pop ecx
00e7f9f9 pop ecx
00e7f9fa pop ebp
00e7f9fb ret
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
