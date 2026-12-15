# FUN_00e29cee (0x49cee)

- Ticket: T-337
- RVA: `0x49cee` / VA: `0xe29cee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 52 bytes, decoded 52 bytes, 21 instructions
- Body SHA256: `ec97f3b11f52d207ed4193bfcae7f36b22cd294dd9f25e6831780a3d20d3008e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x49cee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x49cee.txt`

<!-- procedure-contracts: 0x49cee -->

## Observed static contract
- Direct callees observed: 0x4a3c2 (FUN_00e2a3c2)
- Direct callers observed (2 total): 0x2a2f5d (unnamed), 0x2a2fa4 (unnamed)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:6, call:3, pop:2, lea:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1133140, 0xe2a3c2, 0x1133144

## Supported behavioral claims
This body a 21-instruction body over 52 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, push:6, call:3, pop:2, lea:1, xor:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x4a3c2 (FUN_00e2a3c2). Direct callers (sample): 0x2a2f5d (unnamed), 0x2a2fa4 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x49cee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00e29cee push esi
00e29cef mov esi ecx
00e29cf1 push edi
00e29cf2 lea edi [esi + 0x14]
00e29cf5 push edi
00e29cf6 call dword ptr [0x1133140]
00e29cfc push dword ptr [esp + 0x10]
00e29d00 push ecx
00e29d01 mov ecx esi
00e29d03 call 0xe2a3c2
00e29d08 push edi
00e29d09 mov esi eax
00e29d0b call dword ptr [0x1133144]
00e29d11 xor eax eax
00e29d13 mov dword ptr [esi + 8] eax
00e29d16 mov dword ptr [esi] eax
00e29d18 mov dword ptr [esi + 4] eax
00e29d1b mov eax esi
00e29d1d pop edi
00e29d1e pop esi
00e29d1f ret 8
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
