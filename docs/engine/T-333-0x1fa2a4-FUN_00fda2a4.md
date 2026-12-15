# FUN_00fda2a4 (0x1fa2a4)

- Ticket: T-333
- RVA: `0x1fa2a4` / VA: `0xfda2a4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 91 bytes, decoded 91 bytes, 37 instructions
- Body SHA256: `f27bd2c0ab203ef3d5ab720a17c0b8a125b96ce4a3d974eedbbb5d6562984d01`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1fa2a4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fa2a4.txt`

<!-- procedure-contracts: 0x1fa2a4 -->

## Observed static contract
- Direct callees observed: 0x20448e (FUN_00fe448e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 3, "returns": 1}`
- Mnemonic profile: push:14, mov:11, call:4, pop:4, lea:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xfe448e

## Supported behavioral claims
This body a 37-instruction body over 91 retained bytes with 0 observed direct callers. Mnemonic profile: push:14, mov:11, call:4, pop:4, lea:3, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 3, "returns": 1}. Resolved callees (sample): 0x20448e (FUN_00fe448e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fa2a4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00fda2a4 push ebp
00fda2a5 mov ebp esp
00fda2a7 push ebx
00fda2a8 push esi
00fda2a9 mov esi dword ptr [ebp + 8]
00fda2ac mov ebx 0x1185e00
00fda2b1 push edi
00fda2b2 mov edi ecx
00fda2b4 mov ecx esi
00fda2b6 push ebx
00fda2b7 mov edx dword ptr [esi]
00fda2b9 push 1
00fda2bb lea eax [edi + 0x4c9]
00fda2c1 push eax
00fda2c2 call dword ptr [edx + 0xa4]
00fda2c8 mov edx dword ptr [esi]
00fda2ca lea eax [edi + 0x4c8]
00fda2d0 push ebx
00fda2d1 push 1
00fda2d3 push eax
00fda2d4 mov ecx esi
00fda2d6 call dword ptr [edx + 0xa4]
00fda2dc mov edx dword ptr [esi]
00fda2de lea eax [edi + 0x4cc]
00fda2e4 push ebx
00fda2e5 push 4
00fda2e7 push eax
00fda2e8 mov ecx esi
00fda2ea call dword ptr [edx + 0x88]
00fda2f0 push esi
00fda2f1 mov ecx edi
00fda2f3 call 0xfe448e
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
