# FUN_00e1acde (0x3acde)

- Ticket: T-330
- RVA: `0x3acde` / VA: `0xe1acde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 24 instructions
- Body SHA256: `1860bf56e4c20cd3db3782f05cfb477276ce55100bf57fdbcca3c8a82294b7c6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x3acde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3acde.txt`

<!-- procedure-contracts: 0x3acde -->

## Observed static contract
- Direct callees observed: 0x3acde (FUN_00e1acde), 0xb26e (FUN_00deb26e)
- Direct callers observed (2 total): 0x3aa31 (FUN_00e1aa09), 0x3acf6 (FUN_00e1acde)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:6, mov:6, pop:5, cmp:2, call:2, jne:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe1ad0f, 0xe1acde, 0xdeb26e, 0xe1acee

## Supported behavioral claims
This body a 24-instruction body over 55 retained bytes with 2 observed direct callers. Mnemonic profile: push:6, mov:6, pop:5, cmp:2, call:2, jne:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x3acde (FUN_00e1acde), 0xb26e (FUN_00deb26e). Direct callers (sample): 0x3aa31 (FUN_00e1aa09), 0x3acf6 (FUN_00e1acde). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3acde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00e1acde push ebp
00e1acdf mov ebp esp
00e1ace1 push esi
00e1ace2 push edi
00e1ace3 mov edi dword ptr [ebp + 8]
00e1ace6 mov esi edi
00e1ace8 cmp byte ptr [edi + 0xd] 0
00e1acec jne 0xe1ad0f
00e1acee push dword ptr [esi + 8]
00e1acf1 mov ecx 0x16bbad4
00e1acf6 call 0xe1acde
00e1acfb mov esi dword ptr [esi]
00e1acfd push 0x18
00e1acff push edi
00e1ad00 call 0xdeb26e
00e1ad05 cmp byte ptr [esi + 0xd] 0
00e1ad09 mov edi esi
00e1ad0b pop ecx
00e1ad0c pop ecx
00e1ad0d je 0xe1acee
00e1ad0f pop edi
00e1ad10 pop esi
00e1ad11 pop ebp
00e1ad12 ret 4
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
