# FUN_00e0c8bb (0x2c8bb)

- Ticket: T-338
- RVA: `0x2c8bb` / VA: `0xe0c8bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 37 instructions
- Body SHA256: `89a90359b03309a0e4b116c3b97cf4500b160d7c35bbb84d0e9afb67d3641a49`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x2c8bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2c8bb.txt`

<!-- procedure-contracts: 0x2c8bb -->

## Observed static contract
- Direct callees observed: 0x2d6d8 (FUN_00e0d6d8)
- Direct callers observed (1 total): 0x2c818 (FUN_00e0c7e1)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:4, inc:4, jne:4, cmp:3, pop:3, sub:2, call:1, test:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe0c8fe, 0xe0c8fe, 0xe0c8fe, 0xe0d6d8, 0xe0c90b, 0xe0c908

## Supported behavioral claims
This body a 37-instruction body over 86 retained bytes with 1 observed direct callers. Mnemonic profile: mov:13, push:4, inc:4, jne:4, cmp:3, pop:3, sub:2, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2d6d8 (FUN_00e0d6d8). Direct callers (sample): 0x2c818 (FUN_00e0c7e1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2c8bb; no runtime behavior is claimed.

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
00e0c8bb push ebp
00e0c8bc mov ebp esp
00e0c8be push esi
00e0c8bf mov esi dword ptr [ebp + 8]
00e0c8c2 push edi
00e0c8c3 mov edi ecx
00e0c8c5 mov eax dword ptr [esi]
00e0c8c7 inc eax
00e0c8c8 mov dword ptr [esi] eax
00e0c8ca cmp byte ptr [eax] 0x72
00e0c8cd jne 0xe0c8fe
00e0c8cf inc eax
00e0c8d0 mov dword ptr [esi] eax
00e0c8d2 cmp byte ptr [eax] 0x75
00e0c8d5 jne 0xe0c8fe
00e0c8d7 inc eax
00e0c8d8 mov dword ptr [esi] eax
00e0c8da cmp byte ptr [eax] 0x65
00e0c8dd jne 0xe0c8fe
00e0c8df mov ecx dword ptr [ebp + 0xc]
00e0c8e2 inc eax
00e0c8e3 push 1
00e0c8e5 mov dword ptr [esi] eax
00e0c8e7 call 0xe0d6d8
00e0c8ec test al al
00e0c8ee jne 0xe0c90b
00e0c8f0 mov eax dword ptr [esi]
00e0c8f2 sub eax dword ptr [esi + 4]
00e0c8f5 mov dword ptr [edi + 0x18] 0x10
00e0c8fc jmp 0xe0c908
00e0c8fe sub eax dword ptr [esi + 4]
00e0c901 mov dword ptr [edi + 0x18] 3
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
