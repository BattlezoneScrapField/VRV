# FUN_00e11dcd (0x31dcd)

- Ticket: T-330
- RVA: `0x31dcd` / VA: `0xe11dcd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 20 instructions
- Body SHA256: `bee68d036f7b1711b1ae3f98acd32d89b5c0c2882c698e17120423b4717b9a93`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x31dcd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31dcd.txt`

<!-- procedure-contracts: 0x31dcd -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:5, pop:5, mov:4, call:2, lea:1, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11380a8, 0x11335d4, 0xe11df4, 0xe52e8d

## Supported behavioral claims
This body a 20-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, pop:5, mov:4, call:2, lea:1, test:1, je:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31dcd; no runtime behavior is claimed.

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
00e11dcd push ebp
00e11dce mov ebp esp
00e11dd0 push esi
00e11dd1 mov esi ecx
00e11dd3 lea eax [esi + 4]
00e11dd6 mov dword ptr [esi] 0x11380a8
00e11ddc push eax
00e11ddd call dword ptr [0x11335d4]
00e11de3 test byte ptr [ebp + 8] 1
00e11de7 pop ecx
00e11de8 je 0xe11df4
00e11dea push 0xc
00e11dec push esi
00e11ded call 0xe52e8d
00e11df2 pop ecx
00e11df3 pop ecx
00e11df4 mov eax esi
00e11df6 pop esi
00e11df7 pop ebp
00e11df8 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
