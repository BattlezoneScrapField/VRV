# CalcCRC (0xda708)

- Ticket: T-605
- RVA: `0xda708` / VA: `0xeba708`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 17 bytes, decoded 17 bytes, 9 instructions
- Body SHA256: `42146acd8cab132efb070c1e2321036b4cbdebf2e0c0ba48ed450c5a2bb80629`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda708.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda708.txt`

<!-- procedure-contracts: 0xda708 -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, pop:3, mov:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110dd81

## Supported behavioral claims
A 9-instruction body over 17 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, pop:3, mov:1, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xda708; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00eba708 push ebp
00eba709 mov ebp esp
00eba70b push 0
00eba70d push dword ptr [ebp + 8]
00eba710 call 0x110dd81
00eba715 pop ecx
00eba716 pop ecx
00eba717 pop ebp
00eba718 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
