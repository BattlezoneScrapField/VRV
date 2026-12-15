# DefaultTeamColors (0xd5023)

- Ticket: T-465
- RVA: `0xd5023` / VA: `0xeb5023`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 11 instructions
- Body SHA256: `506753cd5b6cd7114b519496cc759436b1cc9045e6dfb90f43b5857c361b3469`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-465-0xd5023.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5023.txt`

<!-- procedure-contracts: 0xd5023 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x119153 (unnamed), 0x11923e (unnamed), 0x192f2c (FUN_00f72e26)
- Branch census: `{"returns": 1}`
- Mnemonic profile: push:3, pop:3, mov:3, rep movsd:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
This body a 11-instruction body over 27 retained bytes with 3 observed direct callers. Mnemonic profile: push:3, pop:3, mov:3, rep movsd:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x119153 (unnamed), 0x11923e (unnamed), 0x192f2c (FUN_00f72e26). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5023; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00eb5023 push esi
00eb5024 push edi
00eb5025 push 0x10
00eb5027 pop ecx
00eb5028 mov esi 0x14b82a0
00eb502d mov byte ptr [0x188fe1e] 1
00eb5034 mov edi 0x16ae4e0
00eb5039 rep movsd dword ptr es:[edi] dword ptr [esi]
00eb503b pop edi
00eb503c pop esi
00eb503d ret
```

## Acceptance
The per-RVA result in [acceptance-t465.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t465.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-465` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
