# FUN_00fdaac2 (0x1faac2)

- Ticket: T-333
- RVA: `0x1faac2` / VA: `0xfdaac2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 124 bytes, decoded 124 bytes, 42 instructions
- Body SHA256: `48c59d7a1264e051b06b52e60d48c30edccb433378fcd6b4bf931e2fccadc4ac`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1faac2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1faac2.txt`

<!-- procedure-contracts: 0x1faac2 -->

## Observed static contract
- Direct callees observed: 0x22f302 (FUN_0100f302), 0x7366c (`eh_vector_destructor_iterator'), 0x2041c2 (FUN_00fe41c2)
- Direct callers observed (1 total): 0x300dd (FUN_00e100d7)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:12, mov:10, pop:4, lea:3, call:3, xor:2, cmp:2, jle:1, inc:1, add:1, jl:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11258bc, 0x123c034, 0x11b82e4, 0xfdab12, 0x100f302, 0xfdaaff, 0x100f2ce, 0xe5366c

## Supported behavioral claims
This body a 42-instruction body over 124 retained bytes with 1 observed direct callers. Mnemonic profile: push:12, mov:10, pop:4, lea:3, call:3, xor:2, cmp:2, jle:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x22f302 (FUN_0100f302), 0x7366c (`eh_vector_destructor_iterator'), 0x2041c2 (FUN_00fe41c2). Direct callers (sample): 0x300dd (FUN_00e100d7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1faac2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00fdaac2 push ebp
00fdaac3 mov ebp esp
00fdaac5 push -1
00fdaac7 push 0x11258bc
00fdaacc mov eax dword ptr fs:[0]
00fdaad2 push eax
00fdaad3 push ebx
00fdaad4 push esi
00fdaad5 push edi
00fdaad6 mov eax dword ptr [0x123c034]
00fdaadb xor eax ebp
00fdaadd push eax
00fdaade lea eax [ebp - 0xc]
00fdaae1 mov dword ptr fs:[0] eax
00fdaae7 mov esi ecx
00fdaae9 xor edi edi
00fdaaeb mov dword ptr [esi] 0x11b82e4
00fdaaf1 cmp dword ptr [esi + 0x4b0] edi
00fdaaf7 jle 0xfdab12
00fdaaf9 lea ebx [esi + 0x4bc]
00fdaaff mov ecx ebx
00fdab01 call 0x100f302
00fdab06 inc edi
00fdab07 add ebx 4
00fdab0a cmp edi dword ptr [esi + 0x4b0]
00fdab10 jl 0xfdaaff
00fdab12 push 0x100f2ce
00fdab17 push 2
00fdab19 push 4
00fdab1b lea eax [esi + 0x4bc]
00fdab21 push eax
00fdab22 call 0xe5366c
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
