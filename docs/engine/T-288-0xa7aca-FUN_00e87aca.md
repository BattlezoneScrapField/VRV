# FUN_00e87aca (0xa7aca)

- Ticket: T-288
- RVA: `0xa7aca` / VA: `0xe87aca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 366 bytes, decoded 366 bytes, 118 instructions
- Body SHA256: `3432c0cbd52aa2509fe9e86c103b4a795d1056e63a1ccc075e27ea5099b0168c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-288-0xa7aca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xa7aca.txt`

<!-- procedure-contracts: 0xa7aca -->

## Observed static contract
- Direct callees observed: 0xe72a7 (FUN_00ec72a7), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 11, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: push:36, mov:35, call:13, lea:11, xor:3, cmp:3, jmp:3, pop:3, jge:2, movss:2, mulss:2, cvttss2si:2
- SSE/FPU mnemonics: cvttss2si, movss, mulss
- Stack memory operands: 7
- Image immediates referenced: 0x123c034, 0x1185e00, 0x1185e00, 0xe87b88, 0xe87b91, 0xe87c13, 0x1185e00, 0x1185e00

## Supported behavioral claims
This body a 118-instruction body over 366 retained bytes with 0 observed direct callers. Mnemonic profile: push:36, mov:35, call:13, lea:11, xor:3, cmp:3, jmp:3, pop:3. Branch census: {"calls_direct": 2, "calls_indirect": 11, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xe72a7 (FUN_00ec72a7), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xa7aca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 118 instructions)
```asm
00e87aca push ebp
00e87acb mov ebp esp
00e87acd push ecx
00e87ace push ecx
00e87acf mov eax dword ptr [0x123c034]
00e87ad4 xor eax ebp
00e87ad6 mov dword ptr [ebp - 4] eax
00e87ad9 push ebx
00e87ada push esi
00e87adb mov esi dword ptr [ebp + 8]
00e87ade mov ebx 0x1185e00
00e87ae3 push edi
00e87ae4 mov edi ecx
00e87ae6 mov ecx esi
00e87ae8 push ebx
00e87ae9 mov edx dword ptr [esi]
00e87aeb push 1
00e87aed lea eax [edi + 0x158]
00e87af3 push eax
00e87af4 call dword ptr [edx + 0xa4]
00e87afa mov edx dword ptr [esi]
00e87afc lea eax [edi + 0x159]
00e87b02 push ebx
00e87b03 push 1
00e87b05 push eax
00e87b06 mov ecx esi
00e87b08 call dword ptr [edx + 0xa4]
00e87b0e mov edx dword ptr [esi]
00e87b10 lea eax [edi + 0x15a]
00e87b16 push ebx
00e87b17 push 1
00e87b19 push eax
```

## Acceptance
The per-RVA result in [acceptance-t288.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t288.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-288` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
