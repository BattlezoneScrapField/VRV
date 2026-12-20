# FUN_00e9ee7f (0xbee7f)

- Ticket: T-639
- RVA: `0xbee7f` / VA: `0xe9ee7f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 11 instructions
- Body SHA256: `ad8be469d7543d8aeb500d025431ab8932b209cc13f1469983a0d414c320d49c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-639-0xbee7f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbee7f.txt`

<!-- procedure-contracts: 0xbee7f -->

## Observed static contract
- Direct callees observed: 0x146b6d (FUN_00f26b6d), 0xbe8cd (FUN_00e9e8cd)
- Direct callers observed (1 total): 0xcd61d (FUN_00ead61a)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:3, mov:2, call:2, lea:2, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf26b6d, 0xe9e8cd

## Supported behavioral claims
A 11-instruction body over 28 retained bytes with 1 observed direct caller. Mnemonic profile: push:3, mov:2, call:2, lea:2, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x146b6d (FUN_00f26b6d), 0xbe8cd (FUN_00e9e8cd). Direct callers (sample): 0xcd61d (FUN_00ead61a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbee7f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00e9ee7f push esi
00e9ee80 mov esi ecx
00e9ee82 call 0xf26b6d
00e9ee87 lea eax [esi + 0x70]
00e9ee8a mov ecx esi
00e9ee8c push eax
00e9ee8d lea eax [esi + 0x80]
00e9ee93 push eax
00e9ee94 call 0xe9e8cd
00e9ee99 pop esi
00e9ee9a ret
```

## Acceptance
The per-RVA result in [acceptance-t639.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t639.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-639` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
