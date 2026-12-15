# FUN_00fbca13 (0x1dca13)

- Ticket: T-337
- RVA: `0x1dca13` / VA: `0xfbca13`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 20 instructions
- Body SHA256: `c6f805a2ce6c02d61ed99e8a9f91a8dc7e321529ab508dc0858e29240549437f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1dca13.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dca13.txt`

<!-- procedure-contracts: 0x1dca13 -->

## Observed static contract
- Direct callees observed: 0x1e0590 (FUN_00fc0590), 0x1e0928 (FUN_00fc0928)
- Direct callers observed (1 total): 0x1d37f9 (FUN_00fb37d4)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:3, mov:3, imul:2, add:2, call:2, cmp:1, jl:1, and:1, lea:1, test:1, je:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xfbca51, 0xfc0590, 0xfbca51, 0xfc0928

## Supported behavioral claims
This body a 20-instruction body over 66 retained bytes with 1 observed direct callers. Mnemonic profile: push:3, mov:3, imul:2, add:2, call:2, cmp:1, jl:1, and:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1e0590 (FUN_00fc0590), 0x1e0928 (FUN_00fc0928). Direct callers (sample): 0x1d37f9 (FUN_00fb37d4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dca13; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00fbca13 push ebp
00fbca14 mov ebp esp
00fbca16 imul edx dword ptr [ebp + 8] 0x3e010
00fbca1d mov ecx dword ptr [ecx + 0x1f0]
00fbca23 mov eax dword ptr [ebp + 0xc]
00fbca26 cmp eax dword ptr [ecx + edx]
00fbca29 jl 0xfbca51
00fbca2b and eax 0x1ff
00fbca30 imul eax eax 0x1f0
00fbca36 add eax ecx
00fbca38 lea ecx [edx + 0x10]
00fbca3b add ecx eax
00fbca3d call 0xfc0590
00fbca42 test al al
00fbca44 je 0xfbca51
00fbca46 push dword ptr [ebp + 0x14]
00fbca49 push dword ptr [ebp + 0x10]
00fbca4c call 0xfc0928
00fbca51 pop ebp
00fbca52 ret 0x10
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
