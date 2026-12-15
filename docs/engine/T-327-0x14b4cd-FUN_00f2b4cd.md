# FUN_00f2b4cd (0x14b4cd)

- Ticket: T-327
- RVA: `0x14b4cd` / VA: `0xf2b4cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 17 instructions
- Body SHA256: `fbb8aa24238c5384c4599ac96df431e26f102bccddb569aa313434ef2449f401`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x14b4cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14b4cd.txt`

<!-- procedure-contracts: 0x14b4cd -->

## Observed static contract
- Direct callees observed: 0x32dd5e (FUN_0110dd5e), 0x133058 (FUN_00f13058)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:6, pop:4, mov:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110dd5e, 0xf13058

## Supported behavioral claims
This body a 17-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, pop:4, mov:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x32dd5e (FUN_0110dd5e), 0x133058 (FUN_00f13058). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14b4cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00f2b4cd push ebp
00f2b4ce mov ebp esp
00f2b4d0 push esi
00f2b4d1 push dword ptr [ebp + 8]
00f2b4d4 mov esi ecx
00f2b4d6 push 0x14
00f2b4d8 pop edx
00f2b4d9 lea ecx [esi + 0x2750]
00f2b4df call 0x110dd5e
00f2b4e4 pop ecx
00f2b4e5 push dword ptr [ebp + 0xc]
00f2b4e8 mov ecx esi
00f2b4ea push eax
00f2b4eb call 0xf13058
00f2b4f0 pop esi
00f2b4f1 pop ebp
00f2b4f2 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
