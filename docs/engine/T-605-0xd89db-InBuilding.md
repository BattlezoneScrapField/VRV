# InBuilding (0xd89db)

- Ticket: T-605
- RVA: `0xd89db` / VA: `0xeb89db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 19 instructions
- Body SHA256: `7be4ceeba4130b70d42bfa43773411c7baae2faf128d3a61ae66b5d2990373bb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd89db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd89db.txt`

<!-- procedure-contracts: 0xd89db -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x270862 (FUN_01050862)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:4, call:3, test:2, je:2, pop:2, ret:2, push:1, movss:1, lea:1, xor:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb8a0d, 0xdeabb1, 0x11fd6d0, 0x1050862, 0xeb8a0d

## Supported behavioral claims
A 19-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, call:3, test:2, je:2, pop:2, ret:2, push:1, movss:1, lea:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x270862 (FUN_01050862). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd89db; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00eb89db push ebp
00eb89dc mov ebp esp
00eb89de mov ecx dword ptr [ebp + 8]
00eb89e1 call 0xf36c88
00eb89e6 test eax eax
00eb89e8 je 0xeb8a0d
00eb89ea mov ecx eax
00eb89ec call 0xdeabb1
00eb89f1 movss xmm1 dword ptr [0x11fd6d0]
00eb89f9 lea ecx [eax + 0x30]
00eb89fc call 0x1050862
00eb8a01 test eax eax
00eb8a03 je 0xeb8a0d
00eb8a05 mov eax dword ptr [eax + 0x2e0]
00eb8a0b pop ebp
00eb8a0c ret
00eb8a0d xor eax eax
00eb8a0f pop ebp
00eb8a10 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
