# FUN_00e40bef (0x60bef)

- Ticket: T-332
- RVA: `0x60bef` / VA: `0xe40bef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 187 bytes, decoded 187 bytes, 71 instructions
- Body SHA256: `f83e13ee1897c4c0da64b96fa062fb189cf949b6dcad3b00569e9df55299b106`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x60bef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x60bef.txt`

<!-- procedure-contracts: 0x60bef -->

## Observed static contract
- Direct callees observed: 0x5dd64 (FUN_00e3dd64), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 5, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:20, push:15, call:7, pop:7, lea:4, xor:3, test:3, je:3, inc:2, add:2, sub:1, cmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x123c034, 0xe40c9d, 0x11335dc, 0xe3dd64, 0xe40c9b, 0x12593a8, 0xe40c9b, 0x11338f4

## Supported behavioral claims
This body a 71-instruction body over 187 retained bytes with 0 observed direct callers. Mnemonic profile: mov:20, push:15, call:7, pop:7, lea:4, xor:3, test:3, je:3. Branch census: {"calls_direct": 2, "calls_indirect": 5, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x5dd64 (FUN_00e3dd64), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x60bef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 71 instructions)
```asm
00e40bef push ebp
00e40bf0 mov ebp esp
00e40bf2 sub esp 0x14
00e40bf5 mov eax dword ptr [0x123c034]
00e40bfa xor eax ebp
00e40bfc mov dword ptr [ebp - 4] eax
00e40bff mov eax dword ptr [ebp + 0xc]
00e40c02 push edi
00e40c03 mov edi dword ptr [ebp + 8]
00e40c06 cmp dword ptr [eax + 0x24] 3
00e40c0a jl 0xe40c9d
00e40c10 mov eax dword ptr [eax + 0x20]
00e40c13 push ebx
00e40c14 push esi
00e40c15 push 0xc
00e40c17 mov ebx dword ptr [eax + 8]
00e40c1a mov esi dword ptr [eax + 4]
00e40c1d lea eax [ebp - 0x10]
00e40c20 push 0
00e40c22 push eax
00e40c23 mov dword ptr [ebp - 0x14] ebx
00e40c26 call dword ptr [0x11335dc]
00e40c2c lea eax [ebp - 0x10]
00e40c2f mov dword ptr [ebp - 0x10] 8
00e40c36 xor edx edx
00e40c38 mov dword ptr [ebp - 0xc] esi
00e40c3b push eax
00e40c3c inc edx
00e40c3d mov ecx edi
00e40c3f call 0xe3dd64
00e40c44 add esp 0x10
00e40c47 test eax eax
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
