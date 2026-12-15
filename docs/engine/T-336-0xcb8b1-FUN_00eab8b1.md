# FUN_00eab8b1 (0xcb8b1)

- Ticket: T-336
- RVA: `0xcb8b1` / VA: `0xeab8b1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 26 instructions
- Body SHA256: `5d8f4d7c3cac828af0a5b50c7532369ae8b8204853d68196ec469b86116e47a0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xcb8b1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcb8b1.txt`

<!-- procedure-contracts: 0xcb8b1 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xcb89d (FUN_00eab89d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:6, call:3, pop:2, test:1, je:1, add:1, jmp:1, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xeab8e5, 0xe5458d, 0xeab89d, 0xeab8e7

## Supported behavioral claims
This body a 26-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:6, call:3, pop:2, test:1, je:1, add:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xcb89d (FUN_00eab89d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcb8b1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00eab8b1 push ebp
00eab8b2 mov ebp esp
00eab8b4 push ecx
00eab8b5 push esi
00eab8b6 push edi
00eab8b7 mov edi 0x88
00eab8bc mov ecx 0x14adbf0
00eab8c1 push edi
00eab8c2 call 0x110c613
00eab8c7 mov esi eax
00eab8c9 mov dword ptr [ebp - 4] esi
00eab8cc test esi esi
00eab8ce je 0xeab8e5
00eab8d0 push edi
00eab8d1 push 0
00eab8d3 push esi
00eab8d4 call 0xe5458d
00eab8d9 add esp 0xc
00eab8dc mov ecx esi
00eab8de call 0xeab89d
00eab8e3 jmp 0xeab8e7
00eab8e5 xor eax eax
00eab8e7 pop edi
00eab8e8 pop esi
00eab8e9 leave
00eab8ea ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
