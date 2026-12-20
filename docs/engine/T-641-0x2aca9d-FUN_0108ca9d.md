# FUN_0108ca9d (0x2aca9d)

- Ticket: T-641
- RVA: `0x2aca9d` / VA: `0x108ca9d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 112 bytes, decoded 112 bytes, 45 instructions
- Body SHA256: `18733f3e65e18ac06e2d15f8b6fd5283c295368c30a3a268d7ba5a27cb7245b8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-641-0x2aca9d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2aca9d.txt`

<!-- procedure-contracts: 0x2aca9d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x29914f (FUN_01079117)
- Branch census: `{"calls_indirect": 4, "returns": 1}`
- Mnemonic profile: push:24, mov:7, lea:4, call:4, pop:3, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x11336d4, 0x11336b0

## Supported behavioral claims
A 45-instruction body over 112 retained bytes with 1 observed direct caller. Mnemonic profile: push:24, mov:7, lea:4, call:4, pop:3, and:1, leave:1, ret:1. Branch census: {"calls_indirect": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x29914f (FUN_01079117). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2aca9d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
0108ca9d push ebp
0108ca9e mov ebp esp
0108caa0 push ecx
0108caa1 push ecx
0108caa2 push ebx
0108caa3 push esi
0108caa4 mov esi dword ptr [0x11336d4]
0108caaa lea eax [ebp - 4]
0108caad push edi
0108caae push 4
0108cab0 push eax
0108cab1 push 0x1002
0108cab6 mov ebx 0xffff
0108cabb mov dword ptr [ebp - 4] 0x40000
0108cac2 mov edi ecx
0108cac4 push ebx
0108cac5 push edi
0108cac6 call esi
0108cac8 and dword ptr [ebp - 4] 0
0108cacc lea eax [ebp - 4]
0108cacf push 4
0108cad1 push eax
0108cad2 push 0x80
0108cad7 push ebx
0108cad8 push edi
0108cad9 call esi
0108cadb push 4
0108cadd lea eax [ebp - 4]
0108cae0 mov dword ptr [ebp - 4] 0x4000
0108cae7 push eax
0108cae8 push 0x1001
0108caed push ebx
```

## Acceptance
The per-RVA result in [acceptance-t641.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t641.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-641` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
