# FUN_00f8acd4 (0x1aacd4)

- Ticket: T-443
- RVA: `0x1aacd4` / VA: `0xf8acd4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 12 instructions
- Body SHA256: `c699f14d88c5bd228a7688032b87ec92e3ad451f22860852e4c6180944520295`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-443-0x1aacd4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aacd4.txt`

<!-- procedure-contracts: 0x1aacd4 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xb92c2 (FUN_00e992a0), 0x12b198 (FUN_00f0b17c), 0x138e3e (FUN_00f18e1c), 0x14cb46 (FUN_00f2cb2a)
- Branch census: `{"jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:2, cmp:2, push:1, xor:1, je:1, inc:1, jl:1, or:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf8acea, 0xf8acdc

## Supported behavioral claims
This body a 12-instruction body over 26 retained bytes with 4 observed direct callers. Mnemonic profile: mov:2, cmp:2, push:1, xor:1, je:1, inc:1, jl:1, or:1, pop:1, ret:1. Branch census: {"jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xb92c2 (FUN_00e992a0), 0x12b198 (FUN_00f0b17c), 0x138e3e (FUN_00f18e1c), 0x14cb46 (FUN_00f2cb2a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aacd4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00f8acd4 push ebp
00f8acd5 mov ebp esp
00f8acd7 mov edx dword ptr [ebp + 8]
00f8acda xor eax eax
00f8acdc cmp dword ptr [ecx + eax*4] edx
00f8acdf je 0xf8acea
00f8ace1 inc eax
00f8ace2 cmp eax 0xb
00f8ace5 jl 0xf8acdc
00f8ace7 or eax 0xffffffff
00f8acea pop ebp
00f8aceb ret 4
```

## Acceptance
The per-RVA result in [acceptance-t443.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t443.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-443` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
