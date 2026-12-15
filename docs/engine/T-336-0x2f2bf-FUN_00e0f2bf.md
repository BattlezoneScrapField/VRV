# FUN_00e0f2bf (0x2f2bf)

- Ticket: T-336
- RVA: `0x2f2bf` / VA: `0xe0f2bf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 17 instructions
- Body SHA256: `c105e8bd8f727b001bc1454f6a183c56a767ed371cab235c883ec831da018e93`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2f2bf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2f2bf.txt`

<!-- procedure-contracts: 0x2f2bf -->

## Observed static contract
- Direct callees observed: 0x1856d (operator=), 0x1856d (operator=)
- Direct callers observed (11 total): 0x2f16a (FUN_00e0f11a), 0x2f229 (FUN_00e0f1b7), 0x2f238 (FUN_00e0f1b7), 0x2f262 (FUN_00e0f1b7), 0x2f28c (FUN_00e0f1b7), 0x2f311 (FUN_00e0f2e3), 0x2f31c (FUN_00e0f2e3), 0x2f389 (FUN_00e0f33f)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:3, call:2, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdf856d, 0xdf856d

## Supported behavioral claims
This body a 17-instruction body over 36 retained bytes with 11 observed direct callers. Mnemonic profile: push:5, mov:4, pop:3, call:2, lea:2, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x1856d (operator=), 0x1856d (operator=). Direct callers (sample): 0x2f16a (FUN_00e0f11a), 0x2f229 (FUN_00e0f1b7), 0x2f238 (FUN_00e0f1b7), 0x2f262 (FUN_00e0f1b7), 0x2f28c (FUN_00e0f1b7), 0x2f311 (FUN_00e0f2e3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2f2bf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00e0f2bf push ebp
00e0f2c0 mov ebp esp
00e0f2c2 push esi
00e0f2c3 mov esi dword ptr [ebp + 8]
00e0f2c6 push edi
00e0f2c7 push esi
00e0f2c8 mov edi ecx
00e0f2ca call 0xdf856d
00e0f2cf lea eax [esi + 0x18]
00e0f2d2 push eax
00e0f2d3 lea ecx [edi + 0x18]
00e0f2d6 call 0xdf856d
00e0f2db mov eax edi
00e0f2dd pop edi
00e0f2de pop esi
00e0f2df pop ebp
00e0f2e0 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
