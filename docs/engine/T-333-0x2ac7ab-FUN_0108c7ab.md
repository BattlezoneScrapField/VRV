# FUN_0108c7ab (0x2ac7ab)

- Ticket: T-333
- RVA: `0x2ac7ab` / VA: `0x108c7ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 113 bytes, decoded 113 bytes, 44 instructions
- Body SHA256: `92c985f3bfd49000ec649b91094f2a649973c2803c6c64e0d818119cff39a595`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2ac7ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ac7ab.txt`

<!-- procedure-contracts: 0x2ac7ab -->

## Observed static contract
- Direct callees observed: 0x2b0cf1 (FUN_01090cf1), 0x72e8d (FUN_00e52e8d), 0x4a7d7 (FUN_00e2a7d7)
- Direct callers observed (1 total): 0x2ac890 (FUN_0108c870)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:11, push:10, pop:6, call:3, xor:2, cmp:2, lea:1, jbe:1, test:1, je:1, and:1, or:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x112ba07, 0x123c034, 0x108c805, 0x108c7ff, 0x1090cf1, 0xe52e8d, 0x108c7d9, 0xe2a7d7

## Supported behavioral claims
This body a 44-instruction body over 113 retained bytes with 1 observed direct callers. Mnemonic profile: mov:11, push:10, pop:6, call:3, xor:2, cmp:2, lea:1, jbe:1. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x2b0cf1 (FUN_01090cf1), 0x72e8d (FUN_00e52e8d), 0x4a7d7 (FUN_00e2a7d7). Direct callers (sample): 0x2ac890 (FUN_0108c870). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ac7ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
0108c7ab push ebp
0108c7ac mov ebp esp
0108c7ae push -1
0108c7b0 push 0x112ba07
0108c7b5 mov eax dword ptr fs:[0]
0108c7bb push eax
0108c7bc push ebx
0108c7bd push esi
0108c7be push edi
0108c7bf mov eax dword ptr [0x123c034]
0108c7c4 xor eax ebp
0108c7c6 push eax
0108c7c7 lea eax [ebp - 0xc]
0108c7ca mov dword ptr fs:[0] eax
0108c7d0 mov edi ecx
0108c7d2 xor esi esi
0108c7d4 cmp dword ptr [edi + 4] esi
0108c7d7 jbe 0x108c805
0108c7d9 mov eax dword ptr [edi]
0108c7db mov ebx dword ptr [eax + esi*8 + 4]
0108c7df test ebx ebx
0108c7e1 je 0x108c7ff
0108c7e3 and dword ptr [ebp - 4] 0
0108c7e7 mov ecx ebx
0108c7e9 call 0x1090cf1
0108c7ee or dword ptr [ebp - 4] 0xffffffff
0108c7f2 push 0x804
0108c7f7 push ebx
0108c7f8 call 0xe52e8d
0108c7fd pop ecx
0108c7fe pop ecx
0108c7ff inc esi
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
