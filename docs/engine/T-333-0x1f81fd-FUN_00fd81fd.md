# FUN_00fd81fd (0x1f81fd)

- Ticket: T-333
- RVA: `0x1f81fd` / VA: `0xfd81fd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 20 instructions
- Body SHA256: `31c205b280cb42b39049b7116502b55a65a83aab8a71427cf5fbbd22b3bd980b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1f81fd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f81fd.txt`

<!-- procedure-contracts: 0x1f81fd -->

## Observed static contract
- Direct callees observed: 0x20448e (FUN_00fe448e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xfe448e

## Supported behavioral claims
This body a 20-instruction body over 48 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x20448e (FUN_00fe448e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f81fd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00fd81fd push ebp
00fd81fe mov ebp esp
00fd8200 push esi
00fd8201 mov esi dword ptr [ebp + 8]
00fd8204 push edi
00fd8205 mov edi ecx
00fd8207 mov ecx esi
00fd8209 push 0x1185e00
00fd820e mov edx dword ptr [esi]
00fd8210 push 1
00fd8212 lea eax [edi + 0x4b0]
00fd8218 push eax
00fd8219 call dword ptr [edx + 0xa4]
00fd821f push esi
00fd8220 mov ecx edi
00fd8222 call 0xfe448e
00fd8227 pop edi
00fd8228 pop esi
00fd8229 pop ebp
00fd822a ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
