# FUN_00e8abb0 (0xaabb0)

- Ticket: T-328
- RVA: `0xaabb0` / VA: `0xe8abb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 413 bytes, decoded 413 bytes, 109 instructions
- Body SHA256: `c3cf0de64c66eaa354eaef8b3b6c95bbd795fd6d44a54f15544f5df2ee8a3d5a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0xaabb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaabb0.txt`

<!-- procedure-contracts: 0xaabb0 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xe7cbc (FUN_00ec7cbc), 0x1143d (FUN_00df143d), 0xe7a34 (FUN_00ec7a34)
- Direct callers observed (2 total): 0xab9fa (unnamed), 0xabcbb (FUN_00e8bc83)
- Branch census: `{"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 22, "jumps_direct": 7, "returns": 1}`
- Mnemonic profile: mov:24, je:13, cmp:12, push:7, call:7, pop:7, jmp:7, movss:5, jle:4, comiss:4, sub:3, test:3
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 1
- Image immediates referenced: 0xe8ad37, 0xe8ad2a, 0xe8ad46, 0xdeb37d, 0xe8ac71, 0xe8ac71, 0xe8ac71, 0xdeabb1

## Supported behavioral claims
This body a 109-instruction body over 413 retained bytes with 2 observed direct callers. Mnemonic profile: mov:24, je:13, cmp:12, push:7, call:7, pop:7, jmp:7, movss:5. Branch census: {"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 22, "jumps_direct": 7, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xe7cbc (FUN_00ec7cbc), 0x1143d (FUN_00df143d), 0xe7a34 (FUN_00ec7a34). Direct callers (sample): 0xab9fa (unnamed), 0xabcbb (FUN_00e8bc83). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xaabb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 109 instructions)
```asm
00e8abb0 push ebp
00e8abb1 mov ebp esp
00e8abb3 mov eax dword ptr [ebp + 8]
00e8abb6 push ebx
00e8abb7 push esi
00e8abb8 push edi
00e8abb9 mov edi ecx
00e8abbb sub eax 0
00e8abbe je 0xe8ad37
00e8abc4 sub eax 1
00e8abc7 je 0xe8ad2a
00e8abcd sub eax 1
00e8abd0 jne 0xe8ad46
00e8abd6 mov ecx dword ptr [edi + 0x120]
00e8abdc call 0xdeb37d
00e8abe1 mov dword ptr [edi + 0xb4] eax
00e8abe7 test eax eax
00e8abe9 je 0xe8ac71
00e8abef mov ecx dword ptr [eax + 0x47c]
00e8abf5 test ecx ecx
00e8abf7 je 0xe8ac71
00e8abf9 mov eax dword ptr [ecx]
00e8abfb call dword ptr [eax + 0x38]
00e8abfe mov ebx eax
00e8ac00 test ebx ebx
00e8ac02 je 0xe8ac71
00e8ac04 mov ecx dword ptr [edi + 0xb4]
00e8ac0a call 0xdeabb1
00e8ac0f mov ecx dword ptr [edi + 0x14]
00e8ac12 lea esi [eax + 0x30]
00e8ac15 call 0xdeabb1
00e8ac1a cmp byte ptr [edi + 0x168] 0
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
