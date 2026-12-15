# FUN_00f7aeae (0x19aeae)

- Ticket: T-516
- RVA: `0x19aeae` / VA: `0xf7aeae`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 16 instructions
- Body SHA256: `bdcecd6330b859c04b416c68cecd48b4c0d663c21ca4db9a14a479e12f94172f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-516-0x19aeae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19aeae.txt`

<!-- procedure-contracts: 0x19aeae -->

## Observed static contract
- Direct callees observed: 0x14ef5c (FUN_00f2ef5c), 0x14f4c6 (FUN_00f2f4c6), 0x14f4c6 (FUN_00f2f4c6)
- Direct callers observed (5 total): 0x199d93 (FUN_00f79d44), 0x19acaa (unnamed), 0x1a940a (FUN_00f89251), 0x1a942c (FUN_00f89251), 0x1a9456 (FUN_00f89251)
- Branch census: `{"calls_direct": 3, "jumps_direct": 1}`
- Mnemonic profile: mov:5, call:3, push:2, xor:2, pop:2, inc:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf79d44, 0xf2ef5c, 0xf79729, 0xf2f4c6, 0xf2f4c6, 0xf2f4c6

## Supported behavioral claims
A 16-instruction body over 46 retained bytes with 5 observed direct callers. Mnemonic profile: mov:5, call:3, push:2, xor:2, pop:2, inc:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_direct": 1}. Resolved callees (sample): 0x14ef5c (FUN_00f2ef5c), 0x14f4c6 (FUN_00f2f4c6), 0x14f4c6 (FUN_00f2f4c6). Direct callers (sample): 0x199d93 (FUN_00f79d44), 0x19acaa (unnamed), 0x1a940a (FUN_00f89251), 0x1a942c (FUN_00f89251), 0x1a9456 (FUN_00f89251). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19aeae; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00f7aeae push esi
00f7aeaf mov ecx 0xf79d44
00f7aeb4 call 0xf2ef5c
00f7aeb9 mov esi 0xf79729
00f7aebe xor edx edx
00f7aec0 mov ecx esi
00f7aec2 call 0xf2f4c6
00f7aec7 xor edx edx
00f7aec9 mov ecx esi
00f7aecb inc edx
00f7aecc call 0xf2f4c6
00f7aed1 push 2
00f7aed3 pop edx
00f7aed4 mov ecx esi
00f7aed6 pop esi
00f7aed7 jmp 0xf2f4c6
```

## Acceptance
The per-RVA result in [acceptance-t516.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t516.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-516` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
