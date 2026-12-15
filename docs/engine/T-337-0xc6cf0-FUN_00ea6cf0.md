# FUN_00ea6cf0 (0xc6cf0)

- Ticket: T-337
- RVA: `0xc6cf0` / VA: `0xea6cf0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 16 instructions
- Body SHA256: `53f9f9827e762e3691550c8aef0636de1490274a420dad8720faffea1b90fbfd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xc6cf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc6cf0.txt`

<!-- procedure-contracts: 0xc6cf0 -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7), 0xe791d (FUN_00ec791d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:7, push:3, call:3, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xff9bd7, 0xff9bd7, 0xec791d

## Supported behavioral claims
This body a 16-instruction body over 55 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:3, call:3, pop:2, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7), 0xe791d (FUN_00ec791d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc6cf0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00ea6cf0 push ebp
00ea6cf1 mov ebp esp
00ea6cf3 push esi
00ea6cf4 mov esi ecx
00ea6cf6 mov ecx dword ptr [esi + 0x160]
00ea6cfc call 0xff9bd7
00ea6d01 mov ecx dword ptr [esi + 0x164]
00ea6d07 mov dword ptr [esi + 0x160] eax
00ea6d0d call 0xff9bd7
00ea6d12 push dword ptr [ebp + 8]
00ea6d15 mov ecx esi
00ea6d17 mov dword ptr [esi + 0x164] eax
00ea6d1d call 0xec791d
00ea6d22 pop esi
00ea6d23 pop ebp
00ea6d24 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
