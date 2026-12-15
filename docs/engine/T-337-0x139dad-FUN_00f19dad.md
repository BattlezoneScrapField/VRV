# FUN_00f19dad (0x139dad)

- Ticket: T-337
- RVA: `0x139dad` / VA: `0xf19dad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 16 instructions
- Body SHA256: `72a93e46d6e4e9cf1fa730b476f2307b6395f624d15cc8be2ecd6d4d34f39ba2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x139dad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x139dad.txt`

<!-- procedure-contracts: 0x139dad -->

## Observed static contract
- Direct callees observed: 0x138b2a (FUN_00f18b2a), 0x160b6b (FUN_00f40b6b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:4, mov:3, call:2, pop:2, test:1, jne:1, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf19dd0, 0xf19dd0, 0xf18b2a, 0xf40b6b

## Supported behavioral claims
This body a 16-instruction body over 50 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:3, call:2, pop:2, test:1, jne:1, cmp:1, je:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x138b2a (FUN_00f18b2a), 0x160b6b (FUN_00f40b6b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x139dad; no runtime behavior is claimed.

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
00f19dad push ebp
00f19dae mov ebp esp
00f19db0 push esi
00f19db1 mov esi ecx
00f19db3 test dword ptr [esi + 0x2e8] 0x400
00f19dbd jne 0xf19dd0
00f19dbf cmp byte ptr [esi + 0x949] 0
00f19dc6 je 0xf19dd0
00f19dc8 push dword ptr [ebp + 8]
00f19dcb call 0xf18b2a
00f19dd0 push dword ptr [ebp + 8]
00f19dd3 mov ecx esi
00f19dd5 call 0xf40b6b
00f19dda pop esi
00f19ddb pop ebp
00f19ddc ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
