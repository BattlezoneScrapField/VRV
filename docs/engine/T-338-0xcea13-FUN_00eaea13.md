# FUN_00eaea13 (0xcea13)

- Ticket: T-338
- RVA: `0xcea13` / VA: `0xeaea13`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 25 instructions
- Body SHA256: `4245424d4a35b67efb2eba8b03fbe64dd741979cfff7dd6f4d07229208cce0d1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcea13.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcea13.txt`

<!-- procedure-contracts: 0xcea13 -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x7458d (memset)
- Direct callers observed (1 total): 0x1190cb (unnamed)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: stosd:8, push:7, mov:5, call:2, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1010101, 0xe5458d, 0xe5458d

## Supported behavioral claims
This body a 25-instruction body over 61 retained bytes with 1 observed direct callers. Mnemonic profile: stosd:8, push:7, mov:5, call:2, add:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x7458d (memset). Direct callers (sample): 0x1190cb (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcea13; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00eaea13 push edi
00eaea14 mov ecx 0x1010101
00eaea19 mov edi 0x126ab60
00eaea1e mov eax ecx
00eaea20 push 0x30
00eaea22 push 1
00eaea24 stosd dword ptr es:[edi] eax
00eaea25 push 0xb643570
00eaea2a stosd dword ptr es:[edi] eax
00eaea2b stosd dword ptr es:[edi] eax
00eaea2c stosd dword ptr es:[edi] eax
00eaea2d mov eax ecx
00eaea2f mov edi 0x126ab70
00eaea34 stosd dword ptr es:[edi] eax
00eaea35 stosd dword ptr es:[edi] eax
00eaea36 stosd dword ptr es:[edi] eax
00eaea37 stosd dword ptr es:[edi] eax
00eaea38 call 0xe5458d
00eaea3d push 0x30
00eaea3f push 1
00eaea41 push 0xb6435a0
00eaea46 call 0xe5458d
00eaea4b add esp 0x18
00eaea4e pop edi
00eaea4f ret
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
