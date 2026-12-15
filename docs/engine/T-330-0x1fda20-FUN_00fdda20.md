# FUN_00fdda20 (0x1fda20)

- Ticket: T-330
- RVA: `0x1fda20` / VA: `0xfdda20`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 17 instructions
- Body SHA256: `74f7d1865aa9ada08a30e89ce0bd801aff6d9a4211a76bed7f120fefe819f1c2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1fda20.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fda20.txt`

<!-- procedure-contracts: 0x1fda20 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1f6e60 (FUN_00fd6e60), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x1fda08 (unnamed), 0x1ff177 (FUN_00fdf15f)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:6, push:5, call:4, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x1125bb8, 0xe539f5, 0xfd6e60, 0x11b8bc4, 0xfe5285, 0xe539be

## Supported behavioral claims
This body a 17-instruction body over 59 retained bytes with 2 observed direct callers. Mnemonic profile: mov:6, push:5, call:4, and:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1f6e60 (FUN_00fd6e60), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3). Direct callers (sample): 0x1fda08 (unnamed), 0x1ff177 (FUN_00fdf15f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fda20; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00fdda20 push 4
00fdda22 mov eax 0x1125bb8
00fdda27 call 0xe539f5
00fdda2c mov esi ecx
00fdda2e mov dword ptr [ebp - 0x10] esi
00fdda31 push dword ptr [ebp + 0xc]
00fdda34 push dword ptr [ebp + 8]
00fdda37 call 0xfd6e60
00fdda3c and dword ptr [ebp - 4] 0
00fdda40 push ecx
00fdda41 push dword ptr [ebp + 8]
00fdda44 mov ecx esi
00fdda46 mov dword ptr [esi] 0x11b8bc4
00fdda4c call 0xfe5285
00fdda51 mov eax esi
00fdda53 call 0xe539be
00fdda58 ret 8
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
