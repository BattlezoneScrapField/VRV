# FUN_00e6dfa0 (0x8dfa0)

- Ticket: T-619
- RVA: `0x8dfa0` / VA: `0xe6dfa0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 20 instructions
- Body SHA256: `58ea146333c9d3df946f22a93eb460c9c81fd569be269fc091e2eb2333691089`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-619-0x8dfa0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x8dfa0.txt`

<!-- procedure-contracts: 0x8dfa0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x8d99b (FUN_00e6d770), 0x8e09a (FUN_00e6e040)
- Branch census: `{"jumps_conditional": 2, "returns": 3}`
- Mnemonic profile: mov:3, cmp:3, pop:3, ret:3, je:2, xor:2, push:1, and:1, setne:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf00000, 0xe6dfd3, 0xe6dfcc

## Supported behavioral claims
A 20-instruction body over 55 retained bytes with 2 observed direct callers. Mnemonic profile: mov:3, cmp:3, pop:3, ret:3, je:2, xor:2, push:1, and:1, setne:1, add:1. Branch census: {"jumps_conditional": 2, "returns": 3}. Resolved callees (sample): none. Direct callers (sample): 0x8d99b (FUN_00e6d770), 0x8e09a (FUN_00e6e040). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x8dfa0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00e6dfa0 push ebp
00e6dfa1 mov ebp esp
00e6dfa3 mov ecx dword ptr [ebp + 8]
00e6dfa6 and ecx 0xf00000
00e6dfac cmp ecx 0x100000
00e6dfb2 je 0xe6dfd3
00e6dfb4 cmp ecx 0x200000
00e6dfba je 0xe6dfcc
00e6dfbc xor eax eax
00e6dfbe cmp ecx 0x300000
00e6dfc4 setne al
00e6dfc7 add eax 2
00e6dfca pop ebp
00e6dfcb ret
00e6dfcc mov eax 1
00e6dfd1 pop ebp
00e6dfd2 ret
00e6dfd3 xor eax eax
00e6dfd5 pop ebp
00e6dfd6 ret
```

## Acceptance
The per-RVA result in [acceptance-t619.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t619.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-619` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
