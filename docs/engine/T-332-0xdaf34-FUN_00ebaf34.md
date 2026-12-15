# FUN_00ebaf34 (0xdaf34)

- Ticket: T-332
- RVA: `0xdaf34` / VA: `0xebaf34`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 96 bytes, decoded 96 bytes, 24 instructions
- Body SHA256: `7b18a0ba15aa096f42cc334ec057aa1fd6777acbd2de2b05a45c92a6ff668d0c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdaf34.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdaf34.txt`

<!-- procedure-contracts: 0xdaf34 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0x1568dc (FUN_00f368dc), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xdb032 (unnamed)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:4, call:4, and:1, test:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x111eb11, 0xe539f5, 0xec6bc0, 0x118dc70, 0xebaf75, 0xebaf8a, 0xf368dc, 0xe539be

## Supported behavioral claims
This body a 24-instruction body over 96 retained bytes with 1 observed direct callers. Mnemonic profile: mov:11, push:4, call:4, and:1, test:1, jne:1, jmp:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0x1568dc (FUN_00f368dc), 0x739be (__EH_epilog3). Direct callers (sample): 0xdb032 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdaf34; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00ebaf34 push 4
00ebaf36 mov eax 0x111eb11
00ebaf3b call 0xe539f5
00ebaf40 mov esi ecx
00ebaf42 mov dword ptr [ebp - 0x10] esi
00ebaf45 mov edi dword ptr [ebp + 0xc]
00ebaf48 push edi
00ebaf49 push dword ptr [ebp + 8]
00ebaf4c call 0xec6bc0
00ebaf51 and dword ptr [ebp - 4] 0
00ebaf55 mov dword ptr [esi] 0x118dc70
00ebaf5b mov dword ptr [esi + 0x11c] 1
00ebaf65 test edi edi
00ebaf67 jne 0xebaf75
00ebaf69 mov dword ptr [esi + 0x11c] 0x13
00ebaf73 jmp 0xebaf8a
00ebaf75 mov ecx dword ptr [ebp + 8]
00ebaf78 push edi
00ebaf79 call 0xf368dc
00ebaf7e mov eax dword ptr [edi + 0x2e0]
00ebaf84 mov dword ptr [esi + 0x118] eax
00ebaf8a mov eax esi
00ebaf8c call 0xe539be
00ebaf91 ret 8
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
