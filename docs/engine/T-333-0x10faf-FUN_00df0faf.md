# FUN_00df0faf (0x10faf)

- Ticket: T-333
- RVA: `0x10faf` / VA: `0xdf0faf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `dff7cc43a7dae2b0cb374450db2f1b423bb4fdc50a16eeb6b1d6cdc91908a06c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x10faf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10faf.txt`

<!-- procedure-contracts: 0x10faf -->

## Observed static contract
- Direct callees observed: 0xe6af8 (FUN_00ec6af8), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xec6af8, 0xdf0fe0, 0xdf0fd3, 0x110c88b, 0xdf0fe0, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6af8 (FUN_00ec6af8), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10faf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00df0faf push ebp
00df0fb0 mov ebp esp
00df0fb2 push esi
00df0fb3 mov esi ecx
00df0fb5 call 0xec6af8
00df0fba test byte ptr [ebp + 8] 1
00df0fbe je 0xdf0fe0
00df0fc0 test byte ptr [ebp + 8] 4
00df0fc4 jne 0xdf0fd3
00df0fc6 push esi
00df0fc7 mov ecx 0x14b3ad8
00df0fcc call 0x110c88b
00df0fd1 jmp 0xdf0fe0
00df0fd3 push 0x158
00df0fd8 push esi
00df0fd9 call 0xdeabb0
00df0fde pop ecx
00df0fdf pop ecx
00df0fe0 mov eax esi
00df0fe2 pop esi
00df0fe3 pop ebp
00df0fe4 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
