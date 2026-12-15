# FUN_00ed0f4f (0xf0f4f)

- Ticket: T-338
- RVA: `0xf0f4f` / VA: `0xed0f4f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 265 bytes, decoded 265 bytes, 68 instructions
- Body SHA256: `87a6acbc87eeeab9b2cbf6c7e26287645c003f5d18a06890cc55a9fc38bdb62f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xf0f4f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf0f4f.txt`

<!-- procedure-contracts: 0xf0f4f -->

## Observed static contract
- Direct callees observed: 0xf107f (FUN_00ed107f)
- Direct callers observed (2 total): 0xef5cc (FUN_00ecf5b9), 0xf08a4 (FUN_00ed0815)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 7, "jumps_direct": 10, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: movss:12, jmp:11, mov:8, test:5, je:4, mulss:4, push:3, pop:3, xorps:2, comiss:2, jbe:2, movaps:2
- SSE/FPU mnemonics: comiss, cvtdq2ps, movss, mulss
- Stack memory operands: 1
- Image immediates referenced: 0xed0f79, 0xed107f, 0xed101c, 0xed105b, 0x1246ab4, 0xed1024, 0x1246ab8, 0xed1024

## Supported behavioral claims
This body a 68-instruction body over 265 retained bytes with 2 observed direct callers. Mnemonic profile: movss:12, jmp:11, mov:8, test:5, je:4, mulss:4, push:3, pop:3. Branch census: {"calls_direct": 1, "jumps_conditional": 7, "jumps_direct": 10, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0xf107f (FUN_00ed107f). Direct callers (sample): 0xef5cc (FUN_00ecf5b9), 0xf08a4 (FUN_00ed0815). SSE/FPU mnemonics: comiss, cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0xf0f4f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 68 instructions)
```asm
00ed0f4f push ebp
00ed0f50 mov ebp esp
00ed0f52 push ebx
00ed0f53 mov bl byte ptr [ebp + 8]
00ed0f56 mov eax edx
00ed0f58 push esi
00ed0f59 mov esi ecx
00ed0f5b test eax eax
00ed0f5d lea edx [esi + 0x9c]
00ed0f63 cmove eax edx
00ed0f66 test bl bl
00ed0f68 je 0xed0f79
00ed0f6a mov ecx eax
00ed0f6c call 0xed107f
00ed0f71 movss xmm3 dword ptr [esi + 0xb0]
00ed0f79 mov eax dword ptr [esi + 0x80]
00ed0f7f dec eax
00ed0f80 cmp eax 8
00ed0f83 ja 0xed101c
00ed0f89 jmp dword ptr [eax*4 + 0xed105b]
00ed0f90 movss xmm1 dword ptr [0x1246ab4]
00ed0f98 jmp 0xed1024
00ed0f9d movss xmm1 dword ptr [0x1246ab8]
00ed0fa5 jmp 0xed1024
00ed0fa7 movss xmm1 dword ptr [0x1246abc]
00ed0faf jmp 0xed1024
00ed0fb1 movss xmm1 dword ptr [0x1246ac0]
00ed0fb9 jmp 0xed1024
00ed0fbb movss xmm1 dword ptr [0x1246ac4]
00ed0fc3 jmp 0xed1024
00ed0fc5 movss xmm1 dword ptr [0x1246ac8]
00ed0fcd jmp 0xed1024
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
