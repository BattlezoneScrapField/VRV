# FUN_00ec2eff (0xe2eff)

- Ticket: T-336
- RVA: `0xe2eff` / VA: `0xec2eff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 214 bytes, decoded 214 bytes, 51 instructions
- Body SHA256: `2f7f9b888d9a86b0fc89bd4c1ed9abad996513d0a53a0aef288dfe82b56578a1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xe2eff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe2eff.txt`

<!-- procedure-contracts: 0xe2eff -->

## Observed static contract
- Direct callees observed: 0x24cc52 (FUN_0102cc52), 0xe7b84 (FUN_00ec7b84)
- Direct callers observed (3 total): 0xe2fe8 (unnamed), 0xe3009 (FUN_00ec2ff6), 0xe3029 (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:11, je:4, jmp:4, and:4, sub:3, add:3, push:2, test:2, cmp:2, call:2, movss:2, mulss:2
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 1
- Image immediates referenced: 0xec2f93, 0xec2f8c, 0xec2fd0, 0xec2f74, 0xec2f74, 0x102cc52, 0xec2f4f, 0xec2fd0

## Supported behavioral claims
This body a 51-instruction body over 214 retained bytes with 3 observed direct callers. Mnemonic profile: mov:11, je:4, jmp:4, and:4, sub:3, add:3, push:2, test:2. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x24cc52 (FUN_0102cc52), 0xe7b84 (FUN_00ec7b84). Direct callers (sample): 0xe2fe8 (unnamed), 0xe3009 (FUN_00ec2ff6), 0xe3029 (unnamed). SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xe2eff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00ec2eff push ebp
00ec2f00 mov ebp esp
00ec2f02 mov eax dword ptr [ebp + 8]
00ec2f05 mov edx ecx
00ec2f07 push esi
00ec2f08 sub eax 0
00ec2f0b je 0xec2f93
00ec2f11 sub eax 1
00ec2f14 je 0xec2f8c
00ec2f16 sub eax 1
00ec2f19 jne 0xec2fd0
00ec2f1f mov eax dword ptr [edx + 0xd4]
00ec2f25 test eax eax
00ec2f27 je 0xec2f74
00ec2f29 mov esi dword ptr [0x12a8e18]
00ec2f2f cmp dword ptr [esi + 0x60] eax
00ec2f32 jle 0xec2f74
00ec2f34 mov ecx dword ptr [edx + 0x14]
00ec2f37 call 0x102cc52
00ec2f3c test al al
00ec2f3e je 0xec2f4f
00ec2f40 mov dword ptr [edx + 0x12c] 2
00ec2f4a jmp 0xec2fd0
00ec2f4f movss xmm0 dword ptr [esi + 0xc8]
00ec2f57 mulss xmm0 dword ptr [0x11fd520]
00ec2f5f addss xmm0 dword ptr [0x11fd1d4]
00ec2f67 cvttss2si eax xmm0
00ec2f6b add eax dword ptr [esi + 0x60]
00ec2f6e mov dword ptr [edx + 0xd4] eax
00ec2f74 mov eax dword ptr [edx + 0x14]
00ec2f77 and dword ptr [eax + 0x71c] 0
00ec2f7e add eax 0x710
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
