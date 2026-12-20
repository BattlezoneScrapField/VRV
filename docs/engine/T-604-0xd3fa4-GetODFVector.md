# GetODFVector (0xd3fa4)

- Ticket: T-604
- RVA: `0xd3fa4` / VA: `0xeb3fa4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 103 bytes, decoded 103 bytes, 40 instructions
- Body SHA256: `06197b62e67a2f08101ba2b22473fede4cc77f493db8269dd9b4e372a0b4329a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3fa4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3fa4.txt`

<!-- procedure-contracts: 0xd3fa4 -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x16a83c (FUN_00f4a83c)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:11, mov:9, movss:6, pop:5, call:4, add:2, sub:1, movzx:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 7
- Image immediates referenced: 0x110dd81, 0x110dd81, 0x110dd81, 0xf4a83c

## Supported behavioral claims
A 40-instruction body over 103 retained bytes with 0 observed direct callers. Mnemonic profile: push:11, mov:9, movss:6, pop:5, call:4, add:2, sub:1, movzx:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x16a83c (FUN_00f4a83c). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd3fa4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00eb3fa4 push ebp
00eb3fa5 mov ebp esp
00eb3fa7 mov ecx dword ptr [ebp + 0x14]
00eb3faa movss xmm1 dword ptr [ebp + 0x1c]
00eb3faf movss xmm2 dword ptr [ebp + 0x20]
00eb3fb4 movss xmm0 dword ptr [ebp + 0x18]
00eb3fb9 mov edx dword ptr [ebp + 0x10]
00eb3fbc push esi
00eb3fbd mov esi dword ptr [ebp + 0xc]
00eb3fc0 push edi
00eb3fc1 mov edi dword ptr [ebp + 8]
00eb3fc4 sub esp 0xc
00eb3fc7 mov eax esp
00eb3fc9 push ecx
00eb3fca push 0
00eb3fcc push edx
00eb3fcd movss dword ptr [eax] xmm0
00eb3fd1 movss dword ptr [eax + 4] xmm1
00eb3fd6 movss dword ptr [eax + 8] xmm2
00eb3fdb call 0x110dd81
00eb3fe0 pop ecx
00eb3fe1 pop ecx
00eb3fe2 push eax
00eb3fe3 push 0
00eb3fe5 push esi
00eb3fe6 call 0x110dd81
00eb3feb push 0
00eb3fed push edi
00eb3fee mov esi eax
00eb3ff0 call 0x110dd81
00eb3ff5 add esp 0x10
00eb3ff8 mov edx esi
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
