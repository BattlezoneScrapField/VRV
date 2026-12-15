# FUN_00fdacd7 (0x1facd7)

- Ticket: T-338
- RVA: `0x1facd7` / VA: `0xfdacd7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 16 instructions
- Body SHA256: `e7bdc4a545822bada8517afc2dc4b8222a80e928d24c8a34dbdb1ab6c26acd0a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1facd7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1facd7.txt`

<!-- procedure-contracts: 0x1facd7 -->

## Observed static contract
- Direct callees observed: 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110dd5e, 0xfe52f6

## Supported behavioral claims
This body a 16-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1facd7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00fdacd7 push ebp
00fdacd8 mov ebp esp
00fdacda push esi
00fdacdb push dword ptr [ebp + 8]
00fdacde mov esi ecx
00fdace0 mov edx 0xa0
00fdace5 lea ecx [esi + 0x730]
00fdaceb call 0x110dd5e
00fdacf0 pop ecx
00fdacf1 push dword ptr [ebp + 0xc]
00fdacf4 mov ecx esi
00fdacf6 push eax
00fdacf7 call 0xfe52f6
00fdacfc pop esi
00fdacfd pop ebp
00fdacfe ret 8
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
