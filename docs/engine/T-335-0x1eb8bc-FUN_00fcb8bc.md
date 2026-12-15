# FUN_00fcb8bc (0x1eb8bc)

- Ticket: T-335
- RVA: `0x1eb8bc` / VA: `0xfcb8bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 22 instructions
- Body SHA256: `53aee84926246478ac93e09c1335dc26b2e05937938494db738d55b83fe7787b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1eb8bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eb8bc.txt`

<!-- procedure-contracts: 0x1eb8bc -->

## Observed static contract
- Direct callees observed: 0x1eb754 (FUN_00fcb754)
- Direct callers observed (2 total): 0x119dbe (unnamed), 0x1a52fb (unnamed)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 5, "returns": 2}`
- Mnemonic profile: je:5, mov:4, cmp:3, call:3, test:2, push:2, ret:2, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcb905, 0xfcb754, 0xfcb8f1, 0xfcb905, 0xfcb905, 0xfcb905

## Supported behavioral claims
This body a 22-instruction body over 74 retained bytes with 2 observed direct callers. Mnemonic profile: je:5, mov:4, cmp:3, call:3, test:2, push:2, ret:2, and:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 5, "returns": 2}. Resolved callees (sample): 0x1eb754 (FUN_00fcb754). Direct callers (sample): 0x119dbe (unnamed), 0x1a52fb (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eb8bc; no runtime behavior is claimed.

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
00fcb8bc cmp byte ptr [0x12a2390] cl
00fcb8c2 je 0xfcb905
00fcb8c4 mov byte ptr [0x12a2390] cl
00fcb8ca call 0xfcb754
00fcb8cf cmp byte ptr [0x12a2390] 0
00fcb8d6 mov ecx dword ptr [0x12a2384]
00fcb8dc je 0xfcb8f1
00fcb8de and dword ptr [0x12a2370] 0
00fcb8e5 test ecx ecx
00fcb8e7 je 0xfcb905
00fcb8e9 mov eax dword ptr [ecx]
00fcb8eb push 1
00fcb8ed call dword ptr [eax + 0x38]
00fcb8f0 ret
00fcb8f1 test ecx ecx
00fcb8f3 je 0xfcb905
00fcb8f5 cmp byte ptr [0x129aa0e] 0
00fcb8fc je 0xfcb905
00fcb8fe mov eax dword ptr [ecx]
00fcb900 push 1
00fcb902 call dword ptr [eax + 0x34]
00fcb905 ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
