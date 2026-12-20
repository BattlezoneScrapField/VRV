# GetPlayerName (0xd5f60)

- Ticket: T-605
- RVA: `0xd5f60` / VA: `0xeb5f60`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 20 instructions
- Body SHA256: `95f6f96e2a988b78b15646ae883b63f9a03206aa967f4c52061871cca2614b0c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5f60.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5f60.txt`

<!-- procedure-contracts: 0xd5f60 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x1d5e2c (FUN_00fb5e2c), 0x21db72 (FUN_00ffdb72)
- Direct callers observed (2 total): 0x1d38bd (FUN_00fb3801), 0x1d38c8 (FUN_00fb3801)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, call:3, push:2, test:2, jne:2, pop:2, xor:1, jmp:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb5f74, 0xeb5f7d, 0xfb5e2c, 0xeb5f95, 0x118d924, 0x11883cc, 0xffdb72

## Supported behavioral claims
A 20-instruction body over 56 retained bytes with 2 observed direct callers. Mnemonic profile: mov:5, call:3, push:2, test:2, jne:2, pop:2, xor:1, jmp:1, and:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x1d5e2c (FUN_00fb5e2c), 0x21db72 (FUN_00ffdb72). Direct callers (sample): 0x1d38bd (FUN_00fb3801), 0x1d38c8 (FUN_00fb3801). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5f60; no runtime behavior is claimed.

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
00eb5f60 push ebp
00eb5f61 mov ebp esp
00eb5f63 push ecx
00eb5f64 mov ecx dword ptr [ebp + 8]
00eb5f67 call 0xf36c88
00eb5f6c test eax eax
00eb5f6e jne 0xeb5f74
00eb5f70 xor ecx ecx
00eb5f72 jmp 0xeb5f7d
00eb5f74 mov ecx dword ptr [eax + 0x2e8]
00eb5f7a and ecx 0xf
00eb5f7d call 0xfb5e2c
00eb5f82 test eax eax
00eb5f84 jne 0xeb5f95
00eb5f86 mov edx 0x118d924
00eb5f8b mov ecx 0x11883cc
00eb5f90 call 0xffdb72
00eb5f95 pop ecx
00eb5f96 pop ebp
00eb5f97 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
