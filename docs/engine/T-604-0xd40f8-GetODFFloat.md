# GetODFFloat (0xd40f8)

- Ticket: T-604
- RVA: `0xd40f8` / VA: `0xeb40f8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 29 instructions
- Body SHA256: `8ebbf8c28e5bcc4e3109a7d2a722951fe9cd99557fd5cb994ff72d08424979ea`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd40f8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd40f8.txt`

<!-- procedure-contracts: 0xd40f8 -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:11, mov:4, call:4, pop:4, movss:2, add:2, movzx:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 6
- Image immediates referenced: 0x110dd81, 0x110dd81, 0x110dd81, 0xf4b0a5

## Supported behavioral claims
A 29-instruction body over 74 retained bytes with 0 observed direct callers. Mnemonic profile: push:11, mov:4, call:4, pop:4, movss:2, add:2, movzx:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x16b0a5 (FUN_00f4b0a5). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd40f8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00eb40f8 push ebp
00eb40f9 mov ebp esp
00eb40fb movss xmm0 dword ptr [ebp + 0x18]
00eb4100 push esi
00eb4101 push ecx
00eb4102 movss dword ptr [esp] xmm0
00eb4107 push dword ptr [ebp + 0x14]
00eb410a push 0
00eb410c push dword ptr [ebp + 0x10]
00eb410f call 0x110dd81
00eb4114 pop ecx
00eb4115 pop ecx
00eb4116 push eax
00eb4117 push 0
00eb4119 push dword ptr [ebp + 0xc]
00eb411c call 0x110dd81
00eb4121 push 0
00eb4123 push dword ptr [ebp + 8]
00eb4126 mov esi eax
00eb4128 call 0x110dd81
00eb412d add esp 0x10
00eb4130 mov edx esi
00eb4132 mov ecx eax
00eb4134 call 0xf4b0a5
00eb4139 add esp 0xc
00eb413c movzx eax al
00eb413f pop esi
00eb4140 pop ebp
00eb4141 ret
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
