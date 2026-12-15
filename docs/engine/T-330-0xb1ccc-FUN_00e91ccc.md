# FUN_00e91ccc (0xb1ccc)

- Ticket: T-330
- RVA: `0xb1ccc` / VA: `0xe91ccc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 114 bytes, decoded 114 bytes, 46 instructions
- Body SHA256: `add986123941098a3553b1439783b93247eb48e668eb13bebb28dec5c33f275b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xb1ccc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb1ccc.txt`

<!-- procedure-contracts: 0xb1ccc -->

## Observed static contract
- Direct callees observed: 0xb13ad (FUN_00e913ad), 0xb16c5 (FUN_00e916c5), 0xe7bab (FUN_00ec7bab), 0xb188c (FUN_00e9188c), 0xb1b60 (FUN_00e91b60)
- Direct callers observed (1 total): 0xb21f0 (FUN_00e921c5)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 5, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:10, push:8, sub:5, call:5, je:4, jmp:4, pop:3, and:1, xor:1, add:1, rep stosd:1, dec:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe91d30, 0xe91d25, 0xe91d1c, 0xe91d11, 0xe91d39, 0xe913ad, 0xe91d39, 0xe916c5

## Supported behavioral claims
This body a 46-instruction body over 114 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:8, sub:5, call:5, je:4, jmp:4, pop:3, and:1. Branch census: {"calls_direct": 5, "jumps_conditional": 5, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xb13ad (FUN_00e913ad), 0xb16c5 (FUN_00e916c5), 0xe7bab (FUN_00ec7bab), 0xb188c (FUN_00e9188c), 0xb1b60 (FUN_00e91b60). Direct callers (sample): 0xb21f0 (FUN_00e921c5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb1ccc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00e91ccc push ebp
00e91ccd mov ebp esp
00e91ccf and esp 0xfffffff8
00e91cd2 push ecx
00e91cd3 mov edx ecx
00e91cd5 xor eax eax
00e91cd7 push edi
00e91cd8 push 6
00e91cda pop ecx
00e91cdb mov edi dword ptr [edx + 0x14]
00e91cde add edi 0x710
00e91ce4 rep stosd dword ptr es:[edi] eax
00e91ce6 mov eax dword ptr [edx + 0x11c]
00e91cec sub eax 1
00e91cef je 0xe91d30
00e91cf1 sub eax 1
00e91cf4 je 0xe91d25
00e91cf6 sub eax 4
00e91cf9 je 0xe91d1c
00e91cfb dec eax
00e91cfc sub eax 1
00e91cff je 0xe91d11
00e91d01 sub eax 1
00e91d04 jne 0xe91d39
00e91d06 push 1
00e91d08 mov ecx edx
00e91d0a call 0xe913ad
00e91d0f jmp 0xe91d39
00e91d11 push 1
00e91d13 mov ecx edx
00e91d15 call 0xe916c5
00e91d1a jmp 0xe91d39
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
