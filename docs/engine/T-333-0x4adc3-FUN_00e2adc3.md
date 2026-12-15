# FUN_00e2adc3 (0x4adc3)

- Ticket: T-333
- RVA: `0x4adc3` / VA: `0xe2adc3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 108 bytes, decoded 108 bytes, 49 instructions
- Body SHA256: `e3c189e10847bdcc099e3a30c76daf057707ec3d1aac385a20144fd63c1cd81b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x4adc3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4adc3.txt`

<!-- procedure-contracts: 0x4adc3 -->

## Observed static contract
- Direct callees observed: 0x4c4e4 (FUN_00e2c4e4), 0x72ea4 (free)
- Direct callers observed (2 total): 0x2ad5d1 (FUN_0108d59c), 0x2ad90c (FUN_0108d83f)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:19, push:5, pop:5, jne:3, test:3, cmp:2, call:2, je:2, inc:2, jmp:2, xor:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe2ae19, 0xe2ae0e, 0xe2c4e4, 0xe2ae09, 0xe2ae02, 0xe2adf2, 0xe52ea4, 0xe2ae1b

## Supported behavioral claims
This body a 49-instruction body over 108 retained bytes with 2 observed direct callers. Mnemonic profile: mov:19, push:5, pop:5, jne:3, test:3, cmp:2, call:2, je:2. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x4c4e4 (FUN_00e2c4e4), 0x72ea4 (free). Direct callers (sample): 0x2ad5d1 (FUN_0108d59c), 0x2ad90c (FUN_0108d83f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4adc3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 49 instructions)
```asm
00e2adc3 push esi
00e2adc4 mov esi ecx
00e2adc6 push edi
00e2adc7 mov edx dword ptr [esi + 4]
00e2adca mov ecx dword ptr [esi + 8]
00e2adcd cmp edx ecx
00e2adcf jne 0xe2ae19
00e2add1 push ebx
00e2add2 xor ebx ebx
00e2add4 test ecx ecx
00e2add6 jne 0xe2ae0e
00e2add8 push 0x10
00e2adda pop ecx
00e2addb mov dword ptr [esi + 8] ecx
00e2adde call 0xe2c4e4
00e2ade3 mov edx dword ptr [esi + 4]
00e2ade6 mov edi eax
00e2ade8 mov eax dword ptr [esi]
00e2adea test eax eax
00e2adec je 0xe2ae09
00e2adee test edx edx
00e2adf0 je 0xe2ae02
00e2adf2 mov eax dword ptr [esi]
00e2adf4 mov eax dword ptr [eax + ebx*4]
00e2adf7 mov dword ptr [edi + ebx*4] eax
00e2adfa inc ebx
00e2adfb cmp ebx dword ptr [esi + 4]
00e2adfe jb 0xe2adf2
00e2ae00 mov eax dword ptr [esi]
00e2ae02 push eax
00e2ae03 call 0xe52ea4
00e2ae08 pop ecx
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
