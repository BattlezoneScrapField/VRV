# FUN_00debaf9 (0xbaf9)

- Ticket: T-470
- RVA: `0xbaf9` / VA: `0xdebaf9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 29 instructions
- Body SHA256: `d695c1f72398b974c352755b7161d3e39b9a2a944f7a99ee91f8f54b41ec42cf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-470-0xbaf9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbaf9.txt`

<!-- procedure-contracts: 0xbaf9 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (45 total): 0xbbcc (FUN_00debb3d), 0xbc32 (FUN_00debb3d), 0xd558 (FUN_00ded3d5), 0xd5b1 (FUN_00ded3d5), 0xd631 (FUN_00ded3d5), 0xd84a (FUN_00ded79e), 0xd8b6 (FUN_00ded79e), 0x16d62 (FUN_00df6cb7)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, cmp:3, jne:3, push:2, jmp:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdebb13, 0xdebb25, 0xdebb33, 0xdebb30, 0xdebb33

## Supported behavioral claims
A 29-instruction body over 68 retained bytes with 45 observed direct callers. Mnemonic profile: mov:16, cmp:3, jne:3, push:2, jmp:2, pop:2, ret:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xbbcc (FUN_00debb3d), 0xbc32 (FUN_00debb3d), 0xd558 (FUN_00ded3d5), 0xd5b1 (FUN_00ded3d5), 0xd631 (FUN_00ded3d5), 0xd84a (FUN_00ded79e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbaf9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00debaf9 push ebp
00debafa mov ebp esp
00debafc mov edx dword ptr [ebp + 8]
00debaff push esi
00debb00 mov esi dword ptr [edx + 8]
00debb03 mov eax dword ptr [esi]
00debb05 mov dword ptr [edx + 8] eax
00debb08 mov eax dword ptr [esi]
00debb0a cmp byte ptr [eax + 0xd] 0
00debb0e jne 0xdebb13
00debb10 mov dword ptr [eax + 4] edx
00debb13 mov eax dword ptr [edx + 4]
00debb16 mov dword ptr [esi + 4] eax
00debb19 mov eax dword ptr [ecx]
00debb1b cmp edx dword ptr [eax + 4]
00debb1e jne 0xdebb25
00debb20 mov dword ptr [eax + 4] esi
00debb23 jmp 0xdebb33
00debb25 mov eax dword ptr [edx + 4]
00debb28 cmp edx dword ptr [eax]
00debb2a jne 0xdebb30
00debb2c mov dword ptr [eax] esi
00debb2e jmp 0xdebb33
00debb30 mov dword ptr [eax + 8] esi
00debb33 mov dword ptr [esi] edx
00debb35 mov dword ptr [edx + 4] esi
00debb38 pop esi
00debb39 pop ebp
00debb3a ret 4
```

## Acceptance
The per-RVA result in [acceptance-t470.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t470.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-470` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
