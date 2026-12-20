# FUN_00ed6fac (0xf6fac)

- Ticket: T-636
- RVA: `0xf6fac` / VA: `0xed6fac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 148 bytes, decoded 148 bytes, 51 instructions
- Body SHA256: `29018924f15f9023148d300cb90dc6174904776dde7ae5f39a232972b559a3c3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-636-0xf6fac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf6fac.txt`

<!-- procedure-contracts: 0xf6fac -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xf6f94 (FUN_00ed6bf6)
- Branch census: `{"calls_indirect": 4, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:11, je:7, test:7, pop:5, call:4, cmp:3, push:3, jne:3, cmove:2, jmp:2, and:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xed703e, 0xed6fd0, 0xed703e, 0xed6ff7, 0xed703d, 0xed7013, 0xed703d

## Supported behavioral claims
A 51-instruction body over 148 retained bytes with 1 observed direct caller. Mnemonic profile: mov:11, je:7, test:7, pop:5, call:4, cmp:3, push:3, jne:3, cmove:2, jmp:2, and:1, xor:1. Branch census: {"calls_indirect": 4, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xf6f94 (FUN_00ed6bf6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf6fac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00ed6fac cmp dword ptr [0x123d730] 0
00ed6fb3 push esi
00ed6fb4 mov esi ecx
00ed6fb6 je 0xed703e
00ed6fbc mov eax dword ptr [esi + 0x2e8]
00ed6fc2 and eax 0x40
00ed6fc5 jne 0xed6fd0
00ed6fc7 test byte ptr [edx + 0x2e8] 0x40
00ed6fce je 0xed703e
00ed6fd0 test eax eax
00ed6fd2 push edi
00ed6fd3 mov edi edx
00ed6fd5 cmove edi esi
00ed6fd8 cmove esi edx
00ed6fdb mov ecx edi
00ed6fdd mov eax dword ptr [edi]
00ed6fdf call dword ptr [eax + 0xcc]
00ed6fe5 test al al
00ed6fe7 jne 0xed6ff7
00ed6fe9 mov eax dword ptr [edi]
00ed6feb mov ecx edi
00ed6fed call dword ptr [eax + 0xd4]
00ed6ff3 test al al
00ed6ff5 je 0xed703d
00ed6ff7 mov eax dword ptr [esi]
00ed6ff9 mov ecx esi
00ed6ffb call dword ptr [eax + 0xcc]
00ed7001 test al al
00ed7003 jne 0xed7013
00ed7005 mov eax dword ptr [esi]
00ed7007 mov ecx esi
00ed7009 call dword ptr [eax + 0xd4]
```

## Acceptance
The per-RVA result in [acceptance-t636.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t636.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-636` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
