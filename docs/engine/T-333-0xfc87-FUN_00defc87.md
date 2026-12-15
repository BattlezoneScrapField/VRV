# FUN_00defc87 (0xfc87)

- Ticket: T-333
- RVA: `0xfc87` / VA: `0xdefc87`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `270b9d85eed82d3e9082659439bdfa6e1cd13688f0aece092414a7e7147f467f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xfc87.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfc87.txt`

<!-- procedure-contracts: 0xfc87 -->

## Observed static contract
- Direct callees observed: 0xcee8b (FUN_00eaee8b), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeaee8b, 0xdefcb8, 0xdefcab, 0x110c88b, 0xdefcb8, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xcee8b (FUN_00eaee8b), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfc87; no runtime behavior is claimed.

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
00defc87 push ebp
00defc88 mov ebp esp
00defc8a push esi
00defc8b mov esi ecx
00defc8d call 0xeaee8b
00defc92 test byte ptr [ebp + 8] 1
00defc96 je 0xdefcb8
00defc98 test byte ptr [ebp + 8] 4
00defc9c jne 0xdefcab
00defc9e push esi
00defc9f mov ecx 0x14b30c0
00defca4 call 0x110c88b
00defca9 jmp 0xdefcb8
00defcab push 0x158
00defcb0 push esi
00defcb1 call 0xdeabb0
00defcb6 pop ecx
00defcb7 pop ecx
00defcb8 mov eax esi
00defcba pop esi
00defcbb pop ebp
00defcbc ret 4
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
