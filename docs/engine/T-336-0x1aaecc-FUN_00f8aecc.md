# FUN_00f8aecc (0x1aaecc)

- Ticket: T-336
- RVA: `0x1aaecc` / VA: `0xf8aecc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 14 instructions
- Body SHA256: `06f80677311f0f8e6ed9ae200f6bd506cc20d71907a3f866dd774f89e5b15dc0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1aaecc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aaecc.txt`

<!-- procedure-contracts: 0x1aaecc -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x1d35bf (FUN_00fb35bf)
- Direct callers observed (1 total): 0x1a45f9 (FUN_00f845de)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, push:3, pop:3, call:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xfb35bf

## Supported behavioral claims
This body a 14-instruction body over 29 retained bytes with 1 observed direct callers. Mnemonic profile: mov:5, push:3, pop:3, call:2, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x1d35bf (FUN_00fb35bf). Direct callers (sample): 0x1a45f9 (FUN_00f845de). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aaecc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00f8aecc push ebp
00f8aecd mov ebp esp
00f8aecf push esi
00f8aed0 mov esi ecx
00f8aed2 mov ecx edx
00f8aed4 call 0xf36c88
00f8aed9 push dword ptr [ebp + 8]
00f8aedc mov edx eax
00f8aede mov ecx esi
00f8aee0 call 0xfb35bf
00f8aee5 pop ecx
00f8aee6 pop esi
00f8aee7 pop ebp
00f8aee8 ret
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
