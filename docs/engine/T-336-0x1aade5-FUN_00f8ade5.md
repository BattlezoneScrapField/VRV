# FUN_00f8ade5 (0x1aade5)

- Ticket: T-336
- RVA: `0x1aade5` / VA: `0xf8ade5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 71 bytes, decoded 71 bytes, 27 instructions
- Body SHA256: `6c1c63788426130c151538c83c01733568dbd040b816c787d5a563281f8af002`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1aade5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aade5.txt`

<!-- procedure-contracts: 0x1aade5 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x1db25d (FUN_00fbb25d), 0x1db3ee (FUN_00fbb3ee)
- Direct callers observed (1 total): 0x13fee2 (FUN_00f1fe8c)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:7, call:3, pop:3, test:2, je:2, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf8ae28, 0xf8ae01, 0xf8ae03, 0xf36c88, 0xfbb25d, 0xfbb3ee

## Supported behavioral claims
This body a 27-instruction body over 71 retained bytes with 1 observed direct callers. Mnemonic profile: push:7, mov:7, call:3, pop:3, test:2, je:2, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x1db25d (FUN_00fbb25d), 0x1db3ee (FUN_00fbb3ee). Direct callers (sample): 0x13fee2 (FUN_00f1fe8c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aade5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00f8ade5 push ebp
00f8ade6 mov ebp esp
00f8ade8 push esi
00f8ade9 mov esi ecx
00f8adeb push edi
00f8adec mov edi edx
00f8adee test esi esi
00f8adf0 je 0xf8ae28
00f8adf2 mov eax dword ptr [ebp + 8]
00f8adf5 test eax eax
00f8adf7 je 0xf8ae01
00f8adf9 mov ecx dword ptr [eax + 0x2e0]
00f8adff jmp 0xf8ae03
00f8ae01 xor ecx ecx
00f8ae03 call 0xf36c88
00f8ae08 mov ecx dword ptr [0x12a1a50]
00f8ae0e push 1
00f8ae10 push eax
00f8ae11 push edi
00f8ae12 call 0xfbb25d
00f8ae17 push dword ptr [esi + 0x2e0]
00f8ae1d mov ecx dword ptr [0x12a1a50]
00f8ae23 call 0xfbb3ee
00f8ae28 pop edi
00f8ae29 pop esi
00f8ae2a pop ebp
00f8ae2b ret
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
