# FUN_00eaa7c5 (0xca7c5)

- Ticket: T-335
- RVA: `0xca7c5` / VA: `0xeaa7c5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 167 bytes, decoded 167 bytes, 73 instructions
- Body SHA256: `fa2a7b8f7971cd7ce7da51932458873b690194a442707af597d4ded9a4bfabee`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xca7c5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca7c5.txt`

<!-- procedure-contracts: 0xca7c5 -->

## Observed static contract
- Direct callees observed: 0xe100b (FUN_00ec100b)
- Direct callers observed (2 total): 0x117e3 (FUN_00df17c4), 0xcbd16 (FUN_00eabcd0)
- Branch census: `{"calls_direct": 1, "calls_indirect": 8, "returns": 1}`
- Mnemonic profile: push:30, mov:20, call:9, lea:8, pop:5, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x118ad58, 0x118a0d8, 0x118ad64, 0x118ad70, 0x118ad7c, 0x118ad84, 0x118ad90, 0x118ada0

## Supported behavioral claims
This body a 73-instruction body over 167 retained bytes with 2 observed direct callers. Mnemonic profile: push:30, mov:20, call:9, lea:8, pop:5, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 8, "returns": 1}. Resolved callees (sample): 0xe100b (FUN_00ec100b). Direct callers (sample): 0x117e3 (FUN_00df17c4), 0xcbd16 (FUN_00eabcd0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca7c5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 73 instructions)
```asm
00eaa7c5 push ebp
00eaa7c6 mov ebp esp
00eaa7c8 push ebx
00eaa7c9 push esi
00eaa7ca mov esi dword ptr [ebp + 8]
00eaa7cd push edi
00eaa7ce mov edi ecx
00eaa7d0 mov ecx esi
00eaa7d2 push 0x118ad58
00eaa7d7 mov edx dword ptr [esi]
00eaa7d9 push 1
00eaa7db lea eax [edi + 0x79]
00eaa7de push eax
00eaa7df call dword ptr [edx + 0x4c]
00eaa7e2 mov edx dword ptr [esi]
00eaa7e4 lea eax [edi + 0x60]
00eaa7e7 push 0x118a0d8
00eaa7ec push 4
00eaa7ee pop ebx
00eaa7ef push ebx
00eaa7f0 push eax
00eaa7f1 mov ecx esi
00eaa7f3 call dword ptr [edx + 0x30]
00eaa7f6 mov edx dword ptr [esi]
00eaa7f8 lea eax [edi + 0x64]
00eaa7fb push 0x118ad64
00eaa800 push ebx
00eaa801 push eax
00eaa802 mov ecx esi
00eaa804 call dword ptr [edx + 0x30]
00eaa807 mov edx dword ptr [esi]
00eaa809 lea eax [edi + 0x68]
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
