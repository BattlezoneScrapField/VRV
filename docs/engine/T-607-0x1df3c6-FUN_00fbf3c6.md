# FUN_00fbf3c6 (0x1df3c6)

- Ticket: T-607
- RVA: `0x1df3c6` / VA: `0xfbf3c6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 20 instructions
- Body SHA256: `a65a3a8a0c641264daf5fc52b249bd637646806a56512f65076353437394f8d0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1df3c6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1df3c6.txt`

<!-- procedure-contracts: 0x1df3c6 -->

## Observed static contract
- Direct callees observed: 0x27ccd (FUN_00e07ccd)
- Direct callers observed (1 total): 0x1c5692 (FUN_00fa5538)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:6, push:5, leave:2, ret:2, cmp:1, je:1, add:1, lea:1, call:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfbf3ec, 0xe07ccd

## Supported behavioral claims
A 20-instruction body over 50 retained bytes with 1 observed direct caller. Mnemonic profile: mov:6, push:5, leave:2, ret:2, cmp:1, je:1, add:1, lea:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x27ccd (FUN_00e07ccd). Direct callers (sample): 0x1c5692 (FUN_00fa5538). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1df3c6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00fbf3c6 push ebp
00fbf3c7 mov ebp esp
00fbf3c9 push ecx
00fbf3ca push ecx
00fbf3cb mov eax dword ptr [0x16adc94]
00fbf3d0 mov dword ptr [ebp - 8] ecx
00fbf3d3 mov dword ptr [ebp - 4] edx
00fbf3d6 cmp dword ptr [0x16adc98] eax
00fbf3dc je 0xfbf3ec
00fbf3de mov dword ptr [eax] ecx
00fbf3e0 mov dword ptr [eax + 4] edx
00fbf3e3 add dword ptr [0x16adc94] 8
00fbf3ea leave
00fbf3eb ret
00fbf3ec lea ecx [ebp - 8]
00fbf3ef push ecx
00fbf3f0 push eax
00fbf3f1 call 0xe07ccd
00fbf3f6 leave
00fbf3f7 ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
