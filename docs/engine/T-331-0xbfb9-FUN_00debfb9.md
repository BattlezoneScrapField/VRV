# FUN_00debfb9 (0xbfb9)

- Ticket: T-331
- RVA: `0xbfb9` / VA: `0xdebfb9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 16 instructions
- Body SHA256: `14dfc12ce3e7f7079c221cef231bb5537df952d5f50e6ec58d1ed199017093cd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xbfb9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbfb9.txt`

<!-- procedure-contracts: 0xbfb9 -->

## Observed static contract
- Direct callees observed: 0xa18e9 (FUN_00e818e9), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe818e9, 0xdebfd4, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xa18e9 (FUN_00e818e9), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbfb9; no runtime behavior is claimed.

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
00debfb9 push ebp
00debfba mov ebp esp
00debfbc push esi
00debfbd mov esi ecx
00debfbf call 0xe818e9
00debfc4 test byte ptr [ebp + 8] 1
00debfc8 je 0xdebfd4
00debfca push 0x18
00debfcc push esi
00debfcd call 0xe52e8d
00debfd2 pop ecx
00debfd3 pop ecx
00debfd4 mov eax esi
00debfd6 pop esi
00debfd7 pop ebp
00debfd8 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
