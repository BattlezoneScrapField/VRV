# FUN_00fdb63e (0x1fb63e)

- Ticket: T-333
- RVA: `0x1fb63e` / VA: `0xfdb63e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 205 bytes, decoded 205 bytes, 72 instructions
- Body SHA256: `f026482a4e0dc1d79b3db92a8d5fca0a21e3402e2f997f8fbde8a0b0bb3b7f15`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1fb63e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fb63e.txt`

<!-- procedure-contracts: 0x1fb63e -->

## Observed static contract
- Direct callees observed: 0x20448e (FUN_00fe448e)
- Direct callers observed (1 total): 0x1fdb8a (FUN_00fddb2c)
- Branch census: `{"calls_direct": 1, "calls_indirect": 7, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:26, mov:23, call:8, lea:7, pop:4, cmp:1, jl:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xfdb68b, 0x1185e00, 0xfdb698, 0x1185e00, 0xfe448e

## Supported behavioral claims
This body a 72-instruction body over 205 retained bytes with 1 observed direct callers. Mnemonic profile: push:26, mov:23, call:8, lea:7, pop:4, cmp:1, jl:1, jmp:1. Branch census: {"calls_direct": 1, "calls_indirect": 7, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x20448e (FUN_00fe448e). Direct callers (sample): 0x1fdb8a (FUN_00fddb2c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fb63e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 72 instructions)
```asm
00fdb63e push ebp
00fdb63f mov ebp esp
00fdb641 push ebx
00fdb642 push esi
00fdb643 mov esi dword ptr [ebp + 8]
00fdb646 push edi
00fdb647 mov edi ecx
00fdb649 mov ecx esi
00fdb64b push 0x1185e00
00fdb650 mov edx dword ptr [esi]
00fdb652 push 4
00fdb654 mov ebx dword ptr [edi + 0x4a0]
00fdb65a lea eax [edi + 0x4b4]
00fdb660 push eax
00fdb661 call dword ptr [edx + 0x88]
00fdb667 cmp dword ptr [esi + 4] 0x495
00fdb66e lea ecx [edi + 0x4b8]
00fdb674 jl 0xfdb68b
00fdb676 mov eax dword ptr [esi]
00fdb678 mov ebx 0x1185e00
00fdb67d push ebx
00fdb67e push 4
00fdb680 push ecx
00fdb681 mov ecx esi
00fdb683 call dword ptr [eax + 0x88]
00fdb689 jmp 0xfdb698
00fdb68b mov eax dword ptr [ebx + 0x738]
00fdb691 mov ebx 0x1185e00
00fdb696 mov dword ptr [ecx] eax
00fdb698 mov edx dword ptr [esi]
00fdb69a lea eax [edi + 0x4bc]
00fdb6a0 push ebx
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
