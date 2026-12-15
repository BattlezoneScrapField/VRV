# FUN_00edc06f (0xfc06f)

- Ticket: T-535
- RVA: `0xfc06f` / VA: `0xedc06f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 101 bytes, decoded 101 bytes, 27 instructions
- Body SHA256: `e2f0d31cc183f18694f69992cd75bd53995f5c595ce612e091cf91a34715b9dd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-535-0xfc06f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfc06f.txt`

<!-- procedure-contracts: 0xfc06f -->

## Observed static contract
- Direct callees observed: 0x195ab2 (FUN_00f75ab2), 0x118a0c (FUN_00ef8a0c), 0x11ddab (FUN_00efddab), 0x1244f7 (FUN_00f044f7), 0x1a62fe (FUN_00f862fe), 0x14f2ca (FUN_00f2f2ca), 0x14f2da (FUN_00f2f2da), 0x28244b (FUN_0106244b)
- Direct callers observed (1 total): 0xfc2d9 (FUN_00edc20e)
- Branch census: `{"calls_direct": 14, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: call:15, push:4, mov:3, test:1, jne:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf75ab2, 0xef8a0c, 0xefddab, 0xf044f7, 0xf862fe, 0xf2f2ca, 0xf2f2da, 0x106244b

## Supported behavioral claims
A 27-instruction body over 101 retained bytes with 1 observed direct caller. Mnemonic profile: call:15, push:4, mov:3, test:1, jne:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 14, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x195ab2 (FUN_00f75ab2), 0x118a0c (FUN_00ef8a0c), 0x11ddab (FUN_00efddab), 0x1244f7 (FUN_00f044f7), 0x1a62fe (FUN_00f862fe), 0x14f2ca (FUN_00f2f2ca). Direct callers (sample): 0xfc2d9 (FUN_00edc20e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfc06f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00edc06f push ebp
00edc070 mov ebp esp
00edc072 push ecx
00edc073 push ebx
00edc074 mov bl byte ptr [0x1263521]
00edc07a call 0xf75ab2
00edc07f call 0xef8a0c
00edc084 call 0xefddab
00edc089 call 0xf044f7
00edc08e call 0xf862fe
00edc093 mov cl bl
00edc095 call 0xf2f2ca
00edc09a call 0xf2f2da
00edc09f call 0x106244b
00edc0a4 call 0x10f6c90
00edc0a9 call 0xed227e
00edc0ae push 0xfa
00edc0b3 call dword ptr [0x1133130]
00edc0b9 call 0x10f6dba
00edc0be call 0xdf6250
00edc0c3 test bl bl
00edc0c5 jne 0xedc0cc
00edc0c7 call 0xedd7e2
00edc0cc call 0xfb5b1a
00edc0d1 pop ebx
00edc0d2 leave
00edc0d3 ret
```

## Acceptance
The per-RVA result in [acceptance-t535.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t535.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-535` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
