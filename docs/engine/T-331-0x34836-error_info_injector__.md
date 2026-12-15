# error_info_injector<> (0x34836)

- Ticket: T-331
- RVA: `0x34836` / VA: `0xe14836`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 71 bytes, decoded 71 bytes, 19 instructions
- Body SHA256: `0160fbc8a594fe3a4540df079e05abe5f8b656742b172a4f1ee585e22f836827`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x34836.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x34836.txt`

<!-- procedure-contracts: 0x34836 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x31e23 (FUN_00e11e23), 0x3451a (FUN_00e1451a), 0x739be (__EH_epilog3)
- Direct callers observed (3 total): 0x34801 (clone_impl<>), 0x34b48 (FUN_00e14b17), 0x34e2e (FUN_00e14dfd)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:8, call:4, push:3, lea:2, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x111a7b0, 0xe539f5, 0xe11e23, 0x11bc740, 0xe1451a, 0x11bc634, 0x11bc61c, 0xe539be

## Supported behavioral claims
This body a 19-instruction body over 71 retained bytes with 3 observed direct callers. Mnemonic profile: mov:8, call:4, push:3, lea:2, and:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x31e23 (FUN_00e11e23), 0x3451a (FUN_00e1451a), 0x739be (__EH_epilog3). Direct callers (sample): 0x34801 (clone_impl<>), 0x34b48 (FUN_00e14b17), 0x34e2e (FUN_00e14dfd). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x34836; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00e14836 push 4
00e14838 mov eax 0x111a7b0
00e1483d call 0xe539f5
00e14842 mov ebx ecx
00e14844 mov dword ptr [ebp - 0x10] ebx
00e14847 mov edi dword ptr [ebp + 8]
00e1484a push edi
00e1484b call 0xe11e23
00e14850 mov dword ptr [ebx] 0x11bc740
00e14856 and dword ptr [ebp - 4] 0
00e1485a lea eax [edi + 0xc]
00e1485d push eax
00e1485e lea ecx [ebx + 0xc]
00e14861 call 0xe1451a
00e14866 mov dword ptr [ebx] 0x11bc634
00e1486c mov eax ebx
00e1486e mov dword ptr [ebx + 0xc] 0x11bc61c
00e14875 call 0xe539be
00e1487a ret 4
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
