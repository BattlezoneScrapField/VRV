# FUN_00fbcbef (0x1dcbef)

- Ticket: T-337
- RVA: `0x1dcbef` / VA: `0xfbcbef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 28 instructions
- Body SHA256: `b0d31321a6b0e206ed6a89287e7251b8ad3ca213f86972280c38b36116bfa9bc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1dcbef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dcbef.txt`

<!-- procedure-contracts: 0x1dcbef -->

## Observed static contract
- Direct callees observed: 0x1daf48 (FUN_00fbaf48), 0x1daf8c (FUN_00fbaf8c), 0x1daf6a (FUN_00fbaf6a)
- Direct callers observed (5 total): 0x1c5247 (FUN_00fa4e00), 0x1c551e (FUN_00fa53b0), 0x1e011a (FUN_00fbfcc6), 0x1ec400 (FUN_00fcc15b), 0x1ed2c7 (FUN_00fcc91e)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:8, mov:6, call:3, pop:3, cmp:2, and:2, jl:1, ja:1, imul:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xfbcc3b, 0xfbcc3b, 0xfbaf48, 0xfbaf8c, 0xfbaf6a

## Supported behavioral claims
This body a 28-instruction body over 82 retained bytes with 5 observed direct callers. Mnemonic profile: push:8, mov:6, call:3, pop:3, cmp:2, and:2, jl:1, ja:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1daf48 (FUN_00fbaf48), 0x1daf8c (FUN_00fbaf8c), 0x1daf6a (FUN_00fbaf6a). Direct callers (sample): 0x1c5247 (FUN_00fa4e00), 0x1c551e (FUN_00fa53b0), 0x1e011a (FUN_00fbfcc6), 0x1ec400 (FUN_00fcc15b), 0x1ed2c7 (FUN_00fcc91e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dcbef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00fbcbef push ebp
00fbcbf0 mov ebp esp
00fbcbf2 cmp dword ptr [ebp + 0xc] 0
00fbcbf6 push ebx
00fbcbf7 push esi
00fbcbf8 mov esi dword ptr [ebp + 8]
00fbcbfb mov ebx ecx
00fbcbfd jl 0xfbcc3b
00fbcbff cmp esi 0xf
00fbcc02 ja 0xfbcc3b
00fbcc04 push esi
00fbcc05 call 0xfbaf48
00fbcc0a push dword ptr [ebp + 0xc]
00fbcc0d mov ecx ebx
00fbcc0f push esi
00fbcc10 call 0xfbaf8c
00fbcc15 push dword ptr [ebp + 0xc]
00fbcc18 mov ecx ebx
00fbcc1a push esi
00fbcc1b call 0xfbaf6a
00fbcc20 mov eax dword ptr [0x129aa54]
00fbcc25 imul ecx esi 0xf70
00fbcc2b and dword ptr [ecx + eax + 0x210] 0
00fbcc33 and dword ptr [ecx + eax + 0x214] 0
00fbcc3b pop esi
00fbcc3c pop ebx
00fbcc3d pop ebp
00fbcc3e ret 8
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
