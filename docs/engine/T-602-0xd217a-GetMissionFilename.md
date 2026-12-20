# GetMissionFilename (0xd217a)

- Ticket: T-602
- RVA: `0xd217a` / VA: `0xeb217a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 11 instructions
- Body SHA256: `8946af047413dbcda9c6662ae6b1cc9f3d9409d541420a6c86013c9c32fbdd65`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd217a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd217a.txt`

<!-- procedure-contracts: 0xd217a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:3, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x113395c

## Supported behavioral claims
A 11-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:3, call:1, add:1, pop:1, ret:1. Branch census: {"calls_indirect": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd217a; no runtime behavior is claimed.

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
00eb217a push esi
00eb217b push 0x126af18
00eb2180 push 0x80
00eb2185 mov esi 0xb6d9b18
00eb218a mov byte ptr [0xb6d9b18] 0
00eb2191 push esi
00eb2192 call dword ptr [0x113395c]
00eb2198 add esp 0xc
00eb219b mov eax esi
00eb219d pop esi
00eb219e ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
