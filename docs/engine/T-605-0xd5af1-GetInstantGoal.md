# GetInstantGoal (0xd5af1)

- Ticket: T-605
- RVA: `0xd5af1` / VA: `0xeb5af1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 6 instructions
- Body SHA256: `8a8bcb86153c503358261435032ff42f216a6c5e275f78379c3defcbe2ef609a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5af1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5af1.txt`

<!-- procedure-contracts: 0xd5af1 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:1, xor:1, inc:1, test:1, cmovs:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d58c

## Supported behavioral claims
A 6-instruction body over 14 retained bytes with 0 observed direct callers. Mnemonic profile: mov:1, xor:1, inc:1, test:1, cmovs:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5af1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00eb5af1 mov eax dword ptr [0x123d58c]
00eb5af6 xor ecx ecx
00eb5af8 inc ecx
00eb5af9 test eax eax
00eb5afb cmovs eax ecx
00eb5afe ret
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
