# FUN_010cb1eb (0x2eb1eb)

- Ticket: T-438
- RVA: `0x2eb1eb` / VA: `0x10cb1eb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 134 bytes, decoded 134 bytes, 42 instructions
- Body SHA256: `dc0ad730fb6fd967ee5dc832bb7945a7960cbdfa60cec450968926ad3191af88`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-438-0x2eb1eb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2eb1eb.txt`

<!-- procedure-contracts: 0x2eb1eb -->

## Observed static contract
- Direct callees observed: 0x333945 (FUN_01113945), 0x3339d5 (FUN_011139d5), 0x2eaca0 (FUN_010caca0), 0x3339d5 (FUN_011139d5)
- Direct callers observed (6 total): 0x19ae45 (unnamed), 0x1f1905 (FUN_00fd1887), 0x1f24a8 (FUN_00fd1fec), 0x1f256e (FUN_00fd1fec), 0x22dbeb (FUN_0100d940), 0x25df29 (FUN_0103deea)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:22, push:5, movss:4, call:4, pop:4, sub:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 9
- Image immediates referenced: 0x1258fb0, 0x1113945, 0x11139d5, 0x10caca0, 0x11139d5

## Supported behavioral claims
This body a 42-instruction body over 134 retained bytes with 6 observed direct callers. Mnemonic profile: mov:22, push:5, movss:4, call:4, pop:4, sub:1, leave:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x333945 (FUN_01113945), 0x3339d5 (FUN_011139d5), 0x2eaca0 (FUN_010caca0), 0x3339d5 (FUN_011139d5). Direct callers (sample): 0x19ae45 (unnamed), 0x1f1905 (FUN_00fd1887), 0x1f24a8 (FUN_00fd1fec), 0x1f256e (FUN_00fd1fec), 0x22dbeb (FUN_0100d940), 0x25df29 (FUN_0103deea). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x2eb1eb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
010cb1eb push ebp
010cb1ec mov ebp esp
010cb1ee sub esp 0x10
010cb1f1 push ebx
010cb1f2 push esi
010cb1f3 push edi
010cb1f4 mov bh cl
010cb1f6 movss dword ptr [ebp - 8] xmm3
010cb1fb mov edi 0x1258fb0
010cb200 mov bl dl
010cb202 mov ecx edi
010cb204 call 0x1113945
010cb209 mov al byte ptr [0x13dc3eb]
010cb20e mov ecx edi
010cb210 movss xmm1 dword ptr [ebp - 8]
010cb215 mov byte ptr [ebp - 1] al
010cb218 mov al byte ptr [0x13dc3e7]
010cb21d movss dword ptr [ebp - 0xc] xmm0
010cb222 mov byte ptr [ebp - 2] al
010cb225 call 0x11139d5
010cb22a push dword ptr [ebp + 8]
010cb22d mov dl bl
010cb22f mov byte ptr [0x13dc3eb] 0
010cb236 mov cl bh
010cb238 mov byte ptr [0x13dc3e7] 0
010cb23f mov byte ptr [0x13dc3e8] 1
010cb246 call 0x10caca0
010cb24b movss xmm1 dword ptr [ebp - 0xc]
010cb250 mov esi eax
010cb252 pop ecx
010cb253 mov ecx edi
010cb255 call 0x11139d5
```

## Acceptance
The per-RVA result in [acceptance-t438.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t438.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-438` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
