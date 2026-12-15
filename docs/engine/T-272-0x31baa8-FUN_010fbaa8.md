# FUN_010fbaa8 (0x31baa8)

- Ticket: T-272
- RVA: `0x31baa8` / VA: `0x10fbaa8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 25 instructions
- Body SHA256: `b76d13b564d9a03ace8cc244f3c36639f4da8414cfe60f46e132dbd3ba363aa7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-272-0x31baa8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31baa8.txt`

<!-- procedure-contracts: 0x31baa8 -->

## Observed static contract
- Direct callees observed: 0x598f4 (FUN_00e398f4), 0x32db91 (FUN_0110db91)
- Direct callers observed (42 total): 0xfcb64 (unnamed), 0x11c6f8 (FUN_00efc633), 0x11c7f1 (FUN_00efc72a), 0x11c830 (FUN_00efc72a), 0x11c870 (FUN_00efc72a), 0x11c8a0 (FUN_00efc72a), 0x11c8df (FUN_00efc72a), 0x11c99b (FUN_00efc91d)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:5, call:3, pop:2, lea:1, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x11fa7d8, 0xe398f4, 0x110db91, 0x1133974

## Supported behavioral claims
This body a 25-instruction body over 67 retained bytes with 42 observed direct callers. Mnemonic profile: mov:11, push:5, call:3, pop:2, lea:1, xor:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x598f4 (FUN_00e398f4), 0x32db91 (FUN_0110db91). Direct callers (sample): 0xfcb64 (unnamed), 0x11c6f8 (FUN_00efc633), 0x11c7f1 (FUN_00efc72a), 0x11c830 (FUN_00efc72a), 0x11c870 (FUN_00efc72a), 0x11c8a0 (FUN_00efc72a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31baa8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
010fbaa8 push ebp
010fbaa9 mov ebp esp
010fbaab push ecx
010fbaac push esi
010fbaad push dword ptr [ebp + 8]
010fbab0 mov esi ecx
010fbab2 mov dword ptr [ebp - 4] esi
010fbab5 lea ecx [esi + 4]
010fbab8 mov dword ptr [esi] 0x11fa7d8
010fbabe call 0xe398f4
010fbac3 mov ecx dword ptr [ebp + 0xc]
010fbac6 xor eax eax
010fbac8 mov dword ptr [esi + 0x28] eax
010fbacb mov dword ptr [esi + 0x34] eax
010fbace mov dword ptr [esi + 0x30] eax
010fbad1 mov dword ptr [esi + 0x2c] eax
010fbad4 call 0x110db91
010fbad9 push eax
010fbada call dword ptr [0x1133974]
010fbae0 mov dword ptr [esi + 0x20] eax
010fbae3 mov eax esi
010fbae5 pop ecx
010fbae6 pop esi
010fbae7 leave
010fbae8 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t272.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t272.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-272` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
