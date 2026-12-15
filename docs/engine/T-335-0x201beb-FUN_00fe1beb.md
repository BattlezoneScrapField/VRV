# FUN_00fe1beb (0x201beb)

- Ticket: T-335
- RVA: `0x201beb` / VA: `0xfe1beb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 129 bytes, decoded 129 bytes, 52 instructions
- Body SHA256: `07a37e993294ee5d5cd6a456301c8d2d9a041812ca721549967c4e95205f81e2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x201beb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x201beb.txt`

<!-- procedure-contracts: 0x201beb -->

## Observed static contract
- Direct callees observed: 0x2043c8 (FUN_00fe43c8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 5, "returns": 1}`
- Mnemonic profile: push:21, mov:14, call:6, pop:5, lea:5, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11b7348, 0x11b7354, 0x11b7538, 0x11b9be8, 0x11b9bf8, 0xfe43c8

## Supported behavioral claims
This body a 52-instruction body over 129 retained bytes with 0 observed direct callers. Mnemonic profile: push:21, mov:14, call:6, pop:5, lea:5, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 5, "returns": 1}. Resolved callees (sample): 0x2043c8 (FUN_00fe43c8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x201beb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00fe1beb push ebp
00fe1bec mov ebp esp
00fe1bee push ebx
00fe1bef push esi
00fe1bf0 mov esi dword ptr [ebp + 8]
00fe1bf3 push edi
00fe1bf4 push 0x11b7348
00fe1bf9 mov edi ecx
00fe1bfb mov ecx esi
00fe1bfd mov edx dword ptr [esi]
00fe1bff push 4
00fe1c01 pop ebx
00fe1c02 push ebx
00fe1c03 lea eax [edi + 0x4b8]
00fe1c09 push eax
00fe1c0a call dword ptr [edx + 0x30]
00fe1c0d mov edx dword ptr [esi]
00fe1c0f lea eax [edi + 0x4bc]
00fe1c15 push 0x11b7354
00fe1c1a push ebx
00fe1c1b push eax
00fe1c1c mov ecx esi
00fe1c1e call dword ptr [edx + 0x30]
00fe1c21 mov edx dword ptr [esi]
00fe1c23 lea eax [edi + 0x4c0]
00fe1c29 push 0x11b7538
00fe1c2e push ebx
00fe1c2f push eax
00fe1c30 mov ecx esi
00fe1c32 call dword ptr [edx + 0x3c]
00fe1c35 mov edx dword ptr [esi]
00fe1c37 lea eax [edi + 0x4c4]
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
