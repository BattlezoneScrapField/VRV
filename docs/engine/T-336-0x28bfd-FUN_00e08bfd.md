# FUN_00e08bfd (0x28bfd)

- Ticket: T-336
- RVA: `0x28bfd` / VA: `0xe08bfd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 16 instructions
- Body SHA256: `5c1f3aba2a8d4381a2beb32b65f8ae784f90e7ae96f33ca89580734ab1f73bde`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x28bfd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x28bfd.txt`

<!-- procedure-contracts: 0x28bfd -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11b5324, 0xe08c19, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 35 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x28bfd; no runtime behavior is claimed.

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
00e08bfd push ebp
00e08bfe mov ebp esp
00e08c00 test byte ptr [ebp + 8] 1
00e08c04 push esi
00e08c05 mov esi ecx
00e08c07 mov dword ptr [esi] 0x11b5324
00e08c0d je 0xe08c19
00e08c0f push 4
00e08c11 push esi
00e08c12 call 0xe52e8d
00e08c17 pop ecx
00e08c18 pop ecx
00e08c19 mov eax esi
00e08c1b pop esi
00e08c1c pop ebp
00e08c1d ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
