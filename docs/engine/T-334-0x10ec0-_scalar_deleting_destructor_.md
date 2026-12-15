# `scalar_deleting_destructor' (0x10ec0)

- Ticket: T-334
- RVA: `0x10ec0` / VA: `0xdf0ec0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 16 instructions
- Body SHA256: `ccc74b9a512018088e6cb374e3c28d4380a6c49fff909ede2dc4e537a9a1b73c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x10ec0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10ec0.txt`

<!-- procedure-contracts: 0x10ec0 -->

## Observed static contract
- Direct callees observed: 0xe0793 (FUN_00ec0793), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec0793, 0xdf0ede, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xe0793 (FUN_00ec0793), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10ec0; no runtime behavior is claimed.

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
00df0ec0 push ebp
00df0ec1 mov ebp esp
00df0ec3 push esi
00df0ec4 mov esi ecx
00df0ec6 call 0xec0793
00df0ecb test byte ptr [ebp + 8] 1
00df0ecf je 0xdf0ede
00df0ed1 push 0x80
00df0ed6 push esi
00df0ed7 call 0xe52e8d
00df0edc pop ecx
00df0edd pop ecx
00df0ede mov eax esi
00df0ee0 pop esi
00df0ee1 pop ebp
00df0ee2 ret 4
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
