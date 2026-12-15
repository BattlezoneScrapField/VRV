# FUN_00dfd9cf (0x1d9cf)

- Ticket: T-333
- RVA: `0x1d9cf` / VA: `0xdfd9cf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 17 instructions
- Body SHA256: `f7434fc28979536bb4aed0cdf52c5801289752ff0408c05508e95a2eddf8a85b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1d9cf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d9cf.txt`

<!-- procedure-contracts: 0x1d9cf -->

## Observed static contract
- Direct callees observed: 0x1327eb (FUN_00f127eb), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11a07d8, 0xf127eb, 0xdfd9f3, 0xe52e8d

## Supported behavioral claims
This body a 17-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1327eb (FUN_00f127eb), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d9cf; no runtime behavior is claimed.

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
00dfd9cf push ebp
00dfd9d0 mov ebp esp
00dfd9d2 push esi
00dfd9d3 mov esi ecx
00dfd9d5 mov dword ptr [esi] 0x11a07d8
00dfd9db call 0xf127eb
00dfd9e0 test byte ptr [ebp + 8] 1
00dfd9e4 je 0xdfd9f3
00dfd9e6 push 0x2760
00dfd9eb push esi
00dfd9ec call 0xe52e8d
00dfd9f1 pop ecx
00dfd9f2 pop ecx
00dfd9f3 mov eax esi
00dfd9f5 pop esi
00dfd9f6 pop ebp
00dfd9f7 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
