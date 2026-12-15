# FUN_00ecadf0 (0xeadf0)

- Ticket: T-330
- RVA: `0xeadf0` / VA: `0xecadf0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 15 instructions
- Body SHA256: `90ac7f3357d2e98cbe35238125fe471ea4078e08bbfbec045d0b8f04a05f98a8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xeadf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeadf0.txt`

<!-- procedure-contracts: 0xeadf0 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe0c2a (FUN_00ec0c2a), 0xe9679 (FUN_00ec9679), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0xeae67 (unnamed), 0xeaeb0 (FUN_00ecae72)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:8, call:4, push:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f3af, 0xe539f5, 0xec0c2a, 0x118f83c, 0xec9679, 0xe539be

## Supported behavioral claims
This body a 15-instruction body over 58 retained bytes with 2 observed direct callers. Mnemonic profile: mov:8, call:4, push:1, xor:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe0c2a (FUN_00ec0c2a), 0xe9679 (FUN_00ec9679), 0x739be (__EH_epilog3). Direct callers (sample): 0xeae67 (unnamed), 0xeaeb0 (FUN_00ecae72). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeadf0; no runtime behavior is claimed.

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
00ecadf0 push 4
00ecadf2 mov eax 0x111f3af
00ecadf7 call 0xe539f5
00ecadfc mov esi ecx
00ecadfe mov dword ptr [ebp - 0x10] esi
00ecae01 call 0xec0c2a
00ecae06 xor eax eax
00ecae08 mov dword ptr [ebp - 4] eax
00ecae0b mov dword ptr [esi] 0x118f83c
00ecae11 mov dword ptr [esi + 0xf0] eax
00ecae17 mov byte ptr [esi + 0xf4] al
00ecae1d call 0xec9679
00ecae22 mov eax esi
00ecae24 call 0xe539be
00ecae29 ret
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
