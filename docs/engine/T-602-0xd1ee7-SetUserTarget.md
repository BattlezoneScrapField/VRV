# SetUserTarget (0xd1ee7)

- Ticket: T-602
- RVA: `0xd1ee7` / VA: `0xeb1ee7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 16 instructions
- Body SHA256: `a0e9d5cfdcd383539b12eda0317bfba44f4ee44fbcc2470afd9e50ae6d4ab44c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd1ee7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1ee7.txt`

<!-- procedure-contracts: 0xd1ee7 -->

## Observed static contract
- Direct callees observed: 0xe868 (FUN_00dee868), 0xb37d (FUN_00deb37d), 0x1568dc (FUN_00f368dc)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:3, call:3, pop:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdee868, 0xeb1f09, 0xdeb37d, 0xf368dc

## Supported behavioral claims
A 16-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:3, call:3, pop:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xe868 (FUN_00dee868), 0xb37d (FUN_00deb37d), 0x1568dc (FUN_00f368dc). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd1ee7; no runtime behavior is claimed.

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
00eb1ee7 push ebp
00eb1ee8 mov ebp esp
00eb1eea mov ecx dword ptr [ebp + 8]
00eb1eed push esi
00eb1eee call 0xdee868
00eb1ef3 mov esi eax
00eb1ef5 test esi esi
00eb1ef7 je 0xeb1f09
00eb1ef9 mov ecx dword ptr [ebp + 0xc]
00eb1efc call 0xdeb37d
00eb1f01 push eax
00eb1f02 mov ecx esi
00eb1f04 call 0xf368dc
00eb1f09 pop esi
00eb1f0a pop ebp
00eb1f0b ret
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
