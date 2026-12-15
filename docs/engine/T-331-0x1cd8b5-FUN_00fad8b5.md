# FUN_00fad8b5 (0x1cd8b5)

- Ticket: T-331
- RVA: `0x1cd8b5` / VA: `0xfad8b5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 529 bytes, decoded 529 bytes, 156 instructions
- Body SHA256: `02468d850664a5fd1cb92fe3ae49fc0295f8a10f1c5459fc98fe823890d4d9b1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x1cd8b5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cd8b5.txt`

<!-- procedure-contracts: 0x1cd8b5 -->

## Observed static contract
- Direct callees observed: 0x2208e5 (FUN_010008e5), 0x2208e5 (FUN_010008e5), 0x33344a (FUN_0111344a), 0x1d7eff (FUN_00fb7eff), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8)
- Direct callers observed (3 total): 0x1c6fb3 (FUN_00fa6de0), 0x1c7a66 (unnamed), 0x1ce127 (FUN_00fae0c3)
- Branch census: `{"calls_direct": 19, "jumps_conditional": 14, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:35, push:23, call:19, pop:16, cmp:14, xor:5, inc:5, jl:5, jne:4, add:4, jbe:3, je:2
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfadac1, 0x123d9e6, 0x1247a90, 0x1247a48, 0x1247a4c, 0xfad97e, 0xfad929, 0xfad929

## Supported behavioral claims
This body a 156-instruction body over 529 retained bytes with 3 observed direct callers. Mnemonic profile: mov:35, push:23, call:19, pop:16, cmp:14, xor:5, inc:5, jl:5. Branch census: {"calls_direct": 19, "jumps_conditional": 14, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x2208e5 (FUN_010008e5), 0x2208e5 (FUN_010008e5), 0x33344a (FUN_0111344a), 0x1d7eff (FUN_00fb7eff), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225). Direct callers (sample): 0x1c6fb3 (FUN_00fa6de0), 0x1c7a66 (unnamed), 0x1ce127 (FUN_00fae0c3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cd8b5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 156 instructions)
```asm
00fad8b5 push ebp
00fad8b6 mov ebp esp
00fad8b8 push ecx
00fad8b9 cmp byte ptr [0x12a229a] 0
00fad8c0 push ebx
00fad8c1 push esi
00fad8c2 push edi
00fad8c3 jne 0xfadac1
00fad8c9 cmp byte ptr [0x123d9e6] 0
00fad8d0 mov esi 0x1247a90
00fad8d5 mov eax dword ptr [0x1247a48]
00fad8da mov edi 0x14b82a0
00fad8df push 0x10
00fad8e1 pop ecx
00fad8e2 mov dword ptr [0x14b8294] eax
00fad8e7 mov eax dword ptr [0x1247a4c]
00fad8ec rep movsd dword ptr es:[edi] dword ptr [esi]
00fad8ee mov dword ptr [0x14b8298] eax
00fad8f3 je 0xfad97e
00fad8f9 push 0x10
00fad8fb or ecx 0xffffffff
00fad8fe xor eax eax
00fad900 pop edi
00fad901 cmp byte ptr [eax*4 + 0x14b82a2] 0
00fad909 jbe 0xfad929
00fad90b cmp byte ptr [eax*4 + 0x14b82a1] 0
00fad913 jbe 0xfad929
00fad915 cmp byte ptr [eax*4 + 0x14b82a0] 0
00fad91d jbe 0xfad929
00fad91f cmp edi eax
00fad921 cmovg edi eax
00fad924 cmp ecx eax
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
