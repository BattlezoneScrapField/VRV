# `scalar_deleting_destructor' (0x3798c)

- Ticket: T-331
- RVA: `0x3798c` / VA: `0xe1798c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 16 instructions
- Body SHA256: `6dada29902e15ec3aa5f240dcdfeea2c105e713f2c4eb6c2651ef71164b9eff4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x3798c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3798c.txt`

<!-- procedure-contracts: 0x3798c -->

## Observed static contract
- Direct callees observed: 0x215503 (FUN_00ff5503), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xff5503, 0xe179a7, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x215503 (FUN_00ff5503), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3798c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e1798c push ebp
00e1798d mov ebp esp
00e1798f push esi
00e17990 mov esi ecx
00e17992 call 0xff5503
00e17997 test byte ptr [ebp + 8] 1
00e1799b je 0xe179a7
00e1799d push 0x64
00e1799f push esi
00e179a0 call 0xe52e8d
00e179a5 pop ecx
00e179a6 pop ecx
00e179a7 mov eax esi
00e179a9 pop esi
00e179aa pop ebp
00e179ab ret 4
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
