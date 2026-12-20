# IsInfo (0xd61cd)

- Ticket: T-605
- RVA: `0xd61cd` / VA: `0xeb61cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 20 instructions
- Body SHA256: `ae81dd1473568494998a257ef7459c3c6cd6a4b67ca01c6ced6ace5b084b7574`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd61cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd61cd.txt`

<!-- procedure-contracts: 0xd61cd -->

## Observed static contract
- Direct callees observed: 0x1a58ad (FUN_00f858ad)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: pop:4, push:3, mov:2, call:2, ret:2, test:1, je:1, add:1, neg:1, sbb:1, inc:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf858ad, 0xeb61f6, 0x1133908

## Supported behavioral claims
A 20-instruction body over 45 retained bytes with 0 observed direct callers. Mnemonic profile: pop:4, push:3, mov:2, call:2, ret:2, test:1, je:1, add:1, neg:1, sbb:1, inc:1, xor:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x1a58ad (FUN_00f858ad). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd61cd; no runtime behavior is claimed.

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
00eb61cd push ebp
00eb61ce mov ebp esp
00eb61d0 call 0xf858ad
00eb61d5 test eax eax
00eb61d7 je 0xeb61f6
00eb61d9 mov eax dword ptr [eax + 0x478]
00eb61df push dword ptr [ebp + 8]
00eb61e2 add eax 0x28
00eb61e5 push eax
00eb61e6 call dword ptr [0x1133908]
00eb61ec neg eax
00eb61ee pop ecx
00eb61ef sbb al al
00eb61f1 pop ecx
00eb61f2 inc al
00eb61f4 pop ebp
00eb61f5 ret
00eb61f6 xor al al
00eb61f8 pop ebp
00eb61f9 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
