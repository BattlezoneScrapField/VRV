# FUN_00e0a4cd (0x2a4cd)

- Ticket: T-337
- RVA: `0x2a4cd` / VA: `0xe0a4cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 635 bytes, decoded 635 bytes, 250 instructions
- Body SHA256: `fb5a9e9007bcc89728321523514f4a7feb66a0b2a843741ae24fb2ae91989edd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x2a4cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2a4cd.txt`

<!-- procedure-contracts: 0x2a4cd -->

## Observed static contract
- Direct callees observed: 0x9ed60 (__aullshr), 0x9ed40 (__allshl), 0x9ed60 (__aullshr), 0x9ed40 (__allshl), 0x2a42b (FUN_00e0a42b)
- Direct callers observed (1 total): 0x2a8b1 (FUN_00e0a76d)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 19, "jumps_direct": 19, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:96, push:25, jmp:20, cmp:16, xor:11, add:11, pop:11, jae:8, mul:6, call:5, and:5, test:4
- SSE/FPU mnemonics: none
- Stack memory operands: 60
- Image immediates referenced: 0xe7ed60, 0xe0a561, 0xe0a5a3, 0xe0a56b, 0xe0a5a3, 0xe0a577, 0xe0a568, 0xe0a57f

## Supported behavioral claims
This body a 250-instruction body over 635 retained bytes with 1 observed direct callers. Mnemonic profile: mov:96, push:25, jmp:20, cmp:16, xor:11, add:11, pop:11, jae:8. Branch census: {"calls_direct": 5, "jumps_conditional": 19, "jumps_direct": 19, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x9ed60 (__aullshr), 0x9ed40 (__allshl), 0x9ed60 (__aullshr), 0x9ed40 (__allshl), 0x2a42b (FUN_00e0a42b). Direct callers (sample): 0x2a8b1 (FUN_00e0a76d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2a4cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 250 instructions)
```asm
00e0a4cd push ebp
00e0a4ce mov ebp esp
00e0a4d0 sub esp 0x30
00e0a4d3 mov eax dword ptr [ebp + 8]
00e0a4d6 push ebx
00e0a4d7 push esi
00e0a4d8 mov esi edx
00e0a4da mov dword ptr [ebp - 0xc] eax
00e0a4dd mov eax dword ptr [ebp + 0xc]
00e0a4e0 xor ebx ebx
00e0a4e2 push edi
00e0a4e3 mov dword ptr [ebp - 4] eax
00e0a4e6 xor edx edx
00e0a4e8 mov edi dword ptr [esi + 8]
00e0a4eb neg edi
00e0a4ed mov eax edi
00e0a4ef mov dword ptr [ebp - 0x10] edi
00e0a4f2 bts ebx eax
00e0a4f5 cmp eax 0x20
00e0a4f8 cmovae edx ebx
00e0a4fb xor ebx edx
00e0a4fd cmp eax 0x40
00e0a500 mov eax dword ptr [esi]
00e0a502 cmovae edx ebx
00e0a505 mov dword ptr [ebp - 0x2c] ebx
00e0a508 sub eax dword ptr [ecx]
00e0a50a mov dword ptr [ebp - 0x20] eax
00e0a50d mov eax dword ptr [esi + 4]
00e0a510 sbb eax dword ptr [ecx + 4]
00e0a513 mov ecx edi
00e0a515 mov dword ptr [ebp - 0x18] edx
00e0a518 mov edx dword ptr [esi + 4]
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
