# FUN_00fd9a0d (0x1f9a0d)

- Ticket: T-330
- RVA: `0x1f9a0d` / VA: `0xfd9a0d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 23 instructions
- Body SHA256: `991078886efad0297d4b67c9d820bd05f4921b5916b18152b5780a8ad12c34fe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1f9a0d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f9a0d.txt`

<!-- procedure-contracts: 0x1f9a0d -->

## Observed static contract
- Direct callees observed: 0x201898 (FUN_00fe1898), 0x7458d (memset)
- Direct callers observed (1 total): 0x56f0 (unnamed)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:9, mov:7, call:2, add:1, and:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b7e90, 0xfe1898, 0x11b7ea0, 0xe5458d

## Supported behavioral claims
This body a 23-instruction body over 86 retained bytes with 1 observed direct callers. Mnemonic profile: push:9, mov:7, call:2, add:1, and:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x201898 (FUN_00fe1898), 0x7458d (memset). Direct callers (sample): 0x56f0 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f9a0d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00fd9a0d push ebp
00fd9a0e mov ebp esp
00fd9a10 push ecx
00fd9a11 push esi
00fd9a12 push ecx
00fd9a13 push 0x11b7e90
00fd9a18 mov esi 0x16b12f0
00fd9a1d push 0x46464c44
00fd9a22 mov ecx esi
00fd9a24 call 0xfe1898
00fd9a29 push 0x48
00fd9a2b push 0
00fd9a2d push 0x16b1ab0
00fd9a32 mov dword ptr [0x16b12f0] 0x11b7ea0
00fd9a3c call 0xe5458d
00fd9a41 add esp 0xc
00fd9a44 mov dword ptr [0x16b1ab0] 0x3f800000
00fd9a4e and dword ptr [0x16b1af8] 0
00fd9a55 mov eax esi
00fd9a57 mov byte ptr [0x16b1ab4] 0
00fd9a5e pop esi
00fd9a5f leave
00fd9a60 ret 0xc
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
