# BuildEmptyCraftNear (0xd4812)

- Ticket: T-604
- RVA: `0xd4812` / VA: `0xeb4812`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 183 bytes, decoded 183 bytes, 58 instructions
- Body SHA256: `84c2ccf739fe75c4c36dbe31e2444610c18d65dc0c7b1eb96a47623f550d4c5b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4812.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4812.txt`

<!-- procedure-contracts: 0xd4812 -->

## Observed static contract
- Direct callees observed: 0x15cc6c (FUN_00f3cc6c), 0xd67d8 (GetPosition2), 0xda2a9 (GetPositionNear), 0xd9aae (BuildObject), 0xd4c5d (SetRandomHeadingAngle), 0xd5c59 (SetNoScrapFlagByHandle), 0xd4b82 (MakeInert), 0xd6b95 (RemovePilotAI)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:12, movss:10, call:8, mov:6, pop:6, lea:3, sub:2, je:2, cmp:2, and:1, test:1, add:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 15
- Image immediates referenced: 0xf3cc6c, 0xeb48c2, 0xeb48c2, 0xeb67d8, 0xeba2a9, 0xeb9aae, 0xeb4c5d, 0xeb5c59

## Supported behavioral claims
A 58-instruction body over 183 retained bytes with 0 observed direct callers. Mnemonic profile: push:12, movss:10, call:8, mov:6, pop:6, lea:3, sub:2, je:2, cmp:2, and:1, test:1, add:1. Branch census: {"calls_direct": 8, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x15cc6c (FUN_00f3cc6c), 0xd67d8 (GetPosition2), 0xda2a9 (GetPositionNear), 0xd9aae (BuildObject), 0xd4c5d (SetRandomHeadingAngle), 0xd5c59 (SetNoScrapFlagByHandle). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd4812; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 58 instructions)
```asm
00eb4812 push ebp
00eb4813 mov ebp esp
00eb4815 and esp 0xfffffff8
00eb4818 mov ecx dword ptr [ebp + 0xc]
00eb481b sub esp 0xc
00eb481e push esi
00eb481f call 0xf3cc6c
00eb4824 test eax eax
00eb4826 je 0xeb48c2
00eb482c cmp dword ptr [eax + 0x18] 5
00eb4830 je 0xeb48c2
00eb4836 lea eax [esp + 4]
00eb483a push eax
00eb483b push dword ptr [ebp + 8]
00eb483e call 0xeb67d8
00eb4843 movss xmm0 dword ptr [ebp + 0x18]
00eb4848 movss dword ptr [esp + 4] xmm0
00eb484e movss xmm0 dword ptr [ebp + 0x14]
00eb4853 movss dword ptr [esp] xmm0
00eb4858 sub esp 0xc
00eb485b movss xmm0 dword ptr [esp + 0x18]
00eb4861 mov eax esp
00eb4863 movss dword ptr [eax] xmm0
00eb4867 movss xmm0 dword ptr [esp + 0x1c]
00eb486d movss dword ptr [eax + 4] xmm0
00eb4872 movss xmm0 dword ptr [esp + 0x20]
00eb4878 movss dword ptr [eax + 8] xmm0
00eb487d lea eax [esp + 0x18]
00eb4881 push eax
00eb4882 call 0xeba2a9
00eb4887 lea eax [esp + 0x1c]
00eb488b push eax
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
