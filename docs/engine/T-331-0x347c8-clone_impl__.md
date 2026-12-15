# clone_impl<> (0x347c8)

- Ticket: T-331
- RVA: `0x347c8` / VA: `0xe147c8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 110 bytes, decoded 110 bytes, 26 instructions
- Body SHA256: `a7fecc1b78f7274d4990de87d3ec8e0dcac1af2e40ee4f56f163d32551691adb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x347c8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x347c8.txt`

<!-- procedure-contracts: 0x347c8 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x34836 (error_info_injector<>), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x34973 (FUN_00e14964)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, call:3, and:3, push:2, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x111a78d, 0xe539f5, 0xe147fc, 0x11bc650, 0x11bc778, 0xe14836, 0x11bc640, 0x11bc64c

## Supported behavioral claims
This body a 26-instruction body over 110 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, call:3, and:3, push:2, cmp:1, je:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x34836 (error_info_injector<>), 0x739be (__EH_epilog3). Direct callers (sample): 0x34973 (FUN_00e14964). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x347c8; no runtime behavior is claimed.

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
00e147c8 push 8
00e147ca mov eax 0x111a78d
00e147cf call 0xe539f5
00e147d4 mov esi ecx
00e147d6 mov dword ptr [ebp - 0x14] esi
00e147d9 and dword ptr [ebp - 0x10] 0
00e147dd cmp dword ptr [ebp + 0xc] 0
00e147e1 je 0xe147fc
00e147e3 mov dword ptr [esi + 0x20] 0x11bc650
00e147ea mov dword ptr [esi + 0x28] 0x11bc778
00e147f1 and dword ptr [ebp - 4] 0
00e147f5 mov dword ptr [ebp - 0x10] 1
00e147fc push dword ptr [ebp + 8]
00e147ff mov ecx esi
00e14801 call 0xe14836
00e14806 mov eax dword ptr [esi + 0x20]
00e14809 mov dword ptr [esi] 0x11bc640
00e1480f mov dword ptr [esi + 0xc] 0x11bc64c
00e14816 mov eax dword ptr [eax + 4]
00e14819 mov dword ptr [eax + esi + 0x20] 0x11bc624
00e14821 mov eax dword ptr [esi + 0x20]
00e14824 mov eax dword ptr [eax + 4]
00e14827 and dword ptr [eax + esi + 0x1c] 0
00e1482c mov eax esi
00e1482e call 0xe539be
00e14833 ret 8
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
