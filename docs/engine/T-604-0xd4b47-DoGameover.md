# DoGameover (0xd4b47)

- Ticket: T-604
- RVA: `0xd4b47` / VA: `0xeb4b47`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 15 instructions
- Body SHA256: `9efcb78d06c1f41e877a4c3e3bb508f32c1b9f6fb903a58e1c8a0a94092fefc5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4b47.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4b47.txt`

<!-- procedure-contracts: 0xd4b47 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, cmp:2, pop:2, push:1, jne:1, je:1, movss:1, addss:1, jmp:1, ret:1
- SSE/FPU mnemonics: addss, movss
- Stack memory operands: 1
- Image immediates referenced: 0xeb4b80, 0xeb4b80, 0x1185cf0, 0xe7fcf0

## Supported behavioral claims
A 15-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, cmp:2, pop:2, push:1, jne:1, je:1, movss:1, addss:1, jmp:1, ret:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: addss, movss. These are static observations from the retained linear decode of 0xd4b47; no runtime behavior is claimed.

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
00eb4b47 push ebp
00eb4b48 mov ebp esp
00eb4b4a cmp byte ptr [0x12a220a] 0
00eb4b51 jne 0xeb4b80
00eb4b53 cmp byte ptr [0x129aa0d] 0
00eb4b5a je 0xeb4b80
00eb4b5c mov eax dword ptr [0x12a8e18]
00eb4b61 mov ecx 0x1185cf0
00eb4b66 mov byte ptr [0x12a220a] 1
00eb4b6d movss xmm0 dword ptr [eax + 0xb0]
00eb4b75 addss xmm0 dword ptr [ebp + 8]
00eb4b7a pop ebp
00eb4b7b jmp 0xe7fcf0
00eb4b80 pop ebp
00eb4b81 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
