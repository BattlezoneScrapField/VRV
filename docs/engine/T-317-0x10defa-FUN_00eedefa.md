# FUN_00eedefa (0x10defa)

- Ticket: T-317
- RVA: `0x10defa` / VA: `0xeedefa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 100 bytes, decoded 100 bytes, 30 instructions
- Body SHA256: `98887fd064ddf33c4540056e2d262505f3188557092b3e09b31793b0823e97fb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-317-0x10defa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10defa.txt`

<!-- procedure-contracts: 0x10defa -->

## Observed static contract
- Direct callees observed: 0x3339b4 (FUN_011139b4), 0x26a9c6 (FUN_0104a9c6), 0x333987 (FUN_01113987), 0x26ff3d (FUN_0104ff3d), 0x333987 (FUN_01113987)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "returns": 1}`
- Mnemonic profile: mov:11, push:5, call:5, pop:3, shl:2, shr:1, and:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1247ce8, 0x11139b4, 0x104a9c6, 0x1247cd8, 0x1113987, 0x104ff3d, 0x1113987

## Supported behavioral claims
This body a 30-instruction body over 100 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:5, call:5, pop:3, shl:2, shr:1, and:1, add:1. Branch census: {"calls_direct": 5, "returns": 1}. Resolved callees (sample): 0x3339b4 (FUN_011139b4), 0x26a9c6 (FUN_0104a9c6), 0x333987 (FUN_01113987), 0x26ff3d (FUN_0104ff3d), 0x333987 (FUN_01113987). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10defa; no runtime behavior is claimed.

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
00eedefa push ebp
00eedefb mov ebp esp
00eedefd push esi
00eedefe mov ecx 0x1247ce8
00eedf03 call 0x11139b4
00eedf08 mov edx dword ptr [0x126c0f0]
00eedf0e mov esi eax
00eedf10 mov ecx dword ptr [0x126c0ec]
00eedf16 call 0x104a9c6
00eedf1b mov ecx esi
00eedf1d shl ecx 2
00eedf20 mov edx dword ptr [eax + 0xb58]
00eedf26 shr edx cl
00eedf28 mov ecx 0x1247cd8
00eedf2d and edx 0xf
00eedf30 push edx
00eedf31 call 0x1113987
00eedf36 mov edx dword ptr [0x126c0f0]
00eedf3c mov ecx dword ptr [0x126c0ec]
00eedf42 push esi
00eedf43 call 0x104ff3d
00eedf48 pop ecx
00eedf49 mov ecx dword ptr [ebp + 8]
00eedf4c shl ecx 4
00eedf4f push eax
00eedf50 add ecx 0x14b83dc
00eedf56 call 0x1113987
00eedf5b pop esi
00eedf5c pop ebp
00eedf5d ret
```

## Acceptance
The per-RVA result in [acceptance-t317.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t317.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-317` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
