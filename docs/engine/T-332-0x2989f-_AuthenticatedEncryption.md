# ~AuthenticatedEncryption (0x2989f)

- Ticket: T-332
- RVA: `0x2989f` / VA: `0xe0989f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 15 instructions
- Body SHA256: `546995a4cb599121828afe5953f589fc6a7a0b99d1b5278fd544d4c3f00c2fcb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x2989f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2989f.txt`

<!-- procedure-contracts: 0x2989f -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x2a1e27 (FUN_01081e27), 0x2a1e27 (FUN_01081e27)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_direct": 1}`
- Mnemonic profile: push:4, lea:4, call:3, mov:1, add:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe5458d, 0x1081e27, 0x1081e27, 0x1081e09

## Supported behavioral claims
This body a 15-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, lea:4, call:3, mov:1, add:1, pop:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_direct": 1}. Resolved callees (sample): 0x7458d (memset), 0x2a1e27 (FUN_01081e27), 0x2a1e27 (FUN_01081e27). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2989f; no runtime behavior is claimed.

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
00e0989f push esi
00e098a0 mov esi ecx
00e098a2 push 0x80
00e098a7 push 0
00e098a9 lea eax [esi + 0x1c8]
00e098af push eax
00e098b0 call 0xe5458d
00e098b5 add esp 0xc
00e098b8 lea ecx [esi + 0x140]
00e098be call 0x1081e27
00e098c3 lea ecx [esi + 0xb8]
00e098c9 call 0x1081e27
00e098ce lea ecx [esi + 8]
00e098d1 pop esi
00e098d2 jmp 0x1081e09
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
