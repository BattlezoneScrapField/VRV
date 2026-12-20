# FUN_00fbc4c2 (0x1dc4c2)

- Ticket: T-607
- RVA: `0x1dc4c2` / VA: `0xfbc4c2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 161 bytes, decoded 161 bytes, 53 instructions
- Body SHA256: `a214daa41fbc9210fd5b4d470c69392dc1d8ce5b62855edeab87b880474d6a64`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dc4c2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dc4c2.txt`

<!-- procedure-contracts: 0x1dc4c2 -->

## Observed static contract
- Direct callees observed: 0x207695 (FUN_00fe7695), 0x21f3e7 (FUN_00fff3e7), 0x1df192 (FUN_00fbf192), 0x1d32ae (FUN_00fb32ae), 0x1daf8c (FUN_00fbaf8c), 0x1daf6a (FUN_00fbaf6a), 0x1da6b8 (FUN_00fba6b8)
- Direct callers observed (1 total): 0x1d4fb4 (FUN_00fb4f8c)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:18, mov:13, call:7, pop:4, xor:2, inc:1, lea:1, add:1, and:1, cmp:1, jl:1, test:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d9f4, 0xfe7695, 0xfff3e7, 0x123d9f4, 0xfbf192, 0x123da00, 0x11b20a4, 0xfb32ae

## Supported behavioral claims
A 53-instruction body over 161 retained bytes with 1 observed direct caller. Mnemonic profile: push:18, mov:13, call:7, pop:4, xor:2, inc:1, lea:1, add:1, and:1, cmp:1, jl:1, test:1. Branch census: {"calls_direct": 7, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x207695 (FUN_00fe7695), 0x21f3e7 (FUN_00fff3e7), 0x1df192 (FUN_00fbf192), 0x1d32ae (FUN_00fb32ae), 0x1daf8c (FUN_00fbaf8c), 0x1daf6a (FUN_00fbaf6a). Direct callers (sample): 0x1d4fb4 (FUN_00fb4f8c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dc4c2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 53 instructions)
```asm
00fbc4c2 push ebx
00fbc4c3 xor ebx ebx
00fbc4c5 push esi
00fbc4c6 push edi
00fbc4c7 inc ebx
00fbc4c8 mov edi ecx
00fbc4ca mov dword ptr [0x123d9f4] ebx
00fbc4d0 call 0xfe7695
00fbc4d5 push 0xa5a5a5a5
00fbc4da push ecx
00fbc4db mov esi eax
00fbc4dd call 0xfff3e7
00fbc4e2 pop ecx
00fbc4e3 mov ecx dword ptr [0x123d9f4]
00fbc4e9 xor dl dl
00fbc4eb push eax
00fbc4ec lea eax [esi + 0x18]
00fbc4ef push eax
00fbc4f0 push ebx
00fbc4f1 call 0xfbf192
00fbc4f6 mov ecx dword ptr [0x129aa54]
00fbc4fc add esp 0x10
00fbc4ff and dword ptr [0x123da00] 0
00fbc506 mov dword ptr [0x129aa58] ebx
00fbc50c push 0x186
00fbc511 push 0x11b20a4
00fbc516 push 5
00fbc518 call 0xfb32ae
00fbc51d mov eax dword ptr [0x12a8e18]
00fbc522 mov ecx edi
00fbc524 mov esi dword ptr [0x123da00]
00fbc52a push dword ptr [eax + 0x60]
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
