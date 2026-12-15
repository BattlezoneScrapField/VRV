# FUN_00e3a0ee (0x5a0ee)

- Ticket: T-333
- RVA: `0x5a0ee` / VA: `0xe3a0ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 176 bytes, decoded 176 bytes, 70 instructions
- Body SHA256: `4eaa7aec970ad23aeb474c686f569a2de66941cdd5ed117a7ffa720beceb2cc0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x5a0ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5a0ee.txt`

<!-- procedure-contracts: 0x5a0ee -->

## Observed static contract
- Direct callees observed: 0x5a1ed (FUN_00e3a1ed), 0x72e5d (FUN_00e52e5d), 0x72e5d (FUN_00e52e5d)
- Direct callers observed (1 total): 0x326763 (FUN_01106607)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:37, push:6, pop:6, xor:4, call:3, jmp:3, test:2, jne:2, cmp:2, inc:1, and:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0xe3a1ed, 0xe3a12e, 0xe52e5d, 0xe3a195, 0xe52e5d, 0xe3a163, 0xe3a15c, 0xe3a197

## Supported behavioral claims
This body a 70-instruction body over 176 retained bytes with 1 observed direct callers. Mnemonic profile: mov:37, push:6, pop:6, xor:4, call:3, jmp:3, test:2, jne:2. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x5a1ed (FUN_00e3a1ed), 0x72e5d (FUN_00e52e5d), 0x72e5d (FUN_00e52e5d). Direct callers (sample): 0x326763 (FUN_01106607). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5a0ee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 70 instructions)
```asm
00e3a0ee push ebp
00e3a0ef mov ebp esp
00e3a0f1 push ebx
00e3a0f2 push esi
00e3a0f3 push edi
00e3a0f4 mov edi dword ptr [ebp + 8]
00e3a0f7 push edi
00e3a0f8 call 0xe3a1ed
00e3a0fd inc dword ptr [0xb642004]
00e3a103 mov esi eax
00e3a105 push 0x14
00e3a107 test esi esi
00e3a109 jne 0xe3a12e
00e3a10b call 0xe52e5d
00e3a110 pop ecx
00e3a111 mov ecx dword ptr [ebp + 0xc]
00e3a114 mov dword ptr [ebp + 8] eax
00e3a117 mov dword ptr [eax + 4] ecx
00e3a11a xor ecx ecx
00e3a11c mov dword ptr [eax] edi
00e3a11e mov dword ptr [eax + 8] ecx
00e3a121 mov dword ptr [eax + 0xc] ecx
00e3a124 mov dword ptr [eax + 0x10] ecx
00e3a127 mov dword ptr [0xb642000] eax
00e3a12c jmp 0xe3a195
00e3a12e mov ebx dword ptr [esi]
00e3a130 call 0xe52e5d
00e3a135 pop ecx
00e3a136 cmp edi ebx
00e3a138 jne 0xe3a163
00e3a13a mov edx dword ptr [esi + 8]
00e3a13d mov ecx dword ptr [ebp + 0xc]
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
