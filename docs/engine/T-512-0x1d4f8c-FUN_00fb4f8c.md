# FUN_00fb4f8c (0x1d4f8c)

- Ticket: T-512
- RVA: `0x1d4f8c` / VA: `0xfb4f8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 15 instructions
- Body SHA256: `0c855dbbcad01359c0453c50f1909bb596b0118bf13fa059eac76c2bea118b08`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-512-0x1d4f8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d4f8c.txt`

<!-- procedure-contracts: 0x1d4f8c -->

## Observed static contract
- Direct callees observed: 0x151e3c (FUN_00f31e3c), 0x1dc4c2 (FUN_00fbc4c2)
- Direct callers observed (1 total): 0x11927c (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:3, push:2, call:2, cmp:1, jne:1, xor:1, inc:1, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb4fb9, 0x123d9f4, 0xfb4fae, 0xf31e3c, 0xfbc4c2

## Supported behavioral claims
A 15-instruction body over 47 retained bytes with 1 observed direct caller. Mnemonic profile: mov:3, push:2, call:2, cmp:1, jne:1, xor:1, inc:1, test:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x151e3c (FUN_00f31e3c), 0x1dc4c2 (FUN_00fbc4c2). Direct callers (sample): 0x11927c (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d4f8c; no runtime behavior is claimed.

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
00fb4f8c push ecx
00fb4f8d cmp byte ptr [0x129aa0e] 0
00fb4f94 jne 0xfb4fb9
00fb4f96 mov ecx dword ptr [0x126d8c8]
00fb4f9c xor eax eax
00fb4f9e inc eax
00fb4f9f mov dword ptr [0x123d9f4] eax
00fb4fa4 test ecx ecx
00fb4fa6 je 0xfb4fae
00fb4fa8 push eax
00fb4fa9 call 0xf31e3c
00fb4fae mov ecx dword ptr [0x12a1a50]
00fb4fb4 call 0xfbc4c2
00fb4fb9 pop ecx
00fb4fba ret
```

## Acceptance
The per-RVA result in [acceptance-t512.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t512.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-512` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
