# clone_impl<> (0x346da)

- Ticket: T-331
- RVA: `0x346da` / VA: `0xe146da`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 110 bytes, decoded 110 bytes, 26 instructions
- Body SHA256: `292ebdd6248be6a6e5a061e0881a4a420dedeef53f59b02d1f14386b732ebb2f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x346da.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x346da.txt`

<!-- procedure-contracts: 0x346da -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x34748 (error_info_injector<>), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x34a04 (FUN_00e149f5)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, call:3, and:3, push:2, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x111a78d, 0xe539f5, 0xe1470e, 0x11bc650, 0x11bc778, 0xe14748, 0x11bc680, 0x11bc68c

## Supported behavioral claims
This body a 26-instruction body over 110 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, call:3, and:3, push:2, cmp:1, je:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x34748 (error_info_injector<>), 0x739be (__EH_epilog3). Direct callers (sample): 0x34a04 (FUN_00e149f5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x346da; no runtime behavior is claimed.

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
00e146da push 8
00e146dc mov eax 0x111a78d
00e146e1 call 0xe539f5
00e146e6 mov esi ecx
00e146e8 mov dword ptr [ebp - 0x14] esi
00e146eb and dword ptr [ebp - 0x10] 0
00e146ef cmp dword ptr [ebp + 0xc] 0
00e146f3 je 0xe1470e
00e146f5 mov dword ptr [esi + 0x20] 0x11bc650
00e146fc mov dword ptr [esi + 0x28] 0x11bc778
00e14703 and dword ptr [ebp - 4] 0
00e14707 mov dword ptr [ebp - 0x10] 1
00e1470e push dword ptr [ebp + 8]
00e14711 mov ecx esi
00e14713 call 0xe14748
00e14718 mov eax dword ptr [esi + 0x20]
00e1471b mov dword ptr [esi] 0x11bc680
00e14721 mov dword ptr [esi + 0xc] 0x11bc68c
00e14728 mov eax dword ptr [eax + 4]
00e1472b mov dword ptr [eax + esi + 0x20] 0x11bc664
00e14733 mov eax dword ptr [esi + 0x20]
00e14736 mov eax dword ptr [eax + 4]
00e14739 and dword ptr [eax + esi + 0x1c] 0
00e1473e mov eax esi
00e14740 call 0xe539be
00e14745 ret 8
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
