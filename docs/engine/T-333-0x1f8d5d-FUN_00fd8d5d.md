# FUN_00fd8d5d (0x1f8d5d)

- Ticket: T-333
- RVA: `0x1f8d5d` / VA: `0xfd8d5d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 27 instructions
- Body SHA256: `e74037a303fafddbdb588b826351b768569bbfeb2f964d68e20921c7b00cfc72`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1f8d5d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f8d5d.txt`

<!-- procedure-contracts: 0x1f8d5d -->

## Observed static contract
- Direct callees observed: 0x2043c8 (FUN_00fe43c8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11b7348, 0x11b7354, 0xfe43c8

## Supported behavioral claims
This body a 27-instruction body over 66 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x2043c8 (FUN_00fe43c8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f8d5d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00fd8d5d push ebp
00fd8d5e mov ebp esp
00fd8d60 push esi
00fd8d61 mov esi dword ptr [ebp + 8]
00fd8d64 push edi
00fd8d65 mov edi ecx
00fd8d67 mov ecx esi
00fd8d69 push 0x11b7348
00fd8d6e mov edx dword ptr [esi]
00fd8d70 push 4
00fd8d72 lea eax [edi + 0x4b0]
00fd8d78 push eax
00fd8d79 call dword ptr [edx + 0x30]
00fd8d7c mov edx dword ptr [esi]
00fd8d7e lea eax [edi + 0x4b4]
00fd8d84 push 0x11b7354
00fd8d89 push 4
00fd8d8b push eax
00fd8d8c mov ecx esi
00fd8d8e call dword ptr [edx + 0x30]
00fd8d91 push esi
00fd8d92 mov ecx edi
00fd8d94 call 0xfe43c8
00fd8d99 pop edi
00fd8d9a pop esi
00fd8d9b pop ebp
00fd8d9c ret 4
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
