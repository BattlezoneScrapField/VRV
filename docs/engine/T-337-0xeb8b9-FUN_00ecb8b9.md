# FUN_00ecb8b9 (0xeb8b9)

- Ticket: T-337
- RVA: `0xeb8b9` / VA: `0xecb8b9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `ada22992f1075a63bc86f780e283e4917d2cea9878d6b56b8aac38bfd7805124`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xeb8b9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb8b9.txt`

<!-- procedure-contracts: 0xeb8b9 -->

## Observed static contract
- Direct callees observed: 0xe6042 (FUN_00ec6042), 0x140a1d (FUN_00f20a1d)
- Direct callers observed (1 total): 0xeb949 (FUN_00ecb91e)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:4, sub:3, je:3, pop:3, dec:2, call:2, jmp:2, push:1, jne:1, cmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecb8f8, 0xecb8f2, 0xecb8f0, 0xec6042, 0xecb8f0, 0xf20a1d, 0xec6a84, 0xec7be5

## Supported behavioral claims
This body a 23-instruction body over 69 retained bytes with 1 observed direct callers. Mnemonic profile: mov:4, sub:3, je:3, pop:3, dec:2, call:2, jmp:2, push:1. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xe6042 (FUN_00ec6042), 0x140a1d (FUN_00f20a1d). Direct callers (sample): 0xeb949 (FUN_00ecb91e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb8b9; no runtime behavior is claimed.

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
00ecb8b9 push esi
00ecb8ba mov esi ecx
00ecb8bc mov eax dword ptr [esi + 0x11c]
00ecb8c2 dec eax
00ecb8c3 sub eax 1
00ecb8c6 je 0xecb8f8
00ecb8c8 sub eax 1
00ecb8cb je 0xecb8f2
00ecb8cd dec eax
00ecb8ce sub eax 1
00ecb8d1 jne 0xecb8f0
00ecb8d3 call 0xec6042
00ecb8d8 cmp byte ptr [esi + 0x158] 0
00ecb8df je 0xecb8f0
00ecb8e1 mov ecx dword ptr [esi + 0x14]
00ecb8e4 call 0xf20a1d
00ecb8e9 mov byte ptr [esi + 0x158] 0
00ecb8f0 pop esi
00ecb8f1 ret
00ecb8f2 pop esi
00ecb8f3 jmp 0xec6a84
00ecb8f8 pop esi
00ecb8f9 jmp 0xec7be5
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
