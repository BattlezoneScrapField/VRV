# FUN_00e7c4cc (0x9c4cc)

- Ticket: T-326
- RVA: `0x9c4cc` / VA: `0xe7c4cc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 80 bytes, decoded 80 bytes, 30 instructions
- Body SHA256: `6a228029cda90f3a9935d9443efa7ea2d0ffe0da80eab170701471cc591eedd0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x9c4cc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9c4cc.txt`

<!-- procedure-contracts: 0x9c4cc -->

## Observed static contract
- Direct callees observed: 0x32f78a (FUN_0110f78a), 0xb23e (FUN_00deb23e), 0x32f7af (FUN_0110f7af)
- Direct callers observed (3 total): 0x9c65c (FUN_00e7c5e1), 0x9c6eb (FUN_00e7c5e1), 0x9ca4f (FUN_00e7ca00)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:12, mov:5, call:4, pop:3, add:2, cmp:1, jne:1, ret:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe7c4ef, 0x11ccfe4, 0x11784d4, 0x110f78a, 0xdeb23e, 0x117855c, 0x110f7af

## Supported behavioral claims
This body a 30-instruction body over 80 retained bytes with 3 observed direct callers. Mnemonic profile: push:12, mov:5, call:4, pop:3, add:2, cmp:1, jne:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32f78a (FUN_0110f78a), 0xb23e (FUN_00deb23e), 0x32f7af (FUN_0110f7af). Direct callers (sample): 0x9c65c (FUN_00e7c5e1), 0x9c6eb (FUN_00e7c5e1), 0x9ca4f (FUN_00e7ca00). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9c4cc; no runtime behavior is claimed.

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
00e7c4cc push ebp
00e7c4cd mov ebp esp
00e7c4cf push esi
00e7c4d0 mov esi ecx
00e7c4d2 push edi
00e7c4d3 mov edi dword ptr [ebp + 0xc]
00e7c4d6 push edi
00e7c4d7 mov ecx dword ptr [esi + 0x64]
00e7c4da push dword ptr [ebp + 8]
00e7c4dd mov eax dword ptr [ecx]
00e7c4df call dword ptr [eax + 0xc]
00e7c4e2 cmp eax edi
00e7c4e4 jne 0xe7c4ef
00e7c4e6 add dword ptr [esi + 0x6c] edi
00e7c4e9 pop edi
00e7c4ea pop esi
00e7c4eb pop ebp
00e7c4ec ret 8
00e7c4ef push 7
00e7c4f1 push 0x11ccfe4
00e7c4f6 push 0xc7
00e7c4fb push 0x11784d4
00e7c500 call 0x110f78a
00e7c505 add esp 0x10
00e7c508 lea ecx [esi + 0xc]
00e7c50b call 0xdeb23e
00e7c510 push eax
00e7c511 push edi
00e7c512 push 0x117855c
00e7c517 call 0x110f7af
```

## Acceptance
The per-RVA result in [acceptance-t326.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t326.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-326` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
