# FUN_00ec4c1c (0xe4c1c)

- Ticket: T-644
- RVA: `0xe4c1c` / VA: `0xec4c1c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 115 bytes, decoded 115 bytes, 32 instructions
- Body SHA256: `7f86f09bcf8296956be61581d66494e39554147d2f4c9181e7624cf8a05c09cc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-644-0xe4c1c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe4c1c.txt`

<!-- procedure-contracts: 0xe4c1c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xe4778 (FUN_00ec4160)
- Branch census: `{"jumps_conditional": 8, "jumps_direct": 3, "returns": 2}`
- Mnemonic profile: mov:6, je:5, sub:4, test:3, jne:3, jmp:3, ret:2, movss:2, xorps:1, cmp:1, addss:1, movaps:1
- SSE/FPU mnemonics: addss, movss
- Stack memory operands: 0
- Image immediates referenced: 0xec4c24, 0xec4c3d, 0x11fd6e4, 0xec4c79, 0xec4c79, 0xec4c71, 0xec4c69, 0xec4c8b

## Supported behavioral claims
A 32-instruction body over 115 retained bytes with 1 observed direct caller. Mnemonic profile: mov:6, je:5, sub:4, test:3, jne:3, jmp:3, ret:2, movss:2, xorps:1, cmp:1, addss:1, movaps:1. Branch census: {"jumps_conditional": 8, "jumps_direct": 3, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xe4778 (FUN_00ec4160). SSE/FPU mnemonics: addss, movss. These are static observations from the retained linear decode of 0xe4c1c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00ec4c1c test edx edx
00ec4c1e jne 0xec4c24
00ec4c20 xorps xmm0 xmm0
00ec4c23 ret
00ec4c24 cmp dword ptr [edx + 0x20] 0x54524754
00ec4c2b movss xmm1 dword ptr [edx + 0x634]
00ec4c33 jne 0xec4c3d
00ec4c35 movss xmm1 dword ptr [0x11fd6e4]
00ec4c3d test ecx ecx
00ec4c3f je 0xec4c79
00ec4c41 mov eax dword ptr [ecx + 0x478]
00ec4c47 mov eax dword ptr [eax + 0x1778]
00ec4c4d sub eax 1
00ec4c50 je 0xec4c79
00ec4c52 sub eax 1
00ec4c55 je 0xec4c71
00ec4c57 sub eax 1
00ec4c5a je 0xec4c69
00ec4c5c sub eax 1
00ec4c5f jne 0xec4c8b
00ec4c61 mov eax dword ptr [edx + 0x6c8]
00ec4c67 jmp 0xec4c7f
00ec4c69 mov eax dword ptr [edx + 0x6c0]
00ec4c6f jmp 0xec4c7f
00ec4c71 mov eax dword ptr [edx + 0x6c4]
00ec4c77 jmp 0xec4c7f
00ec4c79 mov eax dword ptr [edx + 0x6bc]
00ec4c7f test eax eax
00ec4c81 je 0xec4c8b
00ec4c83 addss xmm1 dword ptr [eax + 0x99c]
00ec4c8b movaps xmm0 xmm1
00ec4c8e ret
```

## Acceptance
The per-RVA result in [acceptance-t644.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t644.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-644` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
