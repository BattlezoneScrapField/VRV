# FUN_00ebf9ca (0xdf9ca)

- Ticket: T-332
- RVA: `0xdf9ca` / VA: `0xebf9ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 199 bytes, decoded 199 bytes, 46 instructions
- Body SHA256: `e2c76079486bf6706e7b7bead10eea1c96a2298a037426b9c2a05d15aef2601c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdf9ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdf9ca.txt`

<!-- procedure-contracts: 0xdf9ca -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0x739be (__EH_epilog3), 0xaa685 (FUN_00e8a685), 0xaa713 (FUN_00e8a713)
- Direct callers observed (1 total): 0xdffa1 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:18, push:6, call:5, movss:4, and:2, mulss:2, cmp:1, jne:1, pop:1, ret:1, xor:1, inc:1
- SSE/FPU mnemonics: movss, mulss
- Stack memory operands: 6
- Image immediates referenced: 0x111ef00, 0xe539f5, 0xec6bc0, 0x118e7b8, 0xebfa2b, 0xe539be, 0xe8a685, 0xe8a713

## Supported behavioral claims
This body a 46-instruction body over 199 retained bytes with 1 observed direct callers. Mnemonic profile: mov:18, push:6, call:5, movss:4, and:2, mulss:2, cmp:1, jne:1. Branch census: {"calls_direct": 5, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0x739be (__EH_epilog3), 0xaa685 (FUN_00e8a685), 0xaa713 (FUN_00e8a713). Direct callers (sample): 0xdffa1 (unnamed). SSE/FPU mnemonics: movss, mulss. These are static observations from the retained linear decode of 0xdf9ca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00ebf9ca push 4
00ebf9cc mov eax 0x111ef00
00ebf9d1 call 0xe539f5
00ebf9d6 mov esi ecx
00ebf9d8 mov dword ptr [ebp - 0x10] esi
00ebf9db push dword ptr [ebp + 0xc]
00ebf9de mov edi dword ptr [ebp + 8]
00ebf9e1 push edi
00ebf9e2 call 0xec6bc0
00ebf9e7 and dword ptr [ebp - 4] 0
00ebf9eb cmp dword ptr [ebp + 0xc] 0
00ebf9ef mov dword ptr [esi] 0x118e7b8
00ebf9f5 jne 0xebfa2b
00ebf9f7 and dword ptr [esi + 0x98] 0
00ebf9fe push 0x13
00ebfa00 pop eax
00ebfa01 mov dword ptr [esi + 0x11c] eax
00ebfa07 mov dword ptr [esi + 0x12c] eax
00ebfa0d mov dword ptr [esi + 0x15c] 0x4805b100
00ebfa17 mov dword ptr [esi + 0x158] 0x47c80000
00ebfa21 mov eax esi
00ebfa23 call 0xe539be
00ebfa28 ret 8
00ebfa2b mov ecx dword ptr [ebp + 0xc]
00ebfa2e call 0xe8a685
00ebfa33 push esi
00ebfa34 push edi
00ebfa35 mov ecx eax
00ebfa37 mov dword ptr [esi + 0x98] eax
00ebfa3d call 0xe8a713
00ebfa42 xor eax eax
00ebfa44 inc eax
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
