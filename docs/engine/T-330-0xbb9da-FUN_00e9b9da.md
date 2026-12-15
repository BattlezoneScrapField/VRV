# FUN_00e9b9da (0xbb9da)

- Ticket: T-330
- RVA: `0xbb9da` / VA: `0xe9b9da`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 35 instructions
- Body SHA256: `fc93914d6dbf5b9c3371e26401736b1bee276c790272ba045f4b3902b542665f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xbb9da.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbb9da.txt`

<!-- procedure-contracts: 0xbb9da -->

## Observed static contract
- Direct callees observed: 0x21ae44 (FUN_00ffae44), 0xc39f0 (FUN_00ea39f0)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:13, mov:10, call:4, pop:4, lea:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xffae44, 0x1185e00, 0xea39f0

## Supported behavioral claims
This body a 35-instruction body over 86 retained bytes with 0 observed direct callers. Mnemonic profile: push:13, mov:10, call:4, pop:4, lea:3, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x21ae44 (FUN_00ffae44), 0xc39f0 (FUN_00ea39f0). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbb9da; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00e9b9da push ebp
00e9b9db mov ebp esp
00e9b9dd push ebx
00e9b9de push esi
00e9b9df mov esi dword ptr [ebp + 8]
00e9b9e2 push edi
00e9b9e3 mov edi ecx
00e9b9e5 push ecx
00e9b9e6 mov ecx esi
00e9b9e8 lea eax [edi + 0x180]
00e9b9ee push eax
00e9b9ef call 0xffae44
00e9b9f4 mov edx dword ptr [esi]
00e9b9f6 lea eax [edi + 0x184]
00e9b9fc mov ebx 0x1185e00
00e9ba01 mov ecx esi
00e9ba03 push ebx
00e9ba04 push 4
00e9ba06 push eax
00e9ba07 call dword ptr [edx + 0x94]
00e9ba0d mov edx dword ptr [esi]
00e9ba0f lea eax [edi + 0x188]
00e9ba15 push ebx
00e9ba16 push 4
00e9ba18 push eax
00e9ba19 mov ecx esi
00e9ba1b call dword ptr [edx + 0x88]
00e9ba21 push esi
00e9ba22 mov ecx edi
00e9ba24 call 0xea39f0
00e9ba29 pop edi
00e9ba2a pop esi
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
