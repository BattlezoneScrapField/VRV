# FUN_00eaa6da (0xca6da)

- Ticket: T-337
- RVA: `0xca6da` / VA: `0xeaa6da`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 192 bytes, decoded 192 bytes, 77 instructions
- Body SHA256: `d80461c6723769e180bdda9a0201802b80372f52a5efa5467ecfddb765d67dd4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xca6da.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca6da.txt`

<!-- procedure-contracts: 0xca6da -->

## Observed static contract
- Direct callees observed: 0xe0d96 (FUN_00ec0d96)
- Direct callers observed (2 total): 0x1181e (FUN_00df17ee), 0xcbcc4 (FUN_00eabc7e)
- Branch census: `{"calls_direct": 1, "calls_indirect": 8, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:29, mov:21, call:9, lea:8, pop:4, and:2, cmp:1, jl:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xeaa785, 0x1185e00, 0x1185e00, 0xeaa78b, 0xec0d96

## Supported behavioral claims
This body a 77-instruction body over 192 retained bytes with 2 observed direct callers. Mnemonic profile: push:29, mov:21, call:9, lea:8, pop:4, and:2, cmp:1, jl:1. Branch census: {"calls_direct": 1, "calls_indirect": 8, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xe0d96 (FUN_00ec0d96). Direct callers (sample): 0x1181e (FUN_00df17ee), 0xcbcc4 (FUN_00eabc7e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca6da; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 77 instructions)
```asm
00eaa6da push ebp
00eaa6db mov ebp esp
00eaa6dd push ebx
00eaa6de push esi
00eaa6df mov esi dword ptr [ebp + 8]
00eaa6e2 mov ebx 0x1185e00
00eaa6e7 push edi
00eaa6e8 mov edi ecx
00eaa6ea mov ecx esi
00eaa6ec push ebx
00eaa6ed mov edx dword ptr [esi]
00eaa6ef push 1
00eaa6f1 lea eax [edi + 0x79]
00eaa6f4 push eax
00eaa6f5 call dword ptr [edx + 0xa4]
00eaa6fb mov edx dword ptr [esi]
00eaa6fd lea eax [edi + 0x60]
00eaa700 push ebx
00eaa701 push 4
00eaa703 push eax
00eaa704 mov ecx esi
00eaa706 call dword ptr [edx + 0x88]
00eaa70c mov edx dword ptr [esi]
00eaa70e lea eax [edi + 0x64]
00eaa711 push ebx
00eaa712 push 4
00eaa714 push eax
00eaa715 mov ecx esi
00eaa717 call dword ptr [edx + 0x88]
00eaa71d mov edx dword ptr [esi]
00eaa71f lea eax [edi + 0x68]
00eaa722 push ebx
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
