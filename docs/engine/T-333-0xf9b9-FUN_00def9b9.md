# FUN_00def9b9 (0xf9b9)

- Ticket: T-333
- RVA: `0xf9b9` / VA: `0xdef9b9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `20bc26d0417c5e45815129ce145ff8074b9152dfdadd235430dda040ea47ec3a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xf9b9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf9b9.txt`

<!-- procedure-contracts: 0xf9b9 -->

## Observed static contract
- Direct callees observed: 0x1effd1 (FUN_00fcffd1), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11c0078, 0xfcffd1, 0xdef9f3, 0xdef9e6, 0xfceb03, 0xdef9f3, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1effd1 (FUN_00fcffd1), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf9b9; no runtime behavior is claimed.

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
00def9b9 push ebp
00def9ba mov ebp esp
00def9bc push esi
00def9bd mov esi ecx
00def9bf mov dword ptr [esi] 0x11c0078
00def9c5 call 0xfcffd1
00def9ca test byte ptr [ebp + 8] 1
00def9ce je 0xdef9f3
00def9d0 test byte ptr [ebp + 8] 4
00def9d4 jne 0xdef9e6
00def9d6 and dword ptr [esi + 0x2e0] 0
00def9dd mov ecx esi
00def9df call 0xfceb03
00def9e4 jmp 0xdef9f3
00def9e6 push 0x430
00def9eb push esi
00def9ec call 0xdeabb0
00def9f1 pop ecx
00def9f2 pop ecx
00def9f3 mov eax esi
00def9f5 pop esi
00def9f6 pop ebp
00def9f7 ret 4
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
