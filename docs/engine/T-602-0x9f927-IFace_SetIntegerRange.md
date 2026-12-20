# IFace_SetIntegerRange (0x9f927)

- Ticket: T-602
- RVA: `0x9f927` / VA: `0xe7f927`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 12 instructions
- Body SHA256: `a9379c9b3ed089f3508034d3c9ba90a1e516a7f441c102e67b17791682d85d6f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9f927.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f927.txt`

<!-- procedure-contracts: 0x9f927 -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6), 0x3342a6 (FUN_011142a6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:3, mov:3, call:2, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x11135b6, 0xe7f943, 0x11142a6

## Supported behavioral claims
A 12-instruction body over 30 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, mov:3, call:2, test:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x3335b6 (FUN_011135b6), 0x3342a6 (FUN_011142a6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f927; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00e7f927 push ebp
00e7f928 mov ebp esp
00e7f92a mov ecx dword ptr [ebp + 8]
00e7f92d call 0x11135b6
00e7f932 test eax eax
00e7f934 je 0xe7f943
00e7f936 push dword ptr [ebp + 0x10]
00e7f939 mov ecx eax
00e7f93b push dword ptr [ebp + 0xc]
00e7f93e call 0x11142a6
00e7f943 pop ebp
00e7f944 ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
