# FUN_00ed2a3a (0xf2a3a)

- Ticket: T-337
- RVA: `0xf2a3a` / VA: `0xed2a3a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 24 instructions
- Body SHA256: `e073e60f85e5b041d751091910998fd3492c5251e566f1d1c32f76614bf7aa4a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xf2a3a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf2a3a.txt`

<!-- procedure-contracts: 0xf2a3a -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0xef200 (FUN_00ecf200)
- Direct callers observed (2 total): 0xf116c (FUN_00ed1108), 0xf11fc (FUN_00ed11ec)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:3, inc:2, call:2, test:1, je:1, jmp:1, xor:1, cmp:1, jae:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xed2a65, 0xecf200, 0xed2a67, 0xed2a80

## Supported behavioral claims
This body a 24-instruction body over 74 retained bytes with 2 observed direct callers. Mnemonic profile: mov:9, push:3, inc:2, call:2, test:1, je:1, jmp:1, xor:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0xef200 (FUN_00ecf200). Direct callers (sample): 0xf116c (FUN_00ed1108), 0xf11fc (FUN_00ed11ec). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf2a3a; no runtime behavior is claimed.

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
00ed2a3a push ebp
00ed2a3b mov ebp esp
00ed2a3d push ecx
00ed2a3e inc dword ptr [0x126ac8c]
00ed2a44 mov ecx 0x14b4fc0
00ed2a49 push 0xec
00ed2a4e call 0x110c613
00ed2a53 mov dword ptr [ebp - 4] eax
00ed2a56 test eax eax
00ed2a58 je 0xed2a65
00ed2a5a mov ecx eax
00ed2a5c call 0xecf200
00ed2a61 mov ecx eax
00ed2a63 jmp 0xed2a67
00ed2a65 xor ecx ecx
00ed2a67 mov eax dword ptr [0x126ac74]
00ed2a6c cmp eax 0x80
00ed2a71 jae 0xed2a80
00ed2a73 mov dword ptr [eax*4 + 0x126ac90] ecx
00ed2a7a inc eax
00ed2a7b mov dword ptr [0x126ac74] eax
00ed2a80 mov eax ecx
00ed2a82 leave
00ed2a83 ret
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
