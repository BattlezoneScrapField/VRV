# FUN_00fcdf4f (0x1edf4f)

- Ticket: T-627
- RVA: `0x1edf4f` / VA: `0xfcdf4f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 15 instructions
- Body SHA256: `2688d05b35c29118a45654ead33a7fae036db84410555ba971717eab5cf0720d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-627-0x1edf4f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1edf4f.txt`

<!-- procedure-contracts: 0x1edf4f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x219ba2 (FUN_00ff9b9d), 0x219c0b (FUN_00ff9bd7)
- Branch census: `{"jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: test:2, je:2, mov:2, xor:2, ret:2, shl:1, add:1, shr:1, cmp:1, cmove:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcdf74, 0xfcdf74

## Supported behavioral claims
A 15-instruction body over 40 retained bytes with 2 observed direct callers. Mnemonic profile: test:2, je:2, mov:2, xor:2, ret:2, shl:1, add:1, shr:1, cmp:1, cmove:1. Branch census: {"jumps_conditional": 2, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x219ba2 (FUN_00ff9b9d), 0x219c0b (FUN_00ff9bd7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1edf4f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fcdf4f test edx edx
00fcdf51 je 0xfcdf74
00fcdf53 shl ecx 0xe
00fcdf56 mov eax edx
00fcdf58 add ecx 0xb684c00
00fcdf5e shr eax 0x14
00fcdf61 mov ecx dword ptr [ecx + eax*4]
00fcdf64 test ecx ecx
00fcdf66 je 0xfcdf74
00fcdf68 xor eax eax
00fcdf6a cmp dword ptr [ecx + 0x2e0] edx
00fcdf70 cmove eax ecx
00fcdf73 ret
00fcdf74 xor eax eax
00fcdf76 ret
```

## Acceptance
The per-RVA result in [acceptance-t627.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t627.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-627` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
