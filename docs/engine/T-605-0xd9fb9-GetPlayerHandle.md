# GetPlayerHandle (0xd9fb9)

- Ticket: T-605
- RVA: `0xd9fb9` / VA: `0xeb9fb9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 12 instructions
- Body SHA256: `6a9b9d3b3254a03ff704585ec4833969ebe5813fe77587d6d1c2aa4fc564687c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd9fb9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9fb9.txt`

<!-- procedure-contracts: 0xd9fb9 -->

## Observed static contract
- Direct callees observed: 0xe868 (FUN_00dee868)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, je:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdee868, 0xeb9fd0

## Supported behavioral claims
A 12-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, je:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xe868 (FUN_00dee868). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd9fb9; no runtime behavior is claimed.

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
00eb9fb9 push ebp
00eb9fba mov ebp esp
00eb9fbc mov ecx dword ptr [ebp + 8]
00eb9fbf call 0xdee868
00eb9fc4 test eax eax
00eb9fc6 je 0xeb9fd0
00eb9fc8 mov eax dword ptr [eax + 0x2e0]
00eb9fce pop ebp
00eb9fcf ret
00eb9fd0 xor eax eax
00eb9fd2 pop ebp
00eb9fd3 ret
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
