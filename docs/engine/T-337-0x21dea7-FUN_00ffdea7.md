# FUN_00ffdea7 (0x21dea7)

- Ticket: T-337
- RVA: `0x21dea7` / VA: `0xffdea7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 36 instructions
- Body SHA256: `7c246d19d333254054489a5692fcc7bbd8bc64929db82715055dc549c4d75b88`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x21dea7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21dea7.txt`

<!-- procedure-contracts: 0x21dea7 -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e)
- Direct callers observed (4 total): 0x46491 (FUN_00e26443), 0x21df70 (FUN_00ffdf64), 0x28d933 (FUN_0106d836), 0x28fc82 (FUN_0106fc20)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:12, push:6, pop:6, je:2, jmp:2, cmp:2, call:2, test:1, jne:1, dec:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xffdeec, 0xffdec2, 0xffdec8, 0xffdebb, 0xffdee4, 0xdeb26e, 0x1133d08

## Supported behavioral claims
This body a 36-instruction body over 75 retained bytes with 4 observed direct callers. Mnemonic profile: mov:12, push:6, pop:6, je:2, jmp:2, cmp:2, call:2, test:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e). Direct callers (sample): 0x46491 (FUN_00e26443), 0x21df70 (FUN_00ffdf64), 0x28d933 (FUN_0106d836), 0x28fc82 (FUN_0106fc20). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21dea7; no runtime behavior is claimed.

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
00ffdea7 push ebp
00ffdea8 mov ebp esp
00ffdeaa push esi
00ffdeab mov esi dword ptr [ebp + 8]
00ffdeae push edi
00ffdeaf mov edi ecx
00ffdeb1 test esi esi
00ffdeb3 je 0xffdeec
00ffdeb5 mov edx dword ptr [edi]
00ffdeb7 mov eax dword ptr [edx]
00ffdeb9 jmp 0xffdec2
00ffdebb cmp dword ptr [eax + 8] esi
00ffdebe je 0xffdec8
00ffdec0 mov eax dword ptr [eax]
00ffdec2 cmp eax edx
00ffdec4 jne 0xffdebb
00ffdec6 jmp 0xffdee4
00ffdec8 mov edx dword ptr [eax + 4]
00ffdecb mov ecx dword ptr [eax]
00ffdecd push 0xc
00ffdecf push eax
00ffded0 mov dword ptr [edx] ecx
00ffded2 mov edx dword ptr [eax]
00ffded4 mov ecx dword ptr [eax + 4]
00ffded7 mov dword ptr [edx + 4] ecx
00ffdeda dec dword ptr [edi + 4]
00ffdedd call 0xdeb26e
00ffdee2 pop ecx
00ffdee3 pop ecx
00ffdee4 push esi
00ffdee5 call dword ptr [0x1133d08]
00ffdeeb pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
