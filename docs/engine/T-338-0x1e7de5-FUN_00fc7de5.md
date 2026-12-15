# FUN_00fc7de5 (0x1e7de5)

- Ticket: T-338
- RVA: `0x1e7de5` / VA: `0xfc7de5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 22 instructions
- Body SHA256: `f9b83e191bdd804ced12a0df8f26fc0beb7cd76271345e1ec1be509d5a73a566`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1e7de5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e7de5.txt`

<!-- procedure-contracts: 0x1e7de5 -->

## Observed static contract
- Direct callees observed: 0x72e5d (FUN_00e52e5d), 0x1e7496 (FUN_00fc7496)
- Direct callers observed (1 total): 0xfc65e (FUN_00edc636)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, pop:3, call:2, cmp:1, jne:1, xor:1, rep stosd:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfc7e16, 0xe52e5d, 0xfc7496

## Supported behavioral claims
This body a 22-instruction body over 51 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:5, pop:3, call:2, cmp:1, jne:1, xor:1, rep stosd:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e5d (FUN_00e52e5d), 0x1e7496 (FUN_00fc7496). Direct callers (sample): 0xfc65e (FUN_00edc636). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e7de5; no runtime behavior is claimed.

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
00fc7de5 push ebp
00fc7de6 mov ebp esp
00fc7de8 push ecx
00fc7de9 cmp dword ptr [0x12a21a4] 0
00fc7df0 jne 0xfc7e16
00fc7df2 push edi
00fc7df3 push 0x24
00fc7df5 call 0xe52e5d
00fc7dfa pop ecx
00fc7dfb mov edx eax
00fc7dfd xor eax eax
00fc7dff push 9
00fc7e01 pop ecx
00fc7e02 mov edi edx
00fc7e04 mov dword ptr [ebp - 4] edx
00fc7e07 rep stosd dword ptr es:[edi] eax
00fc7e09 mov ecx edx
00fc7e0b call 0xfc7496
00fc7e10 mov dword ptr [0x12a21a4] eax
00fc7e15 pop edi
00fc7e16 leave
00fc7e17 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
