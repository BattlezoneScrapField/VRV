# FUN_00f9bc2d (0x1bbc2d)

- Ticket: T-557
- RVA: `0x1bbc2d` / VA: `0xf9bc2d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 12 instructions
- Body SHA256: `680d21c2d15f34f1667bcdc3cff405346ad966cac50d7b488ad579ea6eddfce4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-557-0x1bbc2d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bbc2d.txt`

<!-- procedure-contracts: 0x1bbc2d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x1971d5 (FUN_00f77183), 0x1ab761 (FUN_00f8b6be), 0x1c4143 (FUN_00fa3d3f), 0x1d2027 (FUN_00fb1af3)
- Branch census: `{"jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: cmp:2, ret:2, xor:1, je:1, inc:1, jl:1, or:1, push:1, pop:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf9bc42, 0xf9bc2f

## Supported behavioral claims
A 12-instruction body over 27 retained bytes with 4 observed direct callers. Mnemonic profile: cmp:2, ret:2, xor:1, je:1, inc:1, jl:1, or:1, push:1, pop:1, sub:1. Branch census: {"jumps_conditional": 2, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x1971d5 (FUN_00f77183), 0x1ab761 (FUN_00f8b6be), 0x1c4143 (FUN_00fa3d3f), 0x1d2027 (FUN_00fb1af3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bbc2d; no runtime behavior is claimed.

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
00f9bc2d xor edx edx
00f9bc2f cmp dword ptr [edx*4 + 0x129a100] ecx
00f9bc36 je 0xf9bc42
00f9bc38 inc edx
00f9bc39 cmp edx 4
00f9bc3c jl 0xf9bc2f
00f9bc3e or eax 0xffffffff
00f9bc41 ret
00f9bc42 push 0xa
00f9bc44 pop eax
00f9bc45 sub eax edx
00f9bc47 ret
```

## Acceptance
The per-RVA result in [acceptance-t557.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t557.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-557` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
