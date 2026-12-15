# FUN_00ebb57d (0xdb57d)

- Ticket: T-529
- RVA: `0xdb57d` / VA: `0xebb57d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 124 bytes, decoded 124 bytes, 43 instructions
- Body SHA256: `397bed029445307f9e697dc8f53aa8ee7c7f6a4c21c28a90d98221fa0c586a0e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-529-0xdb57d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdb57d.txt`

<!-- procedure-contracts: 0xdb57d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xdac2b (FUN_00ebaa98), 0xdac61 (FUN_00ebaa98), 0xdb050 (FUN_00ebb047), 0xdb385 (FUN_00ebb0b4)
- Branch census: `{"calls_indirect": 3, "jumps_conditional": 9, "returns": 3}`
- Mnemonic profile: mov:9, je:7, test:4, call:3, pop:3, ret:3, sub:3, movss:2, comiss:2, push:1, seta:1, dec:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 0
- Image immediates referenced: 0xebb5e0, 0xebb5a9, 0x11fd520, 0xebb5e0, 0xebb5e0, 0xebb5e4, 0xebb5e0, 0xebb5e0

## Supported behavioral claims
A 43-instruction body over 124 retained bytes with 4 observed direct callers. Mnemonic profile: mov:9, je:7, test:4, call:3, pop:3, ret:3, sub:3, movss:2, comiss:2, push:1, seta:1, dec:1. Branch census: {"calls_indirect": 3, "jumps_conditional": 9, "returns": 3}. Resolved callees (sample): none. Direct callers (sample): 0xdac2b (FUN_00ebaa98), 0xdac61 (FUN_00ebaa98), 0xdb050 (FUN_00ebb047), 0xdb385 (FUN_00ebb0b4). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0xdb57d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00ebb57d push esi
00ebb57e mov esi ecx
00ebb580 mov eax dword ptr [esi]
00ebb582 call dword ptr [eax + 0xcc]
00ebb588 test al al
00ebb58a je 0xebb5e0
00ebb58c test byte ptr [esi + 0x2e8] 0xc0
00ebb593 je 0xebb5a9
00ebb595 movss xmm0 dword ptr [esi + 0x36c]
00ebb59d comiss xmm0 dword ptr [0x11fd520]
00ebb5a4 pop esi
00ebb5a5 seta al
00ebb5a8 ret
00ebb5a9 mov ecx dword ptr [esi + 0x47c]
00ebb5af test ecx ecx
00ebb5b1 je 0xebb5e0
00ebb5b3 mov eax dword ptr [ecx]
00ebb5b5 call dword ptr [eax + 0x38]
00ebb5b8 mov edx eax
00ebb5ba test edx edx
00ebb5bc je 0xebb5e0
00ebb5be mov ecx dword ptr [edx + 0x11c]
00ebb5c4 sub ecx 5
00ebb5c7 je 0xebb5e4
00ebb5c9 sub ecx 1
00ebb5cc je 0xebb5e0
00ebb5ce dec ecx
00ebb5cf sub ecx 1
00ebb5d2 je 0xebb5e0
00ebb5d4 mov eax dword ptr [edx]
00ebb5d6 mov ecx edx
00ebb5d8 call dword ptr [eax + 0x50]
```

## Acceptance
The per-RVA result in [acceptance-t529.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t529.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-529` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
