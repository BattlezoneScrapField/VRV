# FUN_00f9bba7 (0x1bbba7)

- Ticket: T-327
- RVA: `0x1bbba7` / VA: `0xf9bba7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 105 bytes, decoded 105 bytes, 36 instructions
- Body SHA256: `42d9db5b52a02699301c22c47f3edb7a6cc9edba48512f21df758ebfce71373b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x1bbba7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bbba7.txt`

<!-- procedure-contracts: 0x1bbba7 -->

## Observed static contract
- Direct callees observed: 0x1bbc10 (FUN_00f9bc10), 0x333966 (FUN_01113966), 0x15694b (FUN_00f3694b), 0x333987 (FUN_01113987)
- Direct callers observed (6 total): 0x19cfe2 (FUN_00f7cfcc), 0x19ecf7 (FUN_00f7ec97), 0x19ef12 (FUN_00f7ec97), 0x19fcaf (FUN_00f7f9bb), 0x19ff50 (FUN_00f7ff3f), 0x1b1cd7 (FUN_00f91927)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:8, push:5, call:4, pop:3, xor:2, test:2, je:2, inc:2, cmp:2, or:1, movzx:1, cmove:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf9bc10, 0xf9bc00, 0x1113966, 0xf9bc00, 0xf3694b, 0x1113987, 0x123d730, 0x123d740

## Supported behavioral claims
This body a 36-instruction body over 105 retained bytes with 6 observed direct callers. Mnemonic profile: mov:8, push:5, call:4, pop:3, xor:2, test:2, je:2, inc:2. Branch census: {"calls_direct": 4, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x1bbc10 (FUN_00f9bc10), 0x333966 (FUN_01113966), 0x15694b (FUN_00f3694b), 0x333987 (FUN_01113987). Direct callers (sample): 0x19cfe2 (FUN_00f7cfcc), 0x19ecf7 (FUN_00f7ec97), 0x19ef12 (FUN_00f7ec97), 0x19fcaf (FUN_00f7f9bb), 0x19ff50 (FUN_00f7ff3f), 0x1b1cd7 (FUN_00f91927). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bbba7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00f9bba7 push ebx
00f9bba8 push esi
00f9bba9 push edi
00f9bbaa xor edi edi
00f9bbac mov esi 0x1608e18
00f9bbb1 mov ecx edi
00f9bbb3 call 0xf9bc10
00f9bbb8 mov ebx eax
00f9bbba test ebx ebx
00f9bbbc je 0xf9bc00
00f9bbbe mov ecx esi
00f9bbc0 call 0x1113966
00f9bbc5 test eax eax
00f9bbc7 je 0xf9bc00
00f9bbc9 push 0
00f9bbcb mov ecx ebx
00f9bbcd call 0xf3694b
00f9bbd2 push 0
00f9bbd4 mov ecx esi
00f9bbd6 call 0x1113987
00f9bbdb or dword ptr [0x1287738] 0xffffffff
00f9bbe2 xor edx edx
00f9bbe4 mov eax dword ptr [0x123d730]
00f9bbe9 inc edx
00f9bbea movzx ecx byte ptr [0x1283f19]
00f9bbf1 cmp eax dword ptr [0x123d740]
00f9bbf7 cmove ecx edx
00f9bbfa mov byte ptr [0x1283f19] cl
00f9bc00 add esi 0x10
00f9bc03 inc edi
00f9bc04 cmp esi 0x1608e58
00f9bc0a jl 0xf9bbb1
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
