# FUN_00fb0ed6 (0x1d0ed6)

- Ticket: T-606
- RVA: `0x1d0ed6` / VA: `0xfb0ed6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 347 bytes, decoded 347 bytes, 82 instructions
- Body SHA256: `bdeb6534b7950c03c3e83afdd67db1a0ff24d80449831ef53839afb9fd50f75f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1d0ed6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d0ed6.txt`

<!-- procedure-contracts: 0x1d0ed6 -->

## Observed static contract
- Direct callees observed: 0x1dd3ea (FUN_00fbd3ea), 0x1dd416 (FUN_00fbd416), 0x1d29ed (FUN_00fb29ed), 0x1cf8e3 (FUN_00faf8e3), 0x1eabcd (FUN_00fcabcd), 0x7458d (memset), 0x32d6a8 (FUN_0110d6a8), 0x725d6 (FUN_00e525d6)
- Direct callers observed (1 total): 0x1d0b4c (FUN_00fb096a)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 11, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:23, push:13, call:9, pop:7, cmp:6, test:5, je:5, js:2, jl:2, add:2, jne:2, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123da00, 0xfb0f05, 0xfbd3ea, 0xfbd416, 0xfb0f07, 0xfb0f17, 0xfb102d, 0x123d9fc

## Supported behavioral claims
A 82-instruction body over 347 retained bytes with 1 observed direct caller. Mnemonic profile: mov:23, push:13, call:9, pop:7, cmp:6, test:5, je:5, js:2, jl:2, add:2, jne:2, xor:1. Branch census: {"calls_direct": 9, "jumps_conditional": 11, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1dd3ea (FUN_00fbd3ea), 0x1dd416 (FUN_00fbd416), 0x1d29ed (FUN_00fb29ed), 0x1cf8e3 (FUN_00faf8e3), 0x1eabcd (FUN_00fcabcd), 0x7458d (memset). Direct callers (sample): 0x1d0b4c (FUN_00fb096a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d0ed6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 82 instructions)
```asm
00fb0ed6 push ebx
00fb0ed7 push esi
00fb0ed8 push edi
00fb0ed9 mov edi dword ptr [0x123da00]
00fb0edf xor ebx ebx
00fb0ee1 test edi edi
00fb0ee3 js 0xfb0f05
00fb0ee5 mov ecx dword ptr [0x12a1a50]
00fb0eeb push edi
00fb0eec call 0xfbd3ea
00fb0ef1 push edi
00fb0ef2 mov esi eax
00fb0ef4 call 0xfbd416
00fb0ef9 sub esi eax
00fb0efb mov al bl
00fb0efd cmp esi 0x200
00fb0f03 jl 0xfb0f07
00fb0f05 mov al 1
00fb0f07 cmp byte ptr [0x129aa0d] bl
00fb0f0d je 0xfb0f17
00fb0f0f test al al
00fb0f11 je 0xfb102d
00fb0f17 cmp dword ptr [0x123d9fc] ebx
00fb0f1d jl 0xfb0f27
00fb0f1f test al al
00fb0f21 je 0xfb102d
00fb0f27 mov ecx dword ptr [0xb65cd74]
00fb0f2d call 0xfb29ed
00fb0f32 call 0xfaf8e3
00fb0f37 cmp dword ptr [0x12a219c] 1
00fb0f3e je 0xfb102d
00fb0f44 call 0xfcabcd
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
