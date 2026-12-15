# FUN_00defe1c (0xfe1c)

- Ticket: T-334
- RVA: `0xfe1c` / VA: `0xdefe1c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `eb092045410be60d042d67b6ecb7d11d00765d8832a0c6c2159a871837c9747b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xfe1c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfe1c.txt`

<!-- procedure-contracts: 0xfe1c -->

## Observed static contract
- Direct callees observed: 0xd0fd9 (~ExternalContextBase), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb0fd9, 0xdefe4a, 0xdefe40, 0x110c88b, 0xdefe4a, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xd0fd9 (~ExternalContextBase), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfe1c; no runtime behavior is claimed.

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
00defe1c push ebp
00defe1d mov ebp esp
00defe1f push esi
00defe20 mov esi ecx
00defe22 call 0xeb0fd9
00defe27 test byte ptr [ebp + 8] 1
00defe2b je 0xdefe4a
00defe2d test byte ptr [ebp + 8] 4
00defe31 jne 0xdefe40
00defe33 push esi
00defe34 mov ecx 0x14b3280
00defe39 call 0x110c88b
00defe3e jmp 0xdefe4a
00defe40 push 0x64
00defe42 push esi
00defe43 call 0xdeabb0
00defe48 pop ecx
00defe49 pop ecx
00defe4a mov eax esi
00defe4c pop esi
00defe4d pop ebp
00defe4e ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
