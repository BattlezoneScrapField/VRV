# FUN_00fda2ff (0x1fa2ff)

- Ticket: T-333
- RVA: `0x1fa2ff` / VA: `0xfda2ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 34 instructions
- Body SHA256: `0c8f99852907665a7b16f5d0bb403a33adf42df14ad148ddf5809c4b60603427`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1fa2ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fa2ff.txt`

<!-- procedure-contracts: 0x1fa2ff -->

## Observed static contract
- Direct callees observed: 0x2043c8 (FUN_00fe43c8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 3, "returns": 1}`
- Mnemonic profile: push:13, mov:10, call:4, lea:3, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11a40c0, 0x11b82cc, 0x11b82d4, 0xfe43c8

## Supported behavioral claims
This body a 34-instruction body over 87 retained bytes with 0 observed direct callers. Mnemonic profile: push:13, mov:10, call:4, lea:3, pop:3, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 3, "returns": 1}. Resolved callees (sample): 0x2043c8 (FUN_00fe43c8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fa2ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00fda2ff push ebp
00fda300 mov ebp esp
00fda302 push esi
00fda303 mov esi dword ptr [ebp + 8]
00fda306 push edi
00fda307 mov edi ecx
00fda309 mov ecx esi
00fda30b push 0x11a40c0
00fda310 mov edx dword ptr [esi]
00fda312 push 1
00fda314 lea eax [edi + 0x4c9]
00fda31a push eax
00fda31b call dword ptr [edx + 0x4c]
00fda31e mov edx dword ptr [esi]
00fda320 lea eax [edi + 0x4c8]
00fda326 push 0x11b82cc
00fda32b push 1
00fda32d push eax
00fda32e mov ecx esi
00fda330 call dword ptr [edx + 0x4c]
00fda333 mov edx dword ptr [esi]
00fda335 lea eax [edi + 0x4cc]
00fda33b push 0x11b82d4
00fda340 push 4
00fda342 push eax
00fda343 mov ecx esi
00fda345 call dword ptr [edx + 0x30]
00fda348 push esi
00fda349 mov ecx edi
00fda34b call 0xfe43c8
00fda350 pop edi
00fda351 pop esi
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
