# GetODFDouble (0xd40ad)

- Ticket: T-604
- RVA: `0xd40ad` / VA: `0xeb40ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 30 instructions
- Body SHA256: `e4fae180c803b7980cd828c3e5dee3c71bd76b8414f286ce1cfb0b9ff03b78ce`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd40ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd40ad.txt`

<!-- procedure-contracts: 0xd40ad -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x16a7d5 (FUN_00f4a7d5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:12, mov:4, call:4, pop:4, movsd:2, add:2, movzx:1, ret:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 6
- Image immediates referenced: 0x110dd81, 0x110dd81, 0x110dd81, 0xf4a7d5

## Supported behavioral claims
A 30-instruction body over 75 retained bytes with 0 observed direct callers. Mnemonic profile: push:12, mov:4, call:4, pop:4, movsd:2, add:2, movzx:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x16a7d5 (FUN_00f4a7d5). Direct callers (sample): none observed. SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0xd40ad; no runtime behavior is claimed.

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
00eb40ad push ebp
00eb40ae mov ebp esp
00eb40b0 movsd xmm0 qword ptr [ebp + 0x18]
00eb40b5 push esi
00eb40b6 push ecx
00eb40b7 push ecx
00eb40b8 movsd qword ptr [esp] xmm0
00eb40bd push dword ptr [ebp + 0x14]
00eb40c0 push 0
00eb40c2 push dword ptr [ebp + 0x10]
00eb40c5 call 0x110dd81
00eb40ca pop ecx
00eb40cb pop ecx
00eb40cc push eax
00eb40cd push 0
00eb40cf push dword ptr [ebp + 0xc]
00eb40d2 call 0x110dd81
00eb40d7 push 0
00eb40d9 push dword ptr [ebp + 8]
00eb40dc mov esi eax
00eb40de call 0x110dd81
00eb40e3 add esp 0x10
00eb40e6 mov edx esi
00eb40e8 mov ecx eax
00eb40ea call 0xf4a7d5
00eb40ef add esp 0x10
00eb40f2 movzx eax al
00eb40f5 pop esi
00eb40f6 pop ebp
00eb40f7 ret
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
