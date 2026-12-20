# FUN_00fb8bb7 (0x1d8bb7)

- Ticket: T-607
- RVA: `0x1d8bb7` / VA: `0xfb8bb7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 15 instructions
- Body SHA256: `b070e984cabc5b54639a73afe5f7f3e945a3b0894115f3c039a96e8ecf691348`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d8bb7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d8bb7.txt`

<!-- procedure-contracts: 0x1d8bb7 -->

## Observed static contract
- Direct callees observed: 0x32dcc9 (FUN_0110dcc9)
- Direct callers observed (7 total): 0x1d8beb (FUN_00fb8bd9), 0x1dc817 (FUN_00fbc677), 0x1dddd0 (FUN_00fbda27), 0x1e1f52 (FUN_00fc1e27), 0x1e2099 (FUN_00fc1e27), 0x1e2193 (FUN_00fc1e27), 0x1e2375 (FUN_00fc21d0)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, pop:2, add:1, lea:1, call:1, test:1, jne:1, xor:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x110dcc9, 0xfb8bd7

## Supported behavioral claims
A 15-instruction body over 34 retained bytes with 7 observed direct callers. Mnemonic profile: mov:3, push:2, pop:2, add:1, lea:1, call:1, test:1, jne:1, xor:1, inc:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32dcc9 (FUN_0110dcc9). Direct callers (sample): 0x1d8beb (FUN_00fb8bd9), 0x1dc817 (FUN_00fbc677), 0x1dddd0 (FUN_00fbda27), 0x1e1f52 (FUN_00fc1e27), 0x1e2099 (FUN_00fc1e27), 0x1e2193 (FUN_00fc1e27). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d8bb7; no runtime behavior is claimed.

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
00fb8bb7 push esi
00fb8bb8 mov esi ecx
00fb8bba add edx -3
00fb8bbd push ecx
00fb8bbe lea ecx [esi + 3]
00fb8bc1 call 0x110dcc9
00fb8bc6 mov word ptr [esi + 1] ax
00fb8bca pop ecx
00fb8bcb test ax ax
00fb8bce jne 0xfb8bd7
00fb8bd0 xor eax eax
00fb8bd2 inc eax
00fb8bd3 mov word ptr [esi + 1] ax
00fb8bd7 pop esi
00fb8bd8 ret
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
