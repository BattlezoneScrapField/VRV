# FUN_00ead43c (0xcd43c)

- Ticket: T-338
- RVA: `0xcd43c` / VA: `0xead43c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 257 bytes, decoded 257 bytes, 101 instructions
- Body SHA256: `02784378c4a39a8f1db00ae0a63cececf04c3d0f09c53ab28671a3f5a149647a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcd43c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd43c.txt`

<!-- procedure-contracts: 0xcd43c -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 11, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:35, mov:30, call:12, lea:11, pop:3, xor:2, cmp:1, jge:1, movss:1, mulss:1, cvttss2si:1, jmp:1
- SSE/FPU mnemonics: cvttss2si, movss, mulss
- Stack memory operands: 5
- Image immediates referenced: 0x123c034, 0x1185e00, 0x1185e00, 0xead511, 0xead51a, 0x1185e00, 0xe52e4c

## Supported behavioral claims
This body a 101-instruction body over 257 retained bytes with 0 observed direct callers. Mnemonic profile: push:35, mov:30, call:12, lea:11, pop:3, xor:2, cmp:1, jge:1. Branch census: {"calls_direct": 1, "calls_indirect": 11, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xcd43c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 101 instructions)
```asm
00ead43c push ebp
00ead43d mov ebp esp
00ead43f push ecx
00ead440 push ecx
00ead441 mov eax dword ptr [0x123c034]
00ead446 xor eax ebp
00ead448 mov dword ptr [ebp - 4] eax
00ead44b push ebx
00ead44c push esi
00ead44d mov esi dword ptr [ebp + 8]
00ead450 mov ebx 0x1185e00
00ead455 push edi
00ead456 mov edi ecx
00ead458 mov ecx esi
00ead45a push ebx
00ead45b mov edx dword ptr [esi]
00ead45d lea eax [edi + 0x14]
00ead460 push eax
00ead461 call dword ptr [edx + 0xc4]
00ead467 mov edx dword ptr [esi]
00ead469 lea eax [edi + 0x18]
00ead46c push ebx
00ead46d push eax
00ead46e mov ecx esi
00ead470 call dword ptr [edx + 0xb8]
00ead476 mov edx dword ptr [esi]
00ead478 lea eax [edi + 0x1c]
00ead47b push ebx
00ead47c push 0xc
00ead47e push eax
00ead47f mov ecx esi
00ead481 call dword ptr [edx + 0x7c]
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
