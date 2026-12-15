# `scalar_deleting_destructor' (0xf8e9)

- Ticket: T-334
- RVA: `0xf8e9` / VA: `0xdef8e9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 16 instructions
- Body SHA256: `b7a5d9dc4ab1a98a26f4ea38d890fdc8e7a47bec997a51a5e1381db09ace4b8d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf8e9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf8e9.txt`

<!-- procedure-contracts: 0xf8e9 -->

## Observed static contract
- Direct callees observed: 0xcbd21 (FUN_00eabd21), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeabd21, 0xdef907, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xcbd21 (FUN_00eabd21), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf8e9; no runtime behavior is claimed.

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
00def8e9 push ebp
00def8ea mov ebp esp
00def8ec push esi
00def8ed mov esi ecx
00def8ef call 0xeabd21
00def8f4 test byte ptr [ebp + 8] 1
00def8f8 je 0xdef907
00def8fa push 0x88
00def8ff push esi
00def900 call 0xe52e8d
00def905 pop ecx
00def906 pop ecx
00def907 mov eax esi
00def909 pop esi
00def90a pop ebp
00def90b ret 4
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
