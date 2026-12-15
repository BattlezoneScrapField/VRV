# FUN_00e3c7bb (0x5c7bb)

- Ticket: T-311
- RVA: `0x5c7bb` / VA: `0xe3c7bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 141 bytes, decoded 141 bytes, 60 instructions
- Body SHA256: `82c1365180ed7548f38b23381bbbe1a26cd4cf78f95bc7929cd3893fe182a1c8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-311-0x5c7bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5c7bb.txt`

<!-- procedure-contracts: 0x5c7bb -->

## Observed static contract
- Direct callees observed: 0x623a3 (FUN_00e423a3), 0x72e4c (__security_check_cookie)
- Direct callers observed (7 total): 0x5c1f6 (FUN_00e3c19b), 0x5c4bf (FUN_00e3c46b), 0x5f8ca (FUN_00e3f844), 0x613c1 (FUN_00e413a8), 0x61407 (FUN_00e413f0), 0x61428 (FUN_00e41411), 0x614c6 (FUN_00e41432)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:18, mov:18, call:4, pop:4, xor:3, add:3, je:2, lea:2, sub:1, cmp:1, jmp:1, test:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x123c034, 0xe3c823, 0x11335dc, 0xe423a3, 0xe3c839, 0xe3c839, 0xe52e4c

## Supported behavioral claims
This body a 60-instruction body over 141 retained bytes with 7 observed direct callers. Mnemonic profile: push:18, mov:18, call:4, pop:4, xor:3, add:3, je:2, lea:2. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x623a3 (FUN_00e423a3), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x5c1f6 (FUN_00e3c19b), 0x5c4bf (FUN_00e3c46b), 0x5f8ca (FUN_00e3f844), 0x613c1 (FUN_00e413a8), 0x61407 (FUN_00e413f0), 0x61428 (FUN_00e41411). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5c7bb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 60 instructions)
```asm
00e3c7bb push ebp
00e3c7bc mov ebp esp
00e3c7be sub esp 0x20
00e3c7c1 mov eax dword ptr [0x123c034]
00e3c7c6 xor eax ebp
00e3c7c8 mov dword ptr [ebp - 8] eax
00e3c7cb mov eax dword ptr [ebp + 0x10]
00e3c7ce push ebx
00e3c7cf mov ebx dword ptr [ebp + 8]
00e3c7d2 push esi
00e3c7d3 mov esi ecx
00e3c7d5 mov dword ptr [ebp - 0x1c] eax
00e3c7d8 xor ecx ecx
00e3c7da push edi
00e3c7db mov edi edx
00e3c7dd cmp dword ptr [esi + 0xc] ecx
00e3c7e0 je 0xe3c823
00e3c7e2 push 0x10
00e3c7e4 push ecx
00e3c7e5 lea eax [ebp - 0x18]
00e3c7e8 push eax
00e3c7e9 call dword ptr [0x11335dc]
00e3c7ef mov eax dword ptr [ebp + 0xc]
00e3c7f2 add esp 0xc
00e3c7f5 mov dword ptr [ebp - 0x10] eax
00e3c7f8 mov ecx esi
00e3c7fa mov eax dword ptr [ebp - 0x1c]
00e3c7fd mov dword ptr [ebp - 0xc] eax
00e3c800 lea eax [ebp - 0x18]
00e3c803 push 0x10
00e3c805 push 0
00e3c807 push 0
```

## Acceptance
The per-RVA result in [acceptance-t311.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t311.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-311` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
