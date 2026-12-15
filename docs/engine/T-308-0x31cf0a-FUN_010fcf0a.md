# FUN_010fcf0a (0x31cf0a)

- Ticket: T-308
- RVA: `0x31cf0a` / VA: `0x10fcf0a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 15 instructions
- Body SHA256: `0a6f9da5853473b8991c155d0f827046d06e6e39e90106a93c6d010f83fa869c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0x31cf0a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31cf0a.txt`

<!-- procedure-contracts: 0x31cf0a -->

## Observed static contract
- Direct callees observed: 0x326e78 (FUN_01106e78), 0x593ba (FUN_00e393ba), 0x16fb9 (FUN_00df6fb9)
- Direct callers observed (1 total): 0x31f641 (FUN_010fea33)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: push:5, call:3, mov:2, lea:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1106e78, 0xe393ba, 0xdf6fb9

## Supported behavioral claims
This body a 15-instruction body over 43 retained bytes with 1 observed direct callers. Mnemonic profile: push:5, call:3, mov:2, lea:2, pop:2, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x326e78 (FUN_01106e78), 0x593ba (FUN_00e393ba), 0x16fb9 (FUN_00df6fb9). Direct callers (sample): 0x31f641 (FUN_010fea33). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31cf0a; no runtime behavior is claimed.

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
010fcf0a push ebp
010fcf0b mov ebp esp
010fcf0d push esi
010fcf0e mov esi ecx
010fcf10 push esi
010fcf11 push dword ptr [ebp + 8]
010fcf14 call 0x1106e78
010fcf19 push eax
010fcf1a lea ecx [esi + 0x158]
010fcf20 call 0xe393ba
010fcf25 lea ecx [esi + 0x158]
010fcf2b call 0xdf6fb9
010fcf30 pop esi
010fcf31 pop ebp
010fcf32 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
