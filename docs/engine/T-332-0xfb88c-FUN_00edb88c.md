# FUN_00edb88c (0xfb88c)

- Ticket: T-332
- RVA: `0xfb88c` / VA: `0xedb88c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 23 instructions
- Body SHA256: `fa39a27711a745e5e68b59bcda7f5685217f7825c286ace8ec1c3f42cc4140f4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xfb88c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfb88c.txt`

<!-- procedure-contracts: 0xfb88c -->

## Observed static contract
- Direct callees observed: 0x270547 (FUN_01050547), 0x278ecd (FUN_01058ecd), 0xfb8f8 (FUN_00edb8f8)
- Direct callers observed (5 total): 0xfafcc (FUN_00edae76), 0xfb1f3 (FUN_00edb11a), 0xfb3d5 (FUN_00edb2ef), 0xfb51b (FUN_00edb434), 0xfb66b (FUN_00edb57a)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: push:10, mov:5, call:3, pop:3, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1050547, 0x1058ecd, 0xedb8f8

## Supported behavioral claims
This body a 23-instruction body over 51 retained bytes with 5 observed direct callers. Mnemonic profile: push:10, mov:5, call:3, pop:3, add:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x270547 (FUN_01050547), 0x278ecd (FUN_01058ecd), 0xfb8f8 (FUN_00edb8f8). Direct callers (sample): 0xfafcc (FUN_00edae76), 0xfb1f3 (FUN_00edb11a), 0xfb3d5 (FUN_00edb2ef), 0xfb51b (FUN_00edb434), 0xfb66b (FUN_00edb57a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfb88c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00edb88c push ebp
00edb88d mov ebp esp
00edb88f push esi
00edb890 push edi
00edb891 mov esi edx
00edb893 mov edi ecx
00edb895 call 0x1050547
00edb89a call 0x1058ecd
00edb89f push dword ptr [ebp + 0x18]
00edb8a2 mov edx edi
00edb8a4 mov ecx edi
00edb8a6 push 0
00edb8a8 push 0
00edb8aa push 1
00edb8ac push dword ptr [ebp + 8]
00edb8af push dword ptr [ebp + 0x1c]
00edb8b2 push esi
00edb8b3 call 0xedb8f8
00edb8b8 add esp 0x1c
00edb8bb pop edi
00edb8bc pop esi
00edb8bd pop ebp
00edb8be ret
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
