# clone_impl<> (0x3459b)

- Ticket: T-328
- RVA: `0x3459b` / VA: `0xe1459b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 110 bytes, decoded 110 bytes, 26 instructions
- Body SHA256: `4b168b90b3b5dfdde79bfcc991af7511e0347f8ade2c9f2beaa1d0a8abc97be8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x3459b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3459b.txt`

<!-- procedure-contracts: 0x3459b -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x34609 (error_info_injector<>), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x34a95 (FUN_00e14a86)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, call:3, and:3, push:2, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x111a78d, 0xe539f5, 0xe145cf, 0x11bc650, 0x11bc778, 0xe14609, 0x11bc6b8, 0x11bc6c4

## Supported behavioral claims
This body a 26-instruction body over 110 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, call:3, and:3, push:2, cmp:1, je:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x34609 (error_info_injector<>), 0x739be (__EH_epilog3). Direct callers (sample): 0x34a95 (FUN_00e14a86). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3459b; no runtime behavior is claimed.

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
00e1459b push 8
00e1459d mov eax 0x111a78d
00e145a2 call 0xe539f5
00e145a7 mov esi ecx
00e145a9 mov dword ptr [ebp - 0x14] esi
00e145ac and dword ptr [ebp - 0x10] 0
00e145b0 cmp dword ptr [ebp + 0xc] 0
00e145b4 je 0xe145cf
00e145b6 mov dword ptr [esi + 0x20] 0x11bc650
00e145bd mov dword ptr [esi + 0x28] 0x11bc778
00e145c4 and dword ptr [ebp - 4] 0
00e145c8 mov dword ptr [ebp - 0x10] 1
00e145cf push dword ptr [ebp + 8]
00e145d2 mov ecx esi
00e145d4 call 0xe14609
00e145d9 mov eax dword ptr [esi + 0x20]
00e145dc mov dword ptr [esi] 0x11bc6b8
00e145e2 mov dword ptr [esi + 0xc] 0x11bc6c4
00e145e9 mov eax dword ptr [eax + 4]
00e145ec mov dword ptr [eax + esi + 0x20] 0x11bc69c
00e145f4 mov eax dword ptr [esi + 0x20]
00e145f7 mov eax dword ptr [eax + 4]
00e145fa and dword ptr [eax + esi + 0x1c] 0
00e145ff mov eax esi
00e14601 call 0xe539be
00e14606 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
