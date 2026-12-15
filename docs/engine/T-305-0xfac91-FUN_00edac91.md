# FUN_00edac91 (0xfac91)

- Ticket: T-305
- RVA: `0xfac91` / VA: `0xedac91`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 376 bytes, decoded 376 bytes, 79 instructions
- Body SHA256: `e2ad4c70f3906e675e3ef40ca2892b70bd0d5b852b5d65b7d068fcb7b0bd6e18`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-305-0xfac91.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfac91.txt`

<!-- procedure-contracts: 0xfac91 -->

## Observed static contract
- Direct callees observed: 0x2c2310 (FUN_010a2310), 0x2c2310 (FUN_010a2310), 0x2c2310 (FUN_010a2310), 0x2c2310 (FUN_010a2310), 0x33727f (FUN_0111727f), 0x3372a0 (FUN_011172a0), 0x2cb560 (FUN_010ab560), 0x2cc100 (FUN_010ac100)
- Direct callers observed (5 total): 0x6cae8 (FUN_00e4c6a2), 0x6d0c5 (FUN_00e4c6a2), 0x6dea2 (FUN_00e4c6a2), 0x6f63d (FUN_00e4c6a2), 0xfab8b (FUN_00edaa99)
- Branch census: `{"calls_direct": 8, "jumps_indirect": 1}`
- Mnemonic profile: push:25, movss:16, mov:10, call:8, mulss:6, and:4, xor:3, add:2, divss:2, addss:1, xorps:1, jmp:1
- SSE/FPU mnemonics: addss, divss, movss, mulss
- Stack memory operands: 0
- Image immediates referenced: 0x10a2310, 0x10a2310, 0x10a2310, 0x1192738, 0x10a2310, 0x11fd554, 0x11fd70c, 0x111727f

## Supported behavioral claims
This body a 79-instruction body over 376 retained bytes with 5 observed direct callers. Mnemonic profile: push:25, movss:16, mov:10, call:8, mulss:6, and:4, xor:3, add:2. Branch census: {"calls_direct": 8, "jumps_indirect": 1}. Resolved callees (sample): 0x2c2310 (FUN_010a2310), 0x2c2310 (FUN_010a2310), 0x2c2310 (FUN_010a2310), 0x2c2310 (FUN_010a2310), 0x33727f (FUN_0111727f), 0x3372a0 (FUN_011172a0). Direct callers (sample): 0x6cae8 (FUN_00e4c6a2), 0x6d0c5 (FUN_00e4c6a2), 0x6dea2 (FUN_00e4c6a2), 0x6f63d (FUN_00e4c6a2), 0xfab8b (FUN_00edaa99). SSE/FPU mnemonics: addss, divss, movss, mulss. These are static observations from the retained linear decode of 0xfac91; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 79 instructions)
```asm
00edac91 xor eax eax
00edac93 push eax
00edac94 push -1
00edac96 push 0x5b
00edac98 push 0x629f484
00edac9d push eax
00edac9e push eax
00edac9f call 0x10a2310
00edaca4 push 0
00edaca6 push -1
00edaca8 push 0x5b
00edacaa push 0x629f4ac
00edacaf push 0
00edacb1 push 0
00edacb3 mov dword ptr [0x65ee444] eax
00edacb8 call 0x10a2310
00edacbd mov dword ptr [0x65ee49c] eax
00edacc2 xor eax eax
00edacc4 push eax
00edacc5 push -1
00edacc7 push 0x5b
00edacc9 push 0x126aef0
00edacce push eax
00edaccf push eax
00edacd0 call 0x10a2310
00edacd5 add esp 0x48
00edacd8 mov dword ptr [0x126af10] eax
00edacdd xor eax eax
00edacdf push eax
00edace0 push -1
00edace2 push 0x5b
00edace4 push 0x1192738
```

## Acceptance
The per-RVA result in [acceptance-t305.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t305.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-305` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
