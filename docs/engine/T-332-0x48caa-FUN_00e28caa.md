# FUN_00e28caa (0x48caa)

- Ticket: T-332
- RVA: `0x48caa` / VA: `0xe28caa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 111 bytes, decoded 111 bytes, 28 instructions
- Body SHA256: `7b216cf57a55c47ab9bbb9f8e851119be566ca8054e6bc4f8c6a79f7b0afebdb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x48caa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x48caa.txt`

<!-- procedure-contracts: 0x48caa -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2a19dc (FUN_010819dc), 0x735f8 (`eh_vector_constructor_iterator'), 0x739be (__EH_epilog3)
- Direct callers observed (3 total): 0x29a776 (FUN_0107a73f), 0x29a7e3 (FUN_0107a794), 0x29a876 (FUN_0107a81e)
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:7, call:5, lea:3, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x111b06f, 0xe539f5, 0x11cb8c4, 0x11cb8d4, 0x11cb8cc, 0x11cb8e0, 0x1133134, 0x10819dc

## Supported behavioral claims
This body a 28-instruction body over 111 retained bytes with 3 observed direct callers. Mnemonic profile: mov:11, push:7, call:5, lea:3, and:1, ret:1. Branch census: {"calls_direct": 4, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x2a19dc (FUN_010819dc), 0x735f8 (`eh_vector_constructor_iterator'), 0x739be (__EH_epilog3). Direct callers (sample): 0x29a776 (FUN_0107a73f), 0x29a7e3 (FUN_0107a794), 0x29a876 (FUN_0107a81e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x48caa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00e28caa push 4
00e28cac mov eax 0x111b06f
00e28cb1 call 0xe539f5
00e28cb6 mov esi ecx
00e28cb8 mov dword ptr [ebp - 0x10] esi
00e28cbb mov dword ptr [esi] 0x11cb8c4
00e28cc1 and dword ptr [ebp - 4] 0
00e28cc5 mov dword ptr [esi + 4] 0x11cb8d4
00e28ccc mov byte ptr [esi + 0xc] 0
00e28cd0 lea eax [esi + 0x14]
00e28cd3 mov dword ptr [esi] 0x11cb8cc
00e28cd9 push eax
00e28cda mov dword ptr [esi + 4] 0x11cb8e0
00e28ce1 call dword ptr [0x1133134]
00e28ce7 lea ecx [esi + 0x3c]
00e28cea call 0x10819dc
00e28cef push 0x1081e09
00e28cf4 push 0xe09515
00e28cf9 push 0x20
00e28cfb push 0xb0
00e28d00 lea eax [esi + 0x50]
00e28d03 mov byte ptr [ebp - 4] 3
00e28d07 push eax
00e28d08 call 0xe535f8
00e28d0d mov byte ptr [esi + 0x44] 0
00e28d11 mov eax esi
00e28d13 call 0xe539be
00e28d18 ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
