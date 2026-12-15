# FUN_00ec3ee5 (0xe3ee5)

- Ticket: T-546
- RVA: `0xe3ee5` / VA: `0xec3ee5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 453 bytes, decoded 453 bytes, 91 instructions
- Body SHA256: `0c227598a8494a03db3350ec5b6323186b04cf1b3a90c23de8c2e54bf84d5a56`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-546-0xe3ee5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe3ee5.txt`

<!-- procedure-contracts: 0xe3ee5 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0xe6ae7 (FUN_00ec6ab8), 0xe6bf5 (FUN_00ec6bc0)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: and:43, mov:37, movss:3, xor:1, push:1, pop:1, test:1, je:1, subss:1, jmp:1, ret:1
- SSE/FPU mnemonics: movss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xec4041, 0x11fd27c, 0xec4049, 0x11fd250

## Supported behavioral claims
A 91-instruction body over 453 retained bytes with 2 observed direct callers. Mnemonic profile: and:43, mov:37, movss:3, xor:1, push:1, pop:1, test:1, je:1, subss:1, jmp:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xe6ae7 (FUN_00ec6ab8), 0xe6bf5 (FUN_00ec6bc0). SSE/FPU mnemonics: movss, subss. These are static observations from the retained linear decode of 0xe3ee5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 91 instructions)
```asm
00ec3ee5 xor edx edx
00ec3ee7 mov dword ptr [ecx + 0x154] edx
00ec3eed mov dword ptr [ecx + 0x124] edx
00ec3ef3 mov dword ptr [ecx + 0xb4] edx
00ec3ef9 mov byte ptr [ecx + 0x152] dl
00ec3eff mov dword ptr [ecx + 0x128] edx
00ec3f05 mov dword ptr [ecx + 0x134] edx
00ec3f0b mov byte ptr [ecx + 0x14e] dl
00ec3f11 mov dword ptr [ecx + 0x140] edx
00ec3f17 mov dword ptr [ecx + 0x94] edx
00ec3f1d mov dword ptr [ecx + 0x130] edx
00ec3f23 push 0x13
00ec3f25 pop eax
00ec3f26 mov dword ptr [ecx + 0x11c] eax
00ec3f2c mov dword ptr [ecx + 0x12c] eax
00ec3f32 mov dword ptr [ecx + 0x138] eax
00ec3f38 and dword ptr [ecx + 0x4c] edx
00ec3f3b and dword ptr [ecx + 0x50] edx
00ec3f3e and dword ptr [ecx + 0x54] edx
00ec3f41 and dword ptr [ecx + 0x40] edx
00ec3f44 and dword ptr [ecx + 0x44] edx
00ec3f47 and dword ptr [ecx + 0x48] edx
00ec3f4a and dword ptr [ecx + 0xdc] edx
00ec3f50 and dword ptr [ecx + 0x108] edx
00ec3f56 and dword ptr [ecx + 0x10c] edx
00ec3f5c and dword ptr [ecx + 0xfc] edx
00ec3f62 mov dword ptr [ecx + 0x118] edx
00ec3f68 mov dword ptr [ecx + 0xb8] edx
00ec3f6e and dword ptr [ecx + 0x1c] edx
00ec3f71 and dword ptr [ecx + 0x20] edx
00ec3f74 and dword ptr [ecx + 0x24] edx
00ec3f77 and dword ptr [ecx + 0x34] edx
```

## Acceptance
The per-RVA result in [acceptance-t546.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t546.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-546` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
