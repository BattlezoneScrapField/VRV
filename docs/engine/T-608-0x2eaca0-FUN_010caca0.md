# FUN_010caca0 (0x2eaca0)

- Ticket: T-608
- RVA: `0x2eaca0` / VA: `0x10caca0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1197 bytes, decoded 1197 bytes, 299 instructions
- Body SHA256: `17d9e0a217d6c2557fb4c63955ea681fca3243684bcd758decc31cbe5a2c5def`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x2eaca0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2eaca0.txt`

<!-- procedure-contracts: 0x2eaca0 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x333945 (FUN_01113945), 0x333945 (FUN_01113945), 0xac68 (FUN_00deac68), 0xac68 (FUN_00deac68), 0x2d7540 (FUN_010b7540), 0x65073 (FUN_00e45073), 0x65073 (FUN_00e45073)
- Direct callers observed (10 total): 0x14412e (FUN_00f22e51), 0x14425c (FUN_00f22e51), 0x1443e5 (FUN_00f22e51), 0x15aac6 (FUN_00f37a45), 0x15b0f6 (FUN_00f37a45), 0x15b2ec (FUN_00f37a45), 0x15b537 (FUN_00f37a45), 0x2eb246 (FUN_010cb1eb)
- Branch census: `{"calls_direct": 22, "calls_indirect": 9, "jumps_conditional": 27, "jumps_direct": 8, "returns": 1}`
- Mnemonic profile: mov:76, push:54, call:31, lea:22, test:17, pop:16, je:15, add:11, cmp:10, jmp:8, jne:7, or:6
- SSE/FPU mnemonics: cvtps2pd, movsd, movss, ucomiss
- Stack memory operands: 48
- Image immediates referenced: 0x112cf23, 0xe53a29, 0x10cad02, 0x10cb126, 0x1258fb0, 0x1113945, 0x1258a25, 0x1258a24

## Supported behavioral claims
A 299-instruction body over 1197 retained bytes with 10 observed direct callers. Mnemonic profile: mov:76, push:54, call:31, lea:22, test:17, pop:16, je:15, add:11, cmp:10, jmp:8, jne:7, or:6. Branch census: {"calls_direct": 22, "calls_indirect": 9, "jumps_conditional": 27, "jumps_direct": 8, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x333945 (FUN_01113945), 0x333945 (FUN_01113945), 0xac68 (FUN_00deac68), 0xac68 (FUN_00deac68), 0x2d7540 (FUN_010b7540). Direct callers (sample): 0x14412e (FUN_00f22e51), 0x14425c (FUN_00f22e51), 0x1443e5 (FUN_00f22e51), 0x15aac6 (FUN_00f37a45), 0x15b0f6 (FUN_00f37a45), 0x15b2ec (FUN_00f37a45). SSE/FPU mnemonics: cvtps2pd, movsd, movss, ucomiss. These are static observations from the retained linear decode of 0x2eaca0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 299 instructions)
```asm
010caca0 push 0x240
010caca5 mov eax 0x112cf23
010cacaa call 0xe53a29
010cacaf mov eax dword ptr [ebp - 0x244]
010cacb5 mov edi dword ptr [ebp + 8]
010cacb8 and eax 0xfffffffc
010cacbb movzx edx dl
010cacbe movzx ecx cl
010cacc1 mov dword ptr [ebp - 0x234] edi
010cacc7 lea esi [edx + edx]
010cacca or esi eax
010caccc mov eax dword ptr [0x13dc3f4]
010cacd1 or esi ecx
010cacd3 and eax 0xfffffffc
010cacd6 add ecx ecx
010cacd8 mov dword ptr [ebp - 0x244] esi
010cacde or ecx eax
010cace0 or ecx edx
010cace2 mov dword ptr [0x13dc3f4] ecx
010cace8 xor ebx ebx
010cacea mov dword ptr [ebp - 0x240] ebx
010cacf0 mov dword ptr [ebp - 4] ebx
010cacf3 test edi edi
010cacf5 jne 0x10cad02
010cacf7 mov ebx dword ptr [0x13dc3f0]
010cacfd jmp 0x10cb126
010cad02 mov ecx 0x1258fb0
010cad07 call 0x1113945
010cad0c push -1
010cad0e push edi
010cad0f lea eax [ebp - 0x220]
010cad15 movss dword ptr [0xb6cdf14] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
