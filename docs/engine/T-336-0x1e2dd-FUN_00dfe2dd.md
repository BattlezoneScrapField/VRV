# FUN_00dfe2dd (0x1e2dd)

- Ticket: T-336
- RVA: `0x1e2dd` / VA: `0xdfe2dd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 13 instructions
- Body SHA256: `57089a4d6496e4047b38a2cceae97a575b775792f502da6aee36325324a22c57`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1e2dd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e2dd.txt`

<!-- procedure-contracts: 0x1e2dd -->

## Observed static contract
- Direct callees observed: 0xc819 (FUN_00dec819)
- Direct callers observed (9 total): 0x16a261 (FUN_00f4a22a), 0x16a28d (FUN_00f4a22a), 0x16a2b0 (FUN_00f4a22a), 0x1b874a (FUN_00f983b1), 0x1b8c58 (FUN_00f983b1), 0x1b91f6 (FUN_00f983b1), 0x1c4156 (FUN_00fa3d3f), 0x21a6f8 (FUN_00ffa607)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:2, lea:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdec819

## Supported behavioral claims
This body a 13-instruction body over 28 retained bytes with 9 observed direct callers. Mnemonic profile: push:6, mov:2, lea:1, call:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xc819 (FUN_00dec819). Direct callers (sample): 0x16a261 (FUN_00f4a22a), 0x16a28d (FUN_00f4a22a), 0x16a2b0 (FUN_00f4a22a), 0x1b874a (FUN_00f983b1), 0x1b8c58 (FUN_00f983b1), 0x1b91f6 (FUN_00f983b1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e2dd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00dfe2dd push ebp
00dfe2de mov ebp esp
00dfe2e0 mov eax dword ptr [ebp + 8]
00dfe2e3 lea ecx [ebp + 0x10]
00dfe2e6 push ecx
00dfe2e7 push 0
00dfe2e9 push dword ptr [ebp + 0xc]
00dfe2ec push 0x10
00dfe2ee push eax
00dfe2ef call 0xdec819
00dfe2f4 add esp 0x14
00dfe2f7 pop ebp
00dfe2f8 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
