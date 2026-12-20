# InBuildingHeight (0xd1f0c)

- Ticket: T-602
- RVA: `0xd1f0c` / VA: `0xeb1f0c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 27 instructions
- Body SHA256: `4048294104ba08a7aa76a3cdffa2344f5461decfc7b54be977b431c978c4a681`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd1f0c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1f0c.txt`

<!-- procedure-contracts: 0xd1f0c -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x270862 (FUN_01050862)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "returns": 2}`
- Mnemonic profile: mov:4, movss:4, call:3, test:2, je:2, comiss:2, pop:2, ret:2, push:1, xorps:1, ja:1, jbe:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 4
- Image immediates referenced: 0xf36c88, 0xeb1f5a, 0xeb1f35, 0x11fd6d0, 0xeb1f3a, 0xdeabb1, 0x1050862, 0xeb1f5a

## Supported behavioral claims
A 27-instruction body over 82 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, movss:4, call:3, test:2, je:2, comiss:2, pop:2, ret:2, push:1, xorps:1, ja:1, jbe:1. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x270862 (FUN_01050862). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0xd1f0c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00eb1f0c push ebp
00eb1f0d mov ebp esp
00eb1f0f mov ecx dword ptr [ebp + 8]
00eb1f12 call 0xf36c88
00eb1f17 test eax eax
00eb1f19 je 0xeb1f5a
00eb1f1b movss xmm0 dword ptr [ebp + 0xc]
00eb1f20 xorps xmm1 xmm1
00eb1f23 comiss xmm1 xmm0
00eb1f26 ja 0xeb1f35
00eb1f28 movss xmm1 dword ptr [0x11fd6d0]
00eb1f30 comiss xmm0 xmm1
00eb1f33 jbe 0xeb1f3a
00eb1f35 movss dword ptr [ebp + 0xc] xmm1
00eb1f3a mov ecx eax
00eb1f3c call 0xdeabb1
00eb1f41 movss xmm1 dword ptr [ebp + 0xc]
00eb1f46 lea ecx [eax + 0x30]
00eb1f49 call 0x1050862
00eb1f4e test eax eax
00eb1f50 je 0xeb1f5a
00eb1f52 mov eax dword ptr [eax + 0x2e0]
00eb1f58 pop ebp
00eb1f59 ret
00eb1f5a xor eax eax
00eb1f5c pop ebp
00eb1f5d ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
