# FUN_00e1d4db (0x3d4db)

- Ticket: T-331
- RVA: `0x3d4db` / VA: `0xe1d4db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `1363330b31cecc51c3df83e5db9e758aefa3f08e2d6fd45ee0ac55e4ad6723ca`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x3d4db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3d4db.txt`

<!-- procedure-contracts: 0x3d4db -->

## Observed static contract
- Direct callees observed: 0x15259d (FUN_00f3259d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x119b210, 0xf3259d, 0xe1d515, 0xe1d508, 0xfceb03, 0xe1d515, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x15259d (FUN_00f3259d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3d4db; no runtime behavior is claimed.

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
00e1d4db push ebp
00e1d4dc mov ebp esp
00e1d4de push esi
00e1d4df mov esi ecx
00e1d4e1 mov dword ptr [esi] 0x119b210
00e1d4e7 call 0xf3259d
00e1d4ec test byte ptr [ebp + 8] 1
00e1d4f0 je 0xe1d515
00e1d4f2 test byte ptr [ebp + 8] 4
00e1d4f6 jne 0xe1d508
00e1d4f8 and dword ptr [esi + 0x2e0] 0
00e1d4ff mov ecx esi
00e1d501 call 0xfceb03
00e1d506 jmp 0xe1d515
00e1d508 push 0x840
00e1d50d push esi
00e1d50e call 0xdeabb0
00e1d513 pop ecx
00e1d514 pop ecx
00e1d515 mov eax esi
00e1d517 pop esi
00e1d518 pop ebp
00e1d519 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
