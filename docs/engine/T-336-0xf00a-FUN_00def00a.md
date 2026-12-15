# FUN_00def00a (0xf00a)

- Ticket: T-336
- RVA: `0xf00a` / VA: `0xdef00a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 30 instructions
- Body SHA256: `3ac887400f6d604543a35c6b2d06e25f25f19dcada0ad8e4a03f1096d9fd5e6f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xf00a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf00a.txt`

<!-- procedure-contracts: 0xf00a -->

## Observed static contract
- Direct callees observed: 0xcbd8 (FUN_00decbd8)
- Direct callers observed (3 total): 0xc029c (FUN_00ea01ff), 0xc0459 (FUN_00ea03b9), 0xc050a (FUN_00ea0467)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:10, push:9, pop:3, call:2, sub:1, cmp:1, jae:1, inc:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdecbd8, 0xdef042, 0x1185d8c, 0x1133360

## Supported behavioral claims
This body a 30-instruction body over 72 retained bytes with 3 observed direct callers. Mnemonic profile: mov:10, push:9, pop:3, call:2, sub:1, cmp:1, jae:1, inc:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xcbd8 (FUN_00decbd8). Direct callers (sample): 0xc029c (FUN_00ea01ff), 0xc0459 (FUN_00ea03b9), 0xc050a (FUN_00ea0467). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf00a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00def00a push ebp
00def00b mov ebp esp
00def00d push ecx
00def00e push ebx
00def00f push esi
00def010 mov esi dword ptr [0x126ab54]
00def016 push edi
00def017 push dword ptr [ebp + 8]
00def01a mov edi dword ptr [esi]
00def01c mov ebx dword ptr [edi + 4]
00def01f push ebx
00def020 push edi
00def021 call 0xdecbd8
00def026 mov edx eax
00def028 mov ecx 0x15555554
00def02d mov eax dword ptr [esi + 4]
00def030 sub ecx eax
00def032 cmp ecx 1
00def035 jae 0xdef042
00def037 push 0x1185d8c
00def03c call dword ptr [0x1133360]
00def042 inc eax
00def043 mov dword ptr [esi + 4] eax
00def046 mov dword ptr [edi + 4] edx
00def049 pop edi
00def04a pop esi
00def04b mov dword ptr [ebx] edx
00def04d pop ebx
00def04e leave
00def04f ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
