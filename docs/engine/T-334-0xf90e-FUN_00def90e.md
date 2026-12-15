# FUN_00def90e (0xf90e)

- Ticket: T-334
- RVA: `0xf90e` / VA: `0xdef90e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `e5da085673d6a56f74d7348d43a6eaf49b120904a67e59ae3a13c2f801758e70`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf90e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf90e.txt`

<!-- procedure-contracts: 0xf90e -->

## Observed static contract
- Direct callees observed: 0xcbd21 (FUN_00eabd21), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeabd21, 0xdef93f, 0xdef932, 0x110c88b, 0xdef93f, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xcbd21 (FUN_00eabd21), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf90e; no runtime behavior is claimed.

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
00def90e push ebp
00def90f mov ebp esp
00def911 push esi
00def912 mov esi ecx
00def914 call 0xeabd21
00def919 test byte ptr [ebp + 8] 1
00def91d je 0xdef93f
00def91f test byte ptr [ebp + 8] 4
00def923 jne 0xdef932
00def925 push esi
00def926 mov ecx 0x14adbf0
00def92b call 0x110c88b
00def930 jmp 0xdef93f
00def932 push 0x88
00def937 push esi
00def938 call 0xdeabb0
00def93d pop ecx
00def93e pop ecx
00def93f mov eax esi
00def941 pop esi
00def942 pop ebp
00def943 ret 4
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
