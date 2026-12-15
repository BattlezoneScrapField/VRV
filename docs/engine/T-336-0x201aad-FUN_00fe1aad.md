# FUN_00fe1aad (0x201aad)

- Ticket: T-336
- RVA: `0x201aad` / VA: `0xfe1aad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 20 instructions
- Body SHA256: `3fa989c8ceab9b863b15448304e16439d591c0b9b4ec12d2298d145ac1fd5813`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x201aad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x201aad.txt`

<!-- procedure-contracts: 0x201aad -->

## Observed static contract
- Direct callees observed: 0x204640 (FUN_00fe4640)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xfe4640

## Supported behavioral claims
This body a 20-instruction body over 48 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x204640 (FUN_00fe4640). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x201aad; no runtime behavior is claimed.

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
00fe1aad push ebp
00fe1aae mov ebp esp
00fe1ab0 push esi
00fe1ab1 mov esi dword ptr [ebp + 8]
00fe1ab4 push edi
00fe1ab5 mov edi ecx
00fe1ab7 mov ecx esi
00fe1ab9 push 0x1185e00
00fe1abe mov edx dword ptr [esi]
00fe1ac0 push 4
00fe1ac2 lea eax [edi + 0x4b0]
00fe1ac8 push eax
00fe1ac9 call dword ptr [edx + 0xb4]
00fe1acf push esi
00fe1ad0 mov ecx edi
00fe1ad2 call 0xfe4640
00fe1ad7 pop edi
00fe1ad8 pop esi
00fe1ad9 pop ebp
00fe1ada ret 4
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
