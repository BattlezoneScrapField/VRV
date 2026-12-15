# FUN_00ebbd15 (0xdbd15)

- Ticket: T-332
- RVA: `0xdbd15` / VA: `0xebbd15`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 96 bytes, decoded 96 bytes, 24 instructions
- Body SHA256: `db001dcb3db0f86f8ade592c2e64e842c2351d62074b8e46bed9b2e742def51e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdbd15.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdbd15.txt`

<!-- procedure-contracts: 0xdbd15 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0x1568dc (FUN_00f368dc), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0xdbe13 (unnamed), 0xdbeea (unnamed)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:4, call:4, and:1, test:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x111ebb0, 0xe539f5, 0xec6bc0, 0x118de1c, 0xebbd56, 0xebbd6b, 0xf368dc, 0xe539be

## Supported behavioral claims
This body a 24-instruction body over 96 retained bytes with 2 observed direct callers. Mnemonic profile: mov:11, push:4, call:4, and:1, test:1, jne:1, jmp:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0x1568dc (FUN_00f368dc), 0x739be (__EH_epilog3). Direct callers (sample): 0xdbe13 (unnamed), 0xdbeea (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdbd15; no runtime behavior is claimed.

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
00ebbd15 push 4
00ebbd17 mov eax 0x111ebb0
00ebbd1c call 0xe539f5
00ebbd21 mov esi ecx
00ebbd23 mov dword ptr [ebp - 0x10] esi
00ebbd26 mov edi dword ptr [ebp + 0xc]
00ebbd29 push edi
00ebbd2a push dword ptr [ebp + 8]
00ebbd2d call 0xec6bc0
00ebbd32 and dword ptr [ebp - 4] 0
00ebbd36 mov dword ptr [esi] 0x118de1c
00ebbd3c mov dword ptr [esi + 0x11c] 1
00ebbd46 test edi edi
00ebbd48 jne 0xebbd56
00ebbd4a mov dword ptr [esi + 0x11c] 0x13
00ebbd54 jmp 0xebbd6b
00ebbd56 mov ecx dword ptr [ebp + 8]
00ebbd59 push edi
00ebbd5a call 0xf368dc
00ebbd5f mov eax dword ptr [edi + 0x2e0]
00ebbd65 mov dword ptr [esi + 0x118] eax
00ebbd6b mov eax esi
00ebbd6d call 0xe539be
00ebbd72 ret 8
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
