# FUN_00f8fdbd (0x1afdbd)

- Ticket: T-332
- RVA: `0x1afdbd` / VA: `0xf8fdbd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 19 instructions
- Body SHA256: `54ebcd3e4b2664cd091b3129f1a55ac7f5f2bd1b6aa8a3a834719ac50af4a870`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1afdbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1afdbd.txt`

<!-- procedure-contracts: 0x1afdbd -->

## Observed static contract
- Direct callees observed: 0xe692 (FUN_00dee692)
- Direct callers observed (3 total): 0x1ac6a9 (FUN_00f8c5cb), 0x1ac971 (FUN_00f8c5cb), 0x1afd53 (FUN_00f8fc34)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:5, push:4, test:2, jne:2, ret:2, add:2, call:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf8fdc7, 0x119f2c0, 0xf8fdf2, 0x11ab258, 0xdee692

## Supported behavioral claims
This body a 19-instruction body over 54 retained bytes with 3 observed direct callers. Mnemonic profile: mov:5, push:4, test:2, jne:2, ret:2, add:2, call:1, pop:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0xe692 (FUN_00dee692). Direct callers (sample): 0x1ac6a9 (FUN_00f8c5cb), 0x1ac971 (FUN_00f8c5cb), 0x1afd53 (FUN_00f8fc34). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1afdbd; no runtime behavior is claimed.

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
00f8fdbd test ecx ecx
00f8fdbf jne 0xf8fdc7
00f8fdc1 mov eax 0x119f2c0
00f8fdc6 ret
00f8fdc7 mov eax dword ptr [ecx + 0x480]
00f8fdcd test eax eax
00f8fdcf jne 0xf8fdf2
00f8fdd1 mov eax dword ptr [ecx + 0x478]
00f8fdd7 push esi
00f8fdd8 add eax 0x68
00f8fddb mov esi 0xb6d9fb0
00f8fde0 push eax
00f8fde1 push 0x11ab258
00f8fde6 push esi
00f8fde7 call 0xdee692
00f8fdec add esp 0xc
00f8fdef mov eax esi
00f8fdf1 pop esi
00f8fdf2 ret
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
