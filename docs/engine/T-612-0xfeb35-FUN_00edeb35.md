# FUN_00edeb35 (0xfeb35)

- Ticket: T-612
- RVA: `0xfeb35` / VA: `0xedeb35`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 5 instructions
- Body SHA256: `2cf72cb912ef8509da10d43c7ed2c1973da67c7c2f89a1d00d1f71f7ecd1bbf6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-612-0xfeb35.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfeb35.txt`

<!-- procedure-contracts: 0xfeb35 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0xff68b (FUN_00edf1b3), 0x100a16 (unnamed), 0x101342 (FUN_00ee129b)
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: mov:4, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xedea00

## Supported behavioral claims
A 5-instruction body over 26 retained bytes with 3 observed direct callers. Mnemonic profile: mov:4, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): 0xff68b (FUN_00edf1b3), 0x100a16 (unnamed), 0x101342 (FUN_00ee129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfeb35; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 5 instructions)
```asm
00edeb35 mov eax dword ptr [0x12a2ec0]
00edeb3a mov byte ptr [eax + 0xe] 1
00edeb3e mov byte ptr [eax + 0xd06] cl
00edeb44 mov byte ptr [eax + 0x20c4] cl
00edeb4a jmp 0xedea00
```

## Acceptance
The per-RVA result in [acceptance-t612.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t612.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-612` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
