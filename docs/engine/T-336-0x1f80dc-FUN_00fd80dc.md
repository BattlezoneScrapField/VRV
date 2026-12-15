# FUN_00fd80dc (0x1f80dc)

- Ticket: T-336
- RVA: `0x1f80dc` / VA: `0xfd80dc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 99 bytes, decoded 99 bytes, 27 instructions
- Body SHA256: `8093e6f32b751fcaffc8f1d0f9f09ae92def9ea8509bff48e75d9f81f5db330d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1f80dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f80dc.txt`

<!-- procedure-contracts: 0x1f80dc -->

## Observed static contract
- Direct callees observed: 0x1f70a4 (FUN_00fd70a4)
- Direct callers observed (1 total): 0x56b4 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:8, pop:3, movaps:2, call:1, xor:1, rep stosd:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b7878, 0xfd70a4, 0x11fdbe0, 0x11b78ec

## Supported behavioral claims
This body a 27-instruction body over 99 retained bytes with 1 observed direct callers. Mnemonic profile: push:8, mov:8, pop:3, movaps:2, call:1, xor:1, rep stosd:1, and:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1f70a4 (FUN_00fd70a4). Direct callers (sample): 0x56b4 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f80dc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00fd80dc push ebp
00fd80dd mov ebp esp
00fd80df push ecx
00fd80e0 push esi
00fd80e1 push edi
00fd80e2 push ecx
00fd80e3 push 0x11b7878
00fd80e8 mov esi 0x16afc40
00fd80ed push 0x43485247
00fd80f2 mov ecx esi
00fd80f4 call 0xfd70a4
00fd80f9 movaps xmm0 xmmword ptr [0x11fdbe0]
00fd8100 xor eax eax
00fd8102 push 6
00fd8104 pop ecx
00fd8105 mov edi 0x16b03e0
00fd810a mov dword ptr [0x16afc40] 0x11b78ec
00fd8114 rep stosd dword ptr es:[edi] eax
00fd8116 and dword ptr [0x16b03f8] eax
00fd811c mov eax esi
00fd811e pop edi
00fd811f movaps xmmword ptr [0x16b03e0] xmm0
00fd8126 mov dword ptr [0x16b03f0] 1
00fd8130 mov dword ptr [0x16b03f4] 0x42c80000
00fd813a pop esi
00fd813b leave
00fd813c ret 0xc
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
