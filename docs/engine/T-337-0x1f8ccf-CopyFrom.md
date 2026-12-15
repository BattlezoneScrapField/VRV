# CopyFrom (0x1f8ccf)

- Ticket: T-337
- RVA: `0x1f8ccf` / VA: `0xfd8ccf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 16 instructions
- Body SHA256: `7dbb0fa6adfa3b6b7e20cc7a99ae578326b8d8a9c3895227a629b854e12c2747`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1f8ccf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f8ccf.txt`

<!-- procedure-contracts: 0x1f8ccf -->

## Observed static contract
- Direct callees observed: 0x2046b8 (FUN_00fe46b8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:4, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfe46b8

## Supported behavioral claims
This body a 16-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:4, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2046b8 (FUN_00fe46b8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f8ccf; no runtime behavior is claimed.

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
00fd8ccf push ebp
00fd8cd0 mov ebp esp
00fd8cd2 push esi
00fd8cd3 mov esi dword ptr [ebp + 8]
00fd8cd6 push edi
00fd8cd7 push esi
00fd8cd8 mov edi ecx
00fd8cda call 0xfe46b8
00fd8cdf mov eax dword ptr [esi + 0x4b0]
00fd8ce5 mov dword ptr [edi + 0x4b0] eax
00fd8ceb mov eax dword ptr [esi + 0x4b4]
00fd8cf1 mov dword ptr [edi + 0x4b4] eax
00fd8cf7 pop edi
00fd8cf8 pop esi
00fd8cf9 pop ebp
00fd8cfa ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
