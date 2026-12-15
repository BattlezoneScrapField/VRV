# FUN_00f4a5ee (0x16a5ee)

- Ticket: T-335
- RVA: `0x16a5ee` / VA: `0xf4a5ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 35 instructions
- Body SHA256: `3df641079d5d4d9b3e879e189be40f42ec7d365d92876be4a3390ca31d59fd81`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x16a5ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16a5ee.txt`

<!-- procedure-contracts: 0x16a5ee -->

## Observed static contract
- Direct callees observed: 0x16979a (FUN_00f4979a), 0x1e654 (FUN_00dfe654)
- Direct callers observed (1 total): 0x1d8ed (FUN_00dfd8d2)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, push:8, pop:5, test:3, je:3, call:2, add:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xf4979a, 0xf4a624, 0xf4a620, 0xdfe654, 0xf4a632, 0xf4a630

## Supported behavioral claims
This body a 35-instruction body over 73 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:8, pop:5, test:3, je:3, call:2, add:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x16979a (FUN_00f4979a), 0x1e654 (FUN_00dfe654). Direct callers (sample): 0x1d8ed (FUN_00dfd8d2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x16a5ee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00f4a5ee push ebp
00f4a5ef mov ebp esp
00f4a5f1 push ecx
00f4a5f2 push esi
00f4a5f3 push edi
00f4a5f4 push dword ptr [ebp + 8]
00f4a5f7 mov edx 0xf153e306
00f4a5fc mov edi ecx
00f4a5fe call 0xf4979a
00f4a603 pop ecx
00f4a604 test eax eax
00f4a606 je 0xf4a624
00f4a608 mov esi dword ptr [ebp + 0xc]
00f4a60b test esi esi
00f4a60d je 0xf4a620
00f4a60f push eax
00f4a610 push ecx
00f4a611 push dword ptr [ebp + 8]
00f4a614 mov ecx edi
00f4a616 call 0xdfe654
00f4a61b add esp 0xc
00f4a61e mov dword ptr [esi] eax
00f4a620 mov al 1
00f4a622 jmp 0xf4a632
00f4a624 mov ecx dword ptr [ebp + 0xc]
00f4a627 test ecx ecx
00f4a629 je 0xf4a630
00f4a62b mov eax dword ptr [ebp + 0x10]
00f4a62e mov dword ptr [ecx] eax
00f4a630 xor al al
00f4a632 pop edi
00f4a633 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
