# FUN_00f3cbd9 (0x15cbd9)

- Ticket: T-336
- RVA: `0x15cbd9` / VA: `0xf3cbd9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 15 instructions
- Body SHA256: `78499712b24ae11bfd8f587882c2059f347126f3ddf5d443bd53a5c8a23c72a9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x15cbd9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x15cbd9.txt`

<!-- procedure-contracts: 0x15cbd9 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (12 total): 0xae39c (FUN_00e8e278), 0xae458 (FUN_00e8e278), 0xae464 (FUN_00e8e278), 0x14bf52 (FUN_00f2bd8e), 0x14cf71 (FUN_00f2cf08), 0x14d08e (FUN_00f2cfc7), 0x1528df (FUN_00f3270f), 0x157207 (FUN_00f37161)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: xor:5, mov:4, push:1, cmp:1, ja:1, jmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf3cbff, 0x117955c, 0xf3cc01

## Supported behavioral claims
This body a 15-instruction body over 44 retained bytes with 12 observed direct callers. Mnemonic profile: xor:5, mov:4, push:1, cmp:1, ja:1, jmp:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xae39c (FUN_00e8e278), 0xae458 (FUN_00e8e278), 0xae464 (FUN_00e8e278), 0x14bf52 (FUN_00f2bd8e), 0x14cf71 (FUN_00f2cf08), 0x14d08e (FUN_00f2cfc7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x15cbd9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00f3cbd9 push ebp
00f3cbda mov ebp esp
00f3cbdc mov edx dword ptr [ebp + 8]
00f3cbdf cmp edx 4
00f3cbe2 ja 0xf3cbff
00f3cbe4 mov eax dword ptr [ecx + 0x614]
00f3cbea xor eax ecx
00f3cbec xor eax 0x822381e4
00f3cbf1 mov eax dword ptr [eax + edx*4]
00f3cbf4 xor eax dword ptr [edx*4 + 0x117955c]
00f3cbfb xor eax ecx
00f3cbfd jmp 0xf3cc01
00f3cbff xor eax eax
00f3cc01 pop ebp
00f3cc02 ret 4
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
