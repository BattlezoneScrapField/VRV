# GetCommanderTeam (0xda580)

- Ticket: T-605
- RVA: `0xda580` / VA: `0xeba580`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 15 instructions
- Body SHA256: `4ac6ee9a1b923a4e36055dce9cd75c3e2c935c808b8f8bb6c1a3cd3b1703e49a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda580.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda580.txt`

<!-- procedure-contracts: 0xda580 -->

## Observed static contract
- Direct callees observed: 0xd4965 (WhichTeamGroup)
- Direct callers observed (10 total): 0xb6f3e (FUN_00e96e91), 0xb6f99 (FUN_00e96e91), 0xba01f (FUN_00e99ddd), 0xba068 (FUN_00e99ddd), 0xbc704 (FUN_00e9c65a), 0xbc75f (FUN_00e9c65a), 0x139b9b (FUN_00f19959), 0x139be4 (FUN_00f19959)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:3, pop:3, push:2, ret:2, cmp:1, je:1, call:1, test:1, js:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeba5a2, 0xeb4965, 0xeba5a2, 0x117a060

## Supported behavioral claims
A 15-instruction body over 39 retained bytes with 10 observed direct callers. Mnemonic profile: mov:3, pop:3, push:2, ret:2, cmp:1, je:1, call:1, test:1, js:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0xd4965 (WhichTeamGroup). Direct callers (sample): 0xb6f3e (FUN_00e96e91), 0xb6f99 (FUN_00e96e91), 0xba01f (FUN_00e99ddd), 0xba068 (FUN_00e99ddd), 0xbc704 (FUN_00e9c65a), 0xbc75f (FUN_00e9c65a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xda580; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00eba580 push ebp
00eba581 mov ebp esp
00eba583 cmp byte ptr [0x129aa29] 0
00eba58a je 0xeba5a2
00eba58c push dword ptr [ebp + 8]
00eba58f call 0xeb4965
00eba594 pop ecx
00eba595 test eax eax
00eba597 js 0xeba5a2
00eba599 mov eax dword ptr [eax*4 + 0x117a060]
00eba5a0 pop ebp
00eba5a1 ret
00eba5a2 mov eax dword ptr [ebp + 8]
00eba5a5 pop ebp
00eba5a6 ret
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
