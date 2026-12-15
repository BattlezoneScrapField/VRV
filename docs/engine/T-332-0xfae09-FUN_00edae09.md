# FUN_00edae09 (0xfae09)

- Ticket: T-332
- RVA: `0xfae09` / VA: `0xedae09`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 109 bytes, decoded 109 bytes, 30 instructions
- Body SHA256: `68b871b043ac96ed8ecea22c1dfc23aa091925e6416faef630ef73a61b65a13d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xfae09.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfae09.txt`

<!-- procedure-contracts: 0xfae09 -->

## Observed static contract
- Direct callees observed: 0x25f288 (FUN_0103f288), 0x2658d0 (FUN_010458d0), 0x267309 (FUN_01047309), 0x25e31c (FUN_0103e31c), 0x2682ea (FUN_010482ea), 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0xf9e8d (FUN_00ed9e8d)
- Direct callers observed (1 total): 0x26f9e8 (FUN_0104f6c5)
- Branch census: `{"calls_direct": 8, "returns": 1}`
- Mnemonic profile: call:8, push:7, mov:6, and:4, pop:2, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x103f288, 0x10458d0, 0x1047309, 0x103e31c, 0x10482ea, 0xe52e5d, 0xe5458d, 0xed9e8d

## Supported behavioral claims
This body a 30-instruction body over 109 retained bytes with 1 observed direct callers. Mnemonic profile: call:8, push:7, mov:6, and:4, pop:2, add:1, leave:1, ret:1. Branch census: {"calls_direct": 8, "returns": 1}. Resolved callees (sample): 0x25f288 (FUN_0103f288), 0x2658d0 (FUN_010458d0), 0x267309 (FUN_01047309), 0x25e31c (FUN_0103e31c), 0x2682ea (FUN_010482ea), 0x72e5d (FUN_00e52e5d). Direct callers (sample): 0x26f9e8 (FUN_0104f6c5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfae09; no runtime behavior is claimed.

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
00edae09 push ebp
00edae0a mov ebp esp
00edae0c push ecx
00edae0d push esi
00edae0e call 0x103f288
00edae13 call 0x10458d0
00edae18 call 0x1047309
00edae1d and dword ptr [0x65ee444] 0
00edae24 and dword ptr [0x65ee49c] 0
00edae2b and dword ptr [0x65fe724] 0
00edae32 and dword ptr [0x65ff304] 0
00edae39 call 0x103e31c
00edae3e call 0x10482ea
00edae43 push 0x40
00edae45 call 0xe52e5d
00edae4a pop ecx
00edae4b push 0x40
00edae4d mov esi eax
00edae4f push 0
00edae51 push esi
00edae52 mov dword ptr [ebp - 4] esi
00edae55 call 0xe5458d
00edae5a add esp 0xc
00edae5d mov ecx esi
00edae5f call 0xed9e8d
00edae64 mov dword ptr [0x126aed8] eax
00edae69 mov dword ptr [0x629f4d8] 1
00edae73 pop esi
00edae74 leave
00edae75 ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
