# FUN_00e14dfd (0x34dfd)

- Ticket: T-331
- RVA: `0x34dfd` / VA: `0xe14dfd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 32 instructions
- Body SHA256: `bdc6b6efad3f7450ceae88c6fa7916aa2de14c1331a5a85ad01958ed2da095c0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x34dfd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x34dfd.txt`

<!-- procedure-contracts: 0x34dfd -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x34836 (error_info_injector<>), 0x3391b (FUN_00e1391b), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x34506 (FUN_00e144e7)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:17, call:4, and:3, lea:3, push:2, neg:1, sbb:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x111a952, 0xe539f5, 0x11bc650, 0x11bc778, 0xe14836, 0x11bc640, 0x11bc64c, 0x11bc624

## Supported behavioral claims
This body a 32-instruction body over 125 retained bytes with 1 observed direct callers. Mnemonic profile: mov:17, call:4, and:3, lea:3, push:2, neg:1, sbb:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x34836 (error_info_injector<>), 0x3391b (FUN_00e1391b), 0x739be (__EH_epilog3). Direct callers (sample): 0x34506 (FUN_00e144e7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x34dfd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00e14dfd push 8
00e14dff mov eax 0x111a952
00e14e04 call 0xe539f5
00e14e09 mov esi edx
00e14e0b mov edi ecx
00e14e0d mov dword ptr [ebp - 0x14] edi
00e14e10 and dword ptr [ebp - 0x10] 0
00e14e14 mov dword ptr [edi + 0x20] 0x11bc650
00e14e1b mov dword ptr [edi + 0x28] 0x11bc778
00e14e22 and dword ptr [ebp - 4] 0
00e14e26 push esi
00e14e27 mov dword ptr [ebp - 0x10] 2
00e14e2e call 0xe14836
00e14e33 mov dword ptr [ebp - 4] 1
00e14e3a lea ecx [edi + 0xc]
00e14e3d mov eax dword ptr [edi + 0x20]
00e14e40 mov dword ptr [edi] 0x11bc640
00e14e46 mov dword ptr [ecx] 0x11bc64c
00e14e4c mov eax dword ptr [eax + 4]
00e14e4f mov dword ptr [eax + edi + 0x20] 0x11bc624
00e14e57 mov eax dword ptr [edi + 0x20]
00e14e5a mov edx dword ptr [eax + 4]
00e14e5d lea eax [edx - 8]
00e14e60 mov dword ptr [edx + edi + 0x1c] eax
00e14e64 lea edx [esi + 0xc]
00e14e67 neg esi
00e14e69 sbb esi esi
00e14e6b and edx esi
00e14e6d call 0xe1391b
00e14e72 mov eax edi
00e14e74 call 0xe539be
00e14e79 ret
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
