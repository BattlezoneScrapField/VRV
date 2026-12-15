# FUN_00f6f0af (0x18f0af)

- Ticket: T-459
- RVA: `0x18f0af` / VA: `0xf6f0af`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 18 instructions
- Body SHA256: `aa60731941889a64e14e35d45cbf9a802e651b74412a51ff476640b87d4505cc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-459-0x18f0af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18f0af.txt`

<!-- procedure-contracts: 0x18f0af -->

## Observed static contract
- Direct callees observed: 0x13f9b2 (FUN_00f1f9b2), 0x211acd (FUN_00ff1acd)
- Direct callers observed (1 total): 0x18f099 (unnamed)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:4, call:2, lea:1, and:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf1f9b2, 0x11a73dc, 0xff1acd

## Supported behavioral claims
This body a 18-instruction body over 67 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:4, call:2, lea:1, and:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x13f9b2 (FUN_00f1f9b2), 0x211acd (FUN_00ff1acd). Direct callers (sample): 0x18f099 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18f0af; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00f6f0af push ebp
00f6f0b0 mov ebp esp
00f6f0b2 push ecx
00f6f0b3 push esi
00f6f0b4 mov esi ecx
00f6f0b6 push ecx
00f6f0b7 mov dword ptr [ebp - 4] esi
00f6f0ba call 0xf1f9b2
00f6f0bf mov dword ptr [esi] 0x11a73dc
00f6f0c5 lea ecx [esi + 0x890]
00f6f0cb and dword ptr [esi + 0x86c] 0
00f6f0d2 mov dword ptr [esi + 0x874] 0x3f333333
00f6f0dc mov dword ptr [esi + 0x870] 0x3f000000
00f6f0e6 call 0xff1acd
00f6f0eb mov eax esi
00f6f0ed pop esi
00f6f0ee leave
00f6f0ef ret 4
```

## Acceptance
The per-RVA result in [acceptance-t459.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t459.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-459` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
