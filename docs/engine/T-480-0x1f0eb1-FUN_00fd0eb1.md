# FUN_00fd0eb1 (0x1f0eb1)

- Ticket: T-480
- RVA: `0x1f0eb1` / VA: `0xfd0eb1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 16 instructions
- Body SHA256: `8a78a7b69245b5ce6edab02a062549b44228716fd3fdce7dd6ec4294badc5bbf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-480-0x1f0eb1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f0eb1.txt`

<!-- procedure-contracts: 0x1f0eb1 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (39 total): 0x12649 (unnamed), 0x19c0b (FUN_00df9bde), 0xd2c2b (GetTeamRelationship), 0xd2c39 (GetTeamRelationship), 0xd3de9 (StartAudio3D), 0xd4f40 (FindSoundEffect), 0xd4fab (StartSoundEffect), 0xe4624 (FUN_00ec4160)
- Branch census: `{"jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: test:3, je:3, mov:3, xor:2, ret:2, shr:1, cmp:1, cmove:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfd0ed7, 0xfd0ed7, 0xfd0ed7

## Supported behavioral claims
A 16-instruction body over 41 retained bytes with 39 observed direct callers. Mnemonic profile: test:3, je:3, mov:3, xor:2, ret:2, shr:1, cmp:1, cmove:1. Branch census: {"jumps_conditional": 3, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x12649 (unnamed), 0x19c0b (FUN_00df9bde), 0xd2c2b (GetTeamRelationship), 0xd2c39 (GetTeamRelationship), 0xd3de9 (StartAudio3D), 0xd4f40 (FindSoundEffect). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f0eb1; no runtime behavior is claimed.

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
00fd0eb1 test ecx ecx
00fd0eb3 je 0xfd0ed7
00fd0eb5 mov edx dword ptr [0xb690d30]
00fd0ebb test edx edx
00fd0ebd je 0xfd0ed7
00fd0ebf mov eax ecx
00fd0ec1 shr eax 0x14
00fd0ec4 mov edx dword ptr [edx + eax*4]
00fd0ec7 test edx edx
00fd0ec9 je 0xfd0ed7
00fd0ecb xor eax eax
00fd0ecd cmp dword ptr [edx + 0x2e0] ecx
00fd0ed3 cmove eax edx
00fd0ed6 ret
00fd0ed7 xor eax eax
00fd0ed9 ret
```

## Acceptance
The per-RVA result in [acceptance-t480.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t480.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-480` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
