# StartAudio2D (0xd3c45)

- Ticket: T-604
- RVA: `0xd3c45` / VA: `0xeb3c45`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 30 instructions
- Body SHA256: `8301b0932e5256ae2396d184aeca725df46938ce840ae85aa71bb9147696aa3a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3c45.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3c45.txt`

<!-- procedure-contracts: 0xd3c45 -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0xf3426 (FUN_00ed3426)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:12, mov:4, movss:3, lea:2, call:2, pop:2, and:1, xor:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 11
- Image immediates referenced: 0x110dd81, 0xed3426

## Supported behavioral claims
A 30-instruction body over 72 retained bytes with 0 observed direct callers. Mnemonic profile: push:12, mov:4, movss:3, lea:2, call:2, pop:2, and:1, xor:1, add:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81), 0xf3426 (FUN_00ed3426). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd3c45; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00eb3c45 push ebp
00eb3c46 mov ebp esp
00eb3c48 push ecx
00eb3c49 push ecx
00eb3c4a movss xmm0 dword ptr [ebp + 0x14]
00eb3c4f lea eax [ebp - 8]
00eb3c52 and dword ptr [ebp - 4] 0
00eb3c56 xor ecx ecx
00eb3c58 push eax
00eb3c59 push ecx
00eb3c5a push ecx
00eb3c5b push dword ptr [ebp + 0x1c]
00eb3c5e lea eax [ebp - 4]
00eb3c61 push dword ptr [ebp + 0x18]
00eb3c64 push eax
00eb3c65 push ecx
00eb3c66 movss dword ptr [esp] xmm0
00eb3c6b push ecx
00eb3c6c push dword ptr [ebp + 8]
00eb3c6f call 0x110dd81
00eb3c74 movss xmm3 dword ptr [ebp + 0x10]
00eb3c79 mov edx eax
00eb3c7b pop ecx
00eb3c7c pop ecx
00eb3c7d mov ecx dword ptr [ebp + 8]
00eb3c80 call 0xed3426
00eb3c85 mov eax dword ptr [ebp - 8]
00eb3c88 add esp 0x1c
00eb3c8b leave
00eb3c8c ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
