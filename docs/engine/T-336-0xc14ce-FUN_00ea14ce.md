# FUN_00ea14ce (0xc14ce)

- Ticket: T-336
- RVA: `0xc14ce` / VA: `0xea14ce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 19 instructions
- Body SHA256: `025d6c083a74f85272c8f590f4949caa93cb4d017adfe25bd356b48c54642c57`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xc14ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc14ce.txt`

<!-- procedure-contracts: 0xc14ce -->

## Observed static contract
- Direct callees observed: 0xc0fd2 (FUN_00ea0fd2), 0xc117c (FUN_00ea117c)
- Direct callers observed (1 total): 0xc157c (FUN_00ea1551)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 2}`
- Mnemonic profile: sub:4, je:3, dec:2, push:2, call:2, ret:2, jmp:2, mov:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xea14ff, 0xea14fa, 0xea14f2, 0xea14f1, 0xea0fd2, 0xea117c, 0xec6a84, 0xec7be5

## Supported behavioral claims
This body a 19-instruction body over 54 retained bytes with 1 observed direct callers. Mnemonic profile: sub:4, je:3, dec:2, push:2, call:2, ret:2, jmp:2, mov:1. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 2}. Resolved callees (sample): 0xc0fd2 (FUN_00ea0fd2), 0xc117c (FUN_00ea117c). Direct callers (sample): 0xc157c (FUN_00ea1551). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc14ce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00ea14ce mov eax dword ptr [ecx + 0x11c]
00ea14d4 dec eax
00ea14d5 sub eax 1
00ea14d8 je 0xea14ff
00ea14da sub eax 1
00ea14dd je 0xea14fa
00ea14df dec eax
00ea14e0 sub eax 1
00ea14e3 je 0xea14f2
00ea14e5 sub eax 0xb
00ea14e8 jne 0xea14f1
00ea14ea push 1
00ea14ec call 0xea0fd2
00ea14f1 ret
00ea14f2 push 1
00ea14f4 call 0xea117c
00ea14f9 ret
00ea14fa jmp 0xec6a84
00ea14ff jmp 0xec7be5
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
