# FUN_00eaf9e9 (0xcf9e9)

- Ticket: T-332
- RVA: `0xcf9e9` / VA: `0xeaf9e9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 104 bytes, decoded 104 bytes, 26 instructions
- Body SHA256: `106f6f956fe97250e2248e6ce086b11792affa1875d14b8c9aaf3f0896cf0aa1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xcf9e9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcf9e9.txt`

<!-- procedure-contracts: 0xcf9e9 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xaa685 (FUN_00e8a685), 0xaa713 (FUN_00e8a713), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xd01e0 (unnamed)
- Branch census: `{"calls_direct": 5, "returns": 1}`
- Mnemonic profile: mov:12, push:5, call:5, and:1, xor:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x111e7e1, 0xe539f5, 0xec6bc0, 0x118c494, 0xe8a685, 0xe8a713, 0xe539be

## Supported behavioral claims
This body a 26-instruction body over 104 retained bytes with 1 observed direct callers. Mnemonic profile: mov:12, push:5, call:5, and:1, xor:1, inc:1, ret:1. Branch census: {"calls_direct": 5, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xaa685 (FUN_00e8a685), 0xaa713 (FUN_00e8a713), 0x739be (__EH_epilog3). Direct callers (sample): 0xd01e0 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcf9e9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00eaf9e9 push 4
00eaf9eb mov eax 0x111e7e1
00eaf9f0 call 0xe539f5
00eaf9f5 mov esi ecx
00eaf9f7 mov dword ptr [ebp - 0x10] esi
00eaf9fa push dword ptr [ebp + 0xc]
00eaf9fd push dword ptr [ebp + 8]
00eafa00 call 0xec6bc0
00eafa05 and dword ptr [ebp - 4] 0
00eafa09 mov ecx dword ptr [ebp + 0xc]
00eafa0c mov dword ptr [esi] 0x118c494
00eafa12 call 0xe8a685
00eafa17 push esi
00eafa18 push dword ptr [ebp + 8]
00eafa1b mov ecx eax
00eafa1d mov dword ptr [esi + 0x98] eax
00eafa23 call 0xe8a713
00eafa28 xor eax eax
00eafa2a mov dword ptr [esi + 0xdc] 0x3c6a0ea1
00eafa34 inc eax
00eafa35 mov dword ptr [esi + 0x11c] eax
00eafa3b mov dword ptr [esi + 0x12c] eax
00eafa41 mov byte ptr [esi + 0x152] al
00eafa47 mov eax esi
00eafa49 call 0xe539be
00eafa4e ret 8
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
