# FUN_00f2cd2e (0x14cd2e)

- Ticket: T-434
- RVA: `0x14cd2e` / VA: `0xf2cd2e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 20 instructions
- Body SHA256: `122dc237f028a8a61dfbabc0bc64e7875d268785c2bbd15c8b21a279b7964979`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-434-0x14cd2e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14cd2e.txt`

<!-- procedure-contracts: 0x14cd2e -->

## Observed static contract
- Direct callees observed: 0x153293 (FUN_00f33293)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:5, push:4, call:2, test:2, je:2, pop:2, jne:1, cmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf33293, 0xf2cd66, 0xf2cd66, 0xf2cd66

## Supported behavioral claims
This body a 20-instruction body over 61 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, call:2, test:2, je:2, pop:2, jne:1, cmp:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x153293 (FUN_00f33293). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14cd2e; no runtime behavior is claimed.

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
00f2cd2e push ebp
00f2cd2f mov ebp esp
00f2cd31 push esi
00f2cd32 push dword ptr [ebp + 8]
00f2cd35 mov esi ecx
00f2cd37 call 0xf33293
00f2cd3c mov eax dword ptr [esi + 0x2e8]
00f2cd42 test eax 0x400
00f2cd47 jne 0xf2cd66
00f2cd49 test eax 0x1000
00f2cd4e je 0xf2cd66
00f2cd50 cmp byte ptr [esi + 0x888] 0
00f2cd57 je 0xf2cd66
00f2cd59 mov eax dword ptr [esi]
00f2cd5b mov ecx esi
00f2cd5d push dword ptr [ebp + 8]
00f2cd60 call dword ptr [eax + 0x220]
00f2cd66 pop esi
00f2cd67 pop ebp
00f2cd68 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t434.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t434.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-434` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
