# FUN_00f26bed (0x146bed)

- Ticket: T-443
- RVA: `0x146bed` / VA: `0xf26bed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 17 instructions
- Body SHA256: `dfb4c8ac2999c194cb47700fbaf24a8c2ef3a60a1af1ddde0fa4a4f632c246c1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-443-0x146bed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x146bed.txt`

<!-- procedure-contracts: 0x146bed -->

## Observed static contract
- Direct callees observed: 0x1aae2c (FUN_00f8ae2c)
- Direct callers observed (1 total): 0x138ec2 (FUN_00f18e1c)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:3, mov:3, pop:3, sub:2, je:2, jmp:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf26c07, 0xf26c03, 0xf1fe8c, 0xf26c09, 0xf8ae2c

## Supported behavioral claims
This body a 17-instruction body over 40 retained bytes with 1 observed direct callers. Mnemonic profile: push:3, mov:3, pop:3, sub:2, je:2, jmp:2, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1aae2c (FUN_00f8ae2c). Direct callers (sample): 0x138ec2 (FUN_00f18e1c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x146bed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00f26bed push ebp
00f26bee mov ebp esp
00f26bf0 mov eax dword ptr [ebp + 0xc]
00f26bf3 sub eax 5
00f26bf6 je 0xf26c07
00f26bf8 sub eax 1
00f26bfb je 0xf26c03
00f26bfd pop ebp
00f26bfe jmp 0xf1fe8c
00f26c03 push 7
00f26c05 jmp 0xf26c09
00f26c07 push 0xa
00f26c09 pop edx
00f26c0a call 0xf8ae2c
00f26c0f mov al 1
00f26c11 pop ebp
00f26c12 ret 8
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
