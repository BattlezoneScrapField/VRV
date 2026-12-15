# FUN_00f9c2aa (0x1bc2aa)

- Ticket: T-327
- RVA: `0x1bc2aa` / VA: `0xf9c2aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 20 instructions
- Body SHA256: `f864d9a23b824010b594879df6b7a1b9f596ff05d66256942186d2d40452236d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x1bc2aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bc2aa.txt`

<!-- procedure-contracts: 0x1bc2aa -->

## Observed static contract
- Direct callees observed: 0x23911 (FUN_00e03911), 0x72e8d (FUN_00e52e8d), 0x72ea4 (free)
- Direct callers observed (1 total): 0xfc2de (FUN_00edc20e)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:1, je:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf9c2c6, 0xe03911, 0xe52e8d, 0xe52ea4

## Supported behavioral claims
This body a 20-instruction body over 62 retained bytes with 1 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:1, je:1, xor:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x23911 (FUN_00e03911), 0x72e8d (FUN_00e52e8d), 0x72ea4 (free). Direct callers (sample): 0xfc2de (FUN_00edc20e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bc2aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00f9c2aa push esi
00f9c2ab mov esi dword ptr [0xb65cc20]
00f9c2b1 test esi esi
00f9c2b3 je 0xf9c2c6
00f9c2b5 mov ecx esi
00f9c2b7 call 0xe03911
00f9c2bc push 0x20
00f9c2be push esi
00f9c2bf call 0xe52e8d
00f9c2c4 pop ecx
00f9c2c5 pop ecx
00f9c2c6 push dword ptr [0xb65cc14]
00f9c2cc xor esi esi
00f9c2ce mov dword ptr [0xb65cc20] esi
00f9c2d4 call 0xe52ea4
00f9c2d9 pop ecx
00f9c2da mov dword ptr [0xb65cc14] esi
00f9c2e0 mov dword ptr [0xb65cc1c] esi
00f9c2e6 pop esi
00f9c2e7 ret
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
