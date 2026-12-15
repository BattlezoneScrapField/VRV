# SetPower (0xd30d3)

- Ticket: T-476
- RVA: `0xd30d3` / VA: `0xeb30d3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 52 bytes, decoded 52 bytes, 23 instructions
- Body SHA256: `d3ea3be47af37a17291e152aa279f46ebb05b527aaa89c092e8496297d581d09`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-476-0xd30d3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd30d3.txt`

<!-- procedure-contracts: 0xd30d3 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: mov:9, cmp:2, xor:2, pop:2, ret:2, push:1, ja:1, jmp:1, test:1, je:1, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb30e7, 0xeb30e9, 0xeb3103, 0xeb30ff

## Supported behavioral claims
A 23-instruction body over 52 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, cmp:2, xor:2, pop:2, ret:2, push:1, ja:1, jmp:1, test:1, je:1, jle:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd30d3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00eb30d3 push ebp
00eb30d4 mov ebp esp
00eb30d6 mov eax dword ptr [ebp + 8]
00eb30d9 cmp eax 0xf
00eb30dc ja 0xeb30e7
00eb30de mov eax dword ptr [eax*4 + 0x126d940]
00eb30e5 jmp 0xeb30e9
00eb30e7 xor eax eax
00eb30e9 test eax eax
00eb30eb je 0xeb3103
00eb30ed mov ecx dword ptr [ebp + 0xc]
00eb30f0 mov edx dword ptr [eax + 0xc]
00eb30f3 mov dword ptr [eax + 8] ecx
00eb30f6 cmp ecx edx
00eb30f8 jle 0xeb30ff
00eb30fa mov dword ptr [eax + 8] edx
00eb30fd mov ecx edx
00eb30ff mov eax ecx
00eb3101 pop ebp
00eb3102 ret
00eb3103 xor eax eax
00eb3105 pop ebp
00eb3106 ret
```

## Acceptance
The per-RVA result in [acceptance-t476.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t476.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-476` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
