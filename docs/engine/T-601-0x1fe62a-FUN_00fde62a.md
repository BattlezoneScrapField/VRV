# FUN_00fde62a (0x1fe62a)

- Ticket: T-601
- RVA: `0x1fe62a` / VA: `0xfde62a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 15 instructions
- Body SHA256: `deec3bbc343ef751f3797fc49f06cc92bc68cf8238ef34b699c85ef4886f26c7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-601-0x1fe62a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fe62a.txt`

<!-- procedure-contracts: 0x1fe62a -->

## Observed static contract
- Direct callees observed: 0x201898 (FUN_00fe1898)
- Direct callers observed (1 total): 0x57f3 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:5, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b8f80, 0xfe1898, 0x11b8f90

## Supported behavioral claims
A 15-instruction body over 45 retained bytes with 1 observed direct caller. Mnemonic profile: push:6, mov:5, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x201898 (FUN_00fe1898). Direct callers (sample): 0x57f3 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fe62a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fde62a push ebp
00fde62b mov ebp esp
00fde62d push ecx
00fde62e push esi
00fde62f push ecx
00fde630 push 0x11b8f80
00fde635 mov esi 0x16b5950
00fde63a push 0x52444d50
00fde63f mov ecx esi
00fde641 call 0xfe1898
00fde646 mov eax esi
00fde648 mov dword ptr [0x16b5950] 0x11b8f90
00fde652 pop esi
00fde653 leave
00fde654 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t601.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t601.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-601` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
