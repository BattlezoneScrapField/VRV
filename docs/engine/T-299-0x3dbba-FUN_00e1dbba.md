# FUN_00e1dbba (0x3dbba)

- Ticket: T-299
- RVA: `0x3dbba` / VA: `0xe1dbba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 181 bytes, decoded 181 bytes, 73 instructions
- Body SHA256: `2b369295bcc542f7d72302d9268e1a676d3add052fb314b88cf0238f65c9d2ab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-299-0x3dbba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3dbba.txt`

<!-- procedure-contracts: 0x3dbba -->

## Observed static contract
- Direct callees observed: 0x3db62 (FUN_00e1db62), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x3d8cb (FUN_00e1d87b)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:19, push:7, add:6, movsd:6, imul:5, xor:3, lea:3, pop:3, test:2, movss:2, addss:2, cmp:2
- SSE/FPU mnemonics: addss, comiss, movsd, movss
- Stack memory operands: 15
- Image immediates referenced: 0x123c034, 0xe1dc31, 0xe1dbf4, 0xe1dc4f, 0xe1dc4f, 0xe1db62, 0xe52e4c

## Supported behavioral claims
This body a 73-instruction body over 181 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, push:7, add:6, movsd:6, imul:5, xor:3, lea:3, pop:3. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x3db62 (FUN_00e1db62), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x3d8cb (FUN_00e1d87b). SSE/FPU mnemonics: addss, comiss, movsd, movss. These are static observations from the retained linear decode of 0x3dbba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 73 instructions)
```asm
00e1dbba push ebp
00e1dbbb mov ebp esp
00e1dbbd sub esp 0x18
00e1dbc0 mov eax dword ptr [0x123c034]
00e1dbc5 xor eax ebp
00e1dbc7 mov dword ptr [ebp - 4] eax
00e1dbca mov eax dword ptr [ebp + 0xc]
00e1dbcd xor edx edx
00e1dbcf push ebx
00e1dbd0 push esi
00e1dbd1 mov esi dword ptr [ebp + 8]
00e1dbd4 mov ebx ecx
00e1dbd6 mov dword ptr [ebp - 0x18] eax
00e1dbd9 mov ecx edx
00e1dbdb mov al byte ptr [ebp + 0x10]
00e1dbde mov byte ptr [ebp - 8] al
00e1dbe1 lea eax [esi - 1]
00e1dbe4 mov dword ptr [ebp - 0x10] esi
00e1dbe7 mov dword ptr [ebp - 0x14] eax
00e1dbea sar eax 1
00e1dbec mov dword ptr [ebp - 0xc] eax
00e1dbef push edi
00e1dbf0 test eax eax
00e1dbf2 jle 0xe1dc31
00e1dbf4 add ecx ecx
00e1dbf6 imul eax ecx 0xc
00e1dbf9 movss xmm1 dword ptr [eax + ebx + 0x20]
00e1dbff movss xmm0 dword ptr [eax + ebx + 0x14]
00e1dc05 addss xmm1 dword ptr [eax + ebx + 0x1c]
00e1dc0b addss xmm0 dword ptr [eax + ebx + 0x10]
00e1dc11 lea eax [ecx + 2]
00e1dc14 inc ecx
```

## Acceptance
The per-RVA result in [acceptance-t299.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t299.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-299` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
