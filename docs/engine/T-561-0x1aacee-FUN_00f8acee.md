# FUN_00f8acee (0x1aacee)

- Ticket: T-561
- RVA: `0x1aacee` / VA: `0xf8acee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 23 bytes, decoded 23 bytes, 10 instructions
- Body SHA256: `f904d32d98669fc32110242f45f20971d6d4cbc1ff297d9a32073a92672abaa8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-561-0x1aacee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aacee.txt`

<!-- procedure-contracts: 0x1aacee -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xb92c8 (FUN_00e992a0), 0x12b19e (FUN_00f0b17c), 0x138e44 (FUN_00f18e1c), 0x14cb4c (FUN_00f2cb2a)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:1, cmp:1, ja:1, jmp:1, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf8acff, 0xf8ad01

## Supported behavioral claims
A 10-instruction body over 23 retained bytes with 4 observed direct callers. Mnemonic profile: mov:3, push:1, cmp:1, ja:1, jmp:1, xor:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xb92c8 (FUN_00e992a0), 0x12b19e (FUN_00f0b17c), 0x138e44 (FUN_00f18e1c), 0x14cb4c (FUN_00f2cb2a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aacee; no runtime behavior is claimed.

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
00f8acee push ebp
00f8acef mov ebp esp
00f8acf1 mov eax dword ptr [ebp + 8]
00f8acf4 cmp eax 0xa
00f8acf7 ja 0xf8acff
00f8acf9 mov eax dword ptr [ecx + eax*4 + 0x2c]
00f8acfd jmp 0xf8ad01
00f8acff xor eax eax
00f8ad01 pop ebp
00f8ad02 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t561.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t561.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-561` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
