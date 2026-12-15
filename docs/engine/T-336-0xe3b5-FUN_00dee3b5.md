# FUN_00dee3b5 (0xe3b5)

- Ticket: T-336
- RVA: `0xe3b5` / VA: `0xdee3b5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 22 instructions
- Body SHA256: `4ab2433710f9ad6579ce6adc65e5adb1556f6f15ce1ab8ae4c7125091034a22c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xe3b5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe3b5.txt`

<!-- procedure-contracts: 0xe3b5 -->

## Observed static contract
- Direct callees observed: 0x2b7d70 (FUN_01097d70), 0xe39f (FUN_00dee39f), 0xe35f (FUN_00dee35f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: push:6, mov:5, call:3, and:2, lea:2, pop:2, sub:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1097d70, 0xdee39f, 0xdee35f

## Supported behavioral claims
This body a 22-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:5, call:3, and:2, lea:2, pop:2, sub:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x2b7d70 (FUN_01097d70), 0xe39f (FUN_00dee39f), 0xe35f (FUN_00dee35f). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe3b5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00dee3b5 push ebp
00dee3b6 mov ebp esp
00dee3b8 and esp 0xfffffff0
00dee3bb sub esp 0x4c
00dee3be lea eax [esp + 0xc]
00dee3c2 push esi
00dee3c3 mov esi ecx
00dee3c5 push 0
00dee3c7 push eax
00dee3c8 and dword ptr [esi + 0xfc] 0xfffffffb
00dee3cf call 0x1097d70
00dee3d4 push eax
00dee3d5 lea eax [esi + 0x1d0]
00dee3db mov ecx esi
00dee3dd push eax
00dee3de call 0xdee39f
00dee3e3 mov ecx eax
00dee3e5 call 0xdee35f
00dee3ea pop esi
00dee3eb mov esp ebp
00dee3ed pop ebp
00dee3ee ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
