# FUN_00fd93cd (0x1f93cd)

- Ticket: T-336
- RVA: `0x1f93cd` / VA: `0xfd93cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 91 bytes, decoded 91 bytes, 26 instructions
- Body SHA256: `3abfbf4cc830761d154c1f07d14fe14c5c013e9601423feaea3b1daecb78a1ad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1f93cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f93cd.txt`

<!-- procedure-contracts: 0x1f93cd -->

## Observed static contract
- Direct callees observed: 0x204c2f (FUN_00fe4c2f)
- Direct callers observed (1 total): 0x56dc (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:7, stosd:3, pop:2, call:1, xor:1, and:1, or:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b7c90, 0xfe4c2f, 0x11b7ca0

## Supported behavioral claims
This body a 26-instruction body over 91 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, push:7, stosd:3, pop:2, call:1, xor:1, and:1, or:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x204c2f (FUN_00fe4c2f). Direct callers (sample): 0x56dc (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f93cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00fd93cd push ebp
00fd93ce mov ebp esp
00fd93d0 push ecx
00fd93d1 push esi
00fd93d2 push edi
00fd93d3 push ecx
00fd93d4 push 0x11b7c90
00fd93d9 mov esi 0x16b0bb0
00fd93de push 0x44495350
00fd93e3 mov ecx esi
00fd93e5 call 0xfe4c2f
00fd93ea xor eax eax
00fd93ec mov dword ptr [0x16b0bb0] 0x11b7ca0
00fd93f6 mov edi 0x16b12e0
00fd93fb stosd dword ptr es:[edi] eax
00fd93fc stosd dword ptr es:[edi] eax
00fd93fd stosd dword ptr es:[edi] eax
00fd93fe mov eax esi
00fd9400 and dword ptr [0x16b12e4] 0
00fd9407 or dword ptr [0x16b12e8] 0xffffffff
00fd940e pop edi
00fd940f mov dword ptr [0x16b1264] 0x42480000
00fd9419 mov dword ptr [0x16b12e0] 0x3f800000
00fd9423 pop esi
00fd9424 leave
00fd9425 ret 0xc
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
