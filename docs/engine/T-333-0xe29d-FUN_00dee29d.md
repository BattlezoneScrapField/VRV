# FUN_00dee29d (0xe29d)

- Ticket: T-333
- RVA: `0xe29d` / VA: `0xdee29d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `5d526cc92e47fff0e2845dff201d66975ec99bf21483d0ccc2a6eb6e50e9c9d5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xe29d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe29d.txt`

<!-- procedure-contracts: 0xe29d -->

## Observed static contract
- Direct callees observed: 0x13e098 (FUN_00f1e098), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x119fd8c, 0xf1e098, 0xdee2d7, 0xdee2ca, 0xfceb03, 0xdee2d7, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x13e098 (FUN_00f1e098), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe29d; no runtime behavior is claimed.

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
00dee29d push ebp
00dee29e mov ebp esp
00dee2a0 push esi
00dee2a1 mov esi ecx
00dee2a3 mov dword ptr [esi] 0x119fd8c
00dee2a9 call 0xf1e098
00dee2ae test byte ptr [ebp + 8] 1
00dee2b2 je 0xdee2d7
00dee2b4 test byte ptr [ebp + 8] 4
00dee2b8 jne 0xdee2ca
00dee2ba and dword ptr [esi + 0x2e0] 0
00dee2c1 mov ecx esi
00dee2c3 call 0xfceb03
00dee2c8 jmp 0xdee2d7
00dee2ca push 0x940
00dee2cf push esi
00dee2d0 call 0xdeabb0
00dee2d5 pop ecx
00dee2d6 pop ecx
00dee2d7 mov eax esi
00dee2d9 pop esi
00dee2da pop ebp
00dee2db ret 4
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
