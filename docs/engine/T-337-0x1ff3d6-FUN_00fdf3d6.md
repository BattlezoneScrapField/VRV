# FUN_00fdf3d6 (0x1ff3d6)

- Ticket: T-337
- RVA: `0x1ff3d6` / VA: `0xfdf3d6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 108 bytes, decoded 108 bytes, 41 instructions
- Body SHA256: `01668b850c2ddc7a3632915989db8c6dd6c1d663dd9a1db08ae5f281cb9ee995`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1ff3d6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ff3d6.txt`

<!-- procedure-contracts: 0x1ff3d6 -->

## Observed static contract
- Direct callees observed: 0x2043c8 (FUN_00fe43c8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 4, "returns": 1}`
- Mnemonic profile: push:16, mov:12, call:5, lea:4, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11b7348, 0x11b7354, 0x11b7538, 0x11b84cc, 0xfe43c8

## Supported behavioral claims
This body a 41-instruction body over 108 retained bytes with 0 observed direct callers. Mnemonic profile: push:16, mov:12, call:5, lea:4, pop:3, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 4, "returns": 1}. Resolved callees (sample): 0x2043c8 (FUN_00fe43c8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ff3d6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00fdf3d6 push ebp
00fdf3d7 mov ebp esp
00fdf3d9 push esi
00fdf3da mov esi dword ptr [ebp + 8]
00fdf3dd push edi
00fdf3de mov edi ecx
00fdf3e0 mov ecx esi
00fdf3e2 push 0x11b7348
00fdf3e7 mov edx dword ptr [esi]
00fdf3e9 push 4
00fdf3eb lea eax [edi + 0x4b4]
00fdf3f1 push eax
00fdf3f2 call dword ptr [edx + 0x30]
00fdf3f5 mov edx dword ptr [esi]
00fdf3f7 lea eax [edi + 0x4b8]
00fdf3fd push 0x11b7354
00fdf402 push 4
00fdf404 push eax
00fdf405 mov ecx esi
00fdf407 call dword ptr [edx + 0x30]
00fdf40a mov edx dword ptr [esi]
00fdf40c lea eax [edi + 0x4bc]
00fdf412 push 0x11b7538
00fdf417 push 4
00fdf419 push eax
00fdf41a mov ecx esi
00fdf41c call dword ptr [edx + 0x3c]
00fdf41f mov edx dword ptr [esi]
00fdf421 lea eax [edi + 0x4c0]
00fdf427 push 0x11b84cc
00fdf42c push 4
00fdf42e push eax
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
