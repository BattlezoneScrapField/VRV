# FUN_00fdaf41 (0x1faf41)

- Ticket: T-330
- RVA: `0x1faf41` / VA: `0xfdaf41`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 122 bytes, decoded 122 bytes, 31 instructions
- Body SHA256: `2e10851f95e9407b24627ab6f3a9dc01b9e9d6c342c9f5ab4179262545b44633`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1faf41.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1faf41.txt`

<!-- procedure-contracts: 0x1faf41 -->

## Observed static contract
- Direct callees observed: 0x204c2f (FUN_00fe4c2f), 0x7458d (memset)
- Direct callers observed (1 total): 0x5743 (unnamed)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:10, call:2, movaps:2, pop:2, xor:1, add:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b8440, 0xfe4c2f, 0x11b844c, 0xe5458d, 0x11fdc10

## Supported behavioral claims
This body a 31-instruction body over 122 retained bytes with 1 observed direct callers. Mnemonic profile: push:10, mov:10, call:2, movaps:2, pop:2, xor:1, add:1, and:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x204c2f (FUN_00fe4c2f), 0x7458d (memset). Direct callers (sample): 0x5743 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1faf41; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00fdaf41 push ebp
00fdaf42 mov ebp esp
00fdaf44 push ecx
00fdaf45 push ebx
00fdaf46 push esi
00fdaf47 push ecx
00fdaf48 push 0x11b8440
00fdaf4d mov esi 0x16b2aa0
00fdaf52 push 0x4a455450
00fdaf57 mov ecx esi
00fdaf59 call 0xfe4c2f
00fdaf5e push 0xa0
00fdaf63 xor ebx ebx
00fdaf65 mov dword ptr [0x16b2aa0] 0x11b844c
00fdaf6f push ebx
00fdaf70 push 0x16b31d0
00fdaf75 call 0xe5458d
00fdaf7a movaps xmm0 xmmword ptr [0x11fdc10]
00fdaf81 add esp 0xc
00fdaf84 and dword ptr [0x16b31e4] ebx
00fdaf8a mov eax esi
00fdaf8c mov byte ptr [0x16b31e8] bl
00fdaf92 mov byte ptr [0x16b3228] bl
00fdaf98 pop esi
00fdaf99 mov dword ptr [0x16b3268] ebx
00fdaf9f mov dword ptr [0x16b326c] ebx
00fdafa5 movaps xmmword ptr [0x16b31d0] xmm0
00fdafac mov dword ptr [0x16b31e0] 0x49742400
00fdafb6 pop ebx
00fdafb7 leave
00fdafb8 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
