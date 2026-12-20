# WhichTeamGroup (0xd4965)

- Ticket: T-604
- RVA: `0xd4965` / VA: `0xeb4965`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 14 instructions
- Body SHA256: `a12ccd8312b0ecb202176c4326ea8256a5938f7074df214b81ac0eb9dcb75f8e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4965.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4965.txt`

<!-- procedure-contracts: 0xd4965 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0xd48d8 (GetLastAlliedTeam), 0xd48ff (GetFirstAlliedTeam), 0xda58f (GetCommanderTeam)
- Branch census: `{"jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:3, cmp:3, jl:2, push:1, xor:1, jle:1, inc:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x117a060, 0xeb497f, 0x117a050, 0xeb498a, 0xeb496d

## Supported behavioral claims
A 14-instruction body over 39 retained bytes with 3 observed direct callers. Mnemonic profile: mov:3, cmp:3, jl:2, push:1, xor:1, jle:1, inc:1, pop:1, ret:1. Branch census: {"jumps_conditional": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xd48d8 (GetLastAlliedTeam), 0xd48ff (GetFirstAlliedTeam), 0xda58f (GetCommanderTeam). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4965; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb4965 push ebp
00eb4966 mov ebp esp
00eb4968 mov ecx dword ptr [ebp + 8]
00eb496b xor eax eax
00eb496d cmp ecx dword ptr [eax*4 + 0x117a060]
00eb4974 jl 0xeb497f
00eb4976 cmp ecx dword ptr [eax*4 + 0x117a050]
00eb497d jle 0xeb498a
00eb497f inc eax
00eb4980 cmp eax 2
00eb4983 jl 0xeb496d
00eb4985 mov eax 0xa5a5a5a5
00eb498a pop ebp
00eb498b ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
