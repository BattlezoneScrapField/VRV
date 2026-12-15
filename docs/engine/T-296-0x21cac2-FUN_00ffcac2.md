# FUN_00ffcac2 (0x21cac2)

- Ticket: T-296
- RVA: `0x21cac2` / VA: `0xffcac2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 22 instructions
- Body SHA256: `7e28393858b13c8ce456aef872c33b32fb26a6af9f65a6c7ff3b7ded6b4e61bc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-296-0x21cac2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21cac2.txt`

<!-- procedure-contracts: 0x21cac2 -->

## Observed static contract
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (6 total): 0x11a591 (unnamed), 0x11bfc3 (unnamed), 0x11d16c (FUN_00efd0e7), 0x11dcce (FUN_00efdc49), 0x193531 (FUN_00f72e26), 0x21b3da (FUN_00ffb3a7)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:3, pop:3, call:2, add:1, xor:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe5458d, 0x1133958

## Supported behavioral claims
This body a 22-instruction body over 45 retained bytes with 6 observed direct callers. Mnemonic profile: push:10, mov:3, pop:3, call:2, add:1, xor:1, inc:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset). Direct callers (sample): 0x11a591 (unnamed), 0x11bfc3 (unnamed), 0x11d16c (FUN_00efd0e7), 0x11dcce (FUN_00efdc49), 0x193531 (FUN_00f72e26), 0x21b3da (FUN_00ffb3a7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21cac2; no runtime behavior is claimed.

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
00ffcac2 push ebx
00ffcac3 push esi
00ffcac4 push edi
00ffcac5 mov ebx 0x100
00ffcaca mov edi 0xb6916a0
00ffcacf push ebx
00ffcad0 push 0
00ffcad2 push edi
00ffcad3 mov esi ecx
00ffcad5 call 0xe5458d
00ffcada push -1
00ffcadc push esi
00ffcadd push ebx
00ffcade push edi
00ffcadf call dword ptr [0x1133958]
00ffcae5 add esp 0x1c
00ffcae8 xor eax eax
00ffcaea inc eax
00ffcaeb pop edi
00ffcaec pop esi
00ffcaed pop ebx
00ffcaee ret
```

## Acceptance
The per-RVA result in [acceptance-t296.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t296.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-296` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
