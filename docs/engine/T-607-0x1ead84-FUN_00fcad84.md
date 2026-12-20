# FUN_00fcad84 (0x1ead84)

- Ticket: T-607
- RVA: `0x1ead84` / VA: `0xfcad84`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 26 instructions
- Body SHA256: `7f4ac6740ba00dc49378d67fc8ee136912e7189703a0c9f07758066bb0ebc531`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ead84.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ead84.txt`

<!-- procedure-contracts: 0x1ead84 -->

## Observed static contract
- Direct callees observed: 0x1e9dcf (FUN_00fc9dcf), 0x2f46c (FUN_00e0f46c), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x1c37a1 (FUN_00fa3791), 0x1c3adf (FUN_00fa3a3b)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:5, call:3, xor:2, test:1, jne:1, cmp:1, je:1, add:1, jmp:1, lea:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0xfc9dcf, 0xfcadc1, 0xfcadb7, 0xfcadc1, 0xe0f46c, 0xe52e4c

## Supported behavioral claims
A 26-instruction body over 73 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, push:5, call:3, xor:2, test:1, jne:1, cmp:1, je:1, add:1, jmp:1, lea:1, leave:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e9dcf (FUN_00fc9dcf), 0x2f46c (FUN_00e0f46c), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1c37a1 (FUN_00fa3791), 0x1c3adf (FUN_00fa3a3b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ead84; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00fcad84 push ebp
00fcad85 mov ebp esp
00fcad87 push ecx
00fcad88 push ecx
00fcad89 mov eax dword ptr [0x123c034]
00fcad8e xor eax ebp
00fcad90 mov dword ptr [ebp - 4] eax
00fcad93 mov dword ptr [ebp - 8] ecx
00fcad96 call 0xfc9dcf
00fcad9b test al al
00fcad9d jne 0xfcadc1
00fcad9f mov eax dword ptr [0x16adcfc]
00fcada4 cmp dword ptr [0x16add00] eax
00fcadaa je 0xfcadb7
00fcadac mov dword ptr [eax] ecx
00fcadae add dword ptr [0x16adcfc] 4
00fcadb5 jmp 0xfcadc1
00fcadb7 lea ecx [ebp - 8]
00fcadba push ecx
00fcadbb push eax
00fcadbc call 0xe0f46c
00fcadc1 mov ecx dword ptr [ebp - 4]
00fcadc4 xor ecx ebp
00fcadc6 call 0xe52e4c
00fcadcb leave
00fcadcc ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
