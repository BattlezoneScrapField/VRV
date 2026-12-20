# FUN_00fca8c5 (0x1ea8c5)

- Ticket: T-590
- RVA: `0x1ea8c5` / VA: `0xfca8c5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 10 instructions
- Body SHA256: `92457490757e14630c2beeff384a9ae1602be2147098e729680bb9c76df2a071`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-590-0x1ea8c5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea8c5.txt`

<!-- procedure-contracts: 0x1ea8c5 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1ca8f9 (FUN_00faa792), 0x1e9563 (FUN_00fc9494), 0x1eacd5 (FUN_00fcabf9)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: cmp:2, mov:2, xor:1, jae:1, inc:1, jl:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfca8e3, 0xfca8ca, 0xe5351e

## Supported behavioral claims
A 10-instruction body over 35 retained bytes with 3 observed direct callers. Mnemonic profile: cmp:2, mov:2, xor:1, jae:1, inc:1, jl:1, ret:1, jmp:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1ca8f9 (FUN_00faa792), 0x1e9563 (FUN_00fc9494), 0x1eacd5 (FUN_00fcabf9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea8c5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00fca8c5 xor eax eax
00fca8c7 cmp eax 2
00fca8ca jae 0xfca8e3
00fca8cc mov byte ptr [eax + 0xb674484] 0
00fca8d3 inc eax
00fca8d4 cmp eax 2
00fca8d7 jl 0xfca8ca
00fca8d9 mov word ptr [0xb6746ac] 0x6669
00fca8e2 ret
00fca8e3 jmp 0xe5351e
```

## Acceptance
The per-RVA result in [acceptance-t590.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t590.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-590` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
