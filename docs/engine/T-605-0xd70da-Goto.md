# Goto (0xd70da)

- Ticket: T-605
- RVA: `0xd70da` / VA: `0xeb70da`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 27 instructions
- Body SHA256: `ff1f97a37a52e026831363545e9df0de40e9a548a8cbf7accc8b1819b0bf0fb7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd70da.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd70da.txt`

<!-- procedure-contracts: 0xd70da -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa0d22 (FUN_00e80d22), 0x1553de (FUN_00f353de)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:3, call:3, and:3, test:2, je:2, sub:1, lea:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0xdeb37d, 0xeb7122, 0xe80d22, 0xeb7122, 0xf353de

## Supported behavioral claims
A 27-instruction body over 75 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:3, call:3, and:3, test:2, je:2, sub:1, lea:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa0d22 (FUN_00e80d22), 0x1553de (FUN_00f353de). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd70da; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00eb70da push ebp
00eb70db mov ebp esp
00eb70dd mov ecx dword ptr [ebp + 8]
00eb70e0 sub esp 0x18
00eb70e3 push esi
00eb70e4 call 0xdeb37d
00eb70e9 mov esi eax
00eb70eb test esi esi
00eb70ed je 0xeb7122
00eb70ef mov ecx dword ptr [ebp + 0xc]
00eb70f2 call 0xe80d22
00eb70f7 test eax eax
00eb70f9 je 0xeb7122
00eb70fb mov ecx dword ptr [ebp + 0x10]
00eb70fe and dword ptr [ebp - 8] 0
00eb7102 and dword ptr [ebp - 0x10] 0
00eb7106 and dword ptr [ebp - 4] 0
00eb710a mov dword ptr [ebp - 0xc] eax
00eb710d lea eax [ebp - 0x18]
00eb7110 mov dword ptr [ebp - 0x18] ecx
00eb7113 mov ecx esi
00eb7115 push eax
00eb7116 mov dword ptr [ebp - 0x14] 3
00eb711d call 0xf353de
00eb7122 pop esi
00eb7123 leave
00eb7124 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
