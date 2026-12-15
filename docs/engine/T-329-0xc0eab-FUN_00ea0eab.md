# FUN_00ea0eab (0xc0eab)

- Ticket: T-329
- RVA: `0xc0eab` / VA: `0xea0eab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 129 bytes, decoded 129 bytes, 33 instructions
- Body SHA256: `a5a465e6b873d9a03bdfb6dd3ba868767cb4053c111c0e95098855c831c95622`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0xc0eab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc0eab.txt`

<!-- procedure-contracts: 0xc0eab -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xc0467 (FUN_00ea0467), 0xc0518 (FUN_00ea0518), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xc0fc7 (FUN_00ea0f87)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:5, call:5, xor:2, cmp:1, jne:1, jmp:1, pop:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x111dc3f, 0xe539f5, 0xec6bc0, 0x1189b00, 0xea0ef2, 0xea0f22, 0xea0467, 0xea0518

## Supported behavioral claims
This body a 33-instruction body over 129 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:5, call:5, xor:2, cmp:1, jne:1, jmp:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xc0467 (FUN_00ea0467), 0xc0518 (FUN_00ea0518), 0x739be (__EH_epilog3). Direct callers (sample): 0xc0fc7 (FUN_00ea0f87). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc0eab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00ea0eab push 4
00ea0ead mov eax 0x111dc3f
00ea0eb2 call 0xe539f5
00ea0eb7 mov esi ecx
00ea0eb9 mov dword ptr [ebp - 0x10] esi
00ea0ebc push dword ptr [ebp + 0xc]
00ea0ebf push dword ptr [ebp + 8]
00ea0ec2 call 0xec6bc0
00ea0ec7 xor edi edi
00ea0ec9 mov dword ptr [ebp - 4] edi
00ea0ecc mov dword ptr [esi] 0x1189b00
00ea0ed2 mov dword ptr [esi + 0x158] edi
00ea0ed8 cmp dword ptr [esi + 0x124] edi
00ea0ede jne 0xea0ef2
00ea0ee0 mov dword ptr [esi + 0x9c] edi
00ea0ee6 mov dword ptr [esi + 0x11c] 0x13
00ea0ef0 jmp 0xea0f22
00ea0ef2 mov ecx dword ptr [ebp + 0xc]
00ea0ef5 push 5
00ea0ef7 pop edx
00ea0ef8 call 0xea0467
00ea0efd push dword ptr [ebp + 8]
00ea0f00 mov ecx eax
00ea0f02 mov dword ptr [esi + 0x9c] eax
00ea0f08 call 0xea0518
00ea0f0d xor eax eax
00ea0f0f mov dword ptr [esi + 0xd4] edi
00ea0f15 inc eax
00ea0f16 mov dword ptr [esi + 0x11c] eax
00ea0f1c mov dword ptr [esi + 0x12c] eax
00ea0f22 mov eax esi
00ea0f24 call 0xe539be
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
