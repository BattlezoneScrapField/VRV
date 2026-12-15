# FUN_00fd8cfd (0x1f8cfd)

- Ticket: T-333
- RVA: `0x1f8cfd` / VA: `0xfd8cfd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 96 bytes, decoded 96 bytes, 36 instructions
- Body SHA256: `e9b5b53fce8e0a99cdbf014f20f2d003bcde15867baad9e9fcda4e301ab4620a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1f8cfd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f8cfd.txt`

<!-- procedure-contracts: 0x1f8cfd -->

## Observed static contract
- Direct callees observed: 0x20448e (FUN_00fe448e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:12, push:11, pop:4, call:3, lea:2, cmp:1, jl:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xfd8d46, 0xfd8d4e, 0xfe448e

## Supported behavioral claims
This body a 36-instruction body over 96 retained bytes with 0 observed direct callers. Mnemonic profile: mov:12, push:11, pop:4, call:3, lea:2, cmp:1, jl:1, jmp:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x20448e (FUN_00fe448e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f8cfd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00fd8cfd push ebp
00fd8cfe mov ebp esp
00fd8d00 push ebx
00fd8d01 push esi
00fd8d02 mov esi dword ptr [ebp + 8]
00fd8d05 mov ebx 0x1185e00
00fd8d0a push edi
00fd8d0b mov edi ecx
00fd8d0d mov ecx esi
00fd8d0f push ebx
00fd8d10 mov edx dword ptr [esi]
00fd8d12 push 4
00fd8d14 lea eax [edi + 0x4b0]
00fd8d1a push eax
00fd8d1b call dword ptr [edx + 0x88]
00fd8d21 cmp dword ptr [esi + 4] 0x495
00fd8d28 lea ecx [edi + 0x4b4]
00fd8d2e mov eax dword ptr [edi + 0x4a0]
00fd8d34 jl 0xfd8d46
00fd8d36 mov eax dword ptr [esi]
00fd8d38 push ebx
00fd8d39 push 4
00fd8d3b push ecx
00fd8d3c mov ecx esi
00fd8d3e call dword ptr [eax + 0x88]
00fd8d44 jmp 0xfd8d4e
00fd8d46 mov eax dword ptr [eax + 0x734]
00fd8d4c mov dword ptr [ecx] eax
00fd8d4e push esi
00fd8d4f mov ecx edi
00fd8d51 call 0xfe448e
00fd8d56 pop edi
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
