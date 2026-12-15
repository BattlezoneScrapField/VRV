# FUN_00fda1da (0x1fa1da)

- Ticket: T-338
- RVA: `0x1fa1da` / VA: `0xfda1da`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 18 instructions
- Body SHA256: `5d31f30e4d7896579cdd6ebdcec1081c4b82bed00dbb0720303acf63a4d815bb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1fa1da.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fa1da.txt`

<!-- procedure-contracts: 0x1fa1da -->

## Observed static contract
- Direct callees observed: 0x2046b8 (FUN_00fe46b8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:4, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfe46b8

## Supported behavioral claims
This body a 18-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:4, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2046b8 (FUN_00fe46b8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fa1da; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00fda1da push ebp
00fda1db mov ebp esp
00fda1dd push esi
00fda1de mov esi dword ptr [ebp + 8]
00fda1e1 push edi
00fda1e2 push esi
00fda1e3 mov edi ecx
00fda1e5 call 0xfe46b8
00fda1ea mov al byte ptr [esi + 0x4c8]
00fda1f0 mov byte ptr [edi + 0x4c8] al
00fda1f6 mov al byte ptr [esi + 0x4c9]
00fda1fc mov byte ptr [edi + 0x4c9] al
00fda202 mov eax dword ptr [esi + 0x4cc]
00fda208 mov dword ptr [edi + 0x4cc] eax
00fda20e pop edi
00fda20f pop esi
00fda210 pop ebp
00fda211 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
