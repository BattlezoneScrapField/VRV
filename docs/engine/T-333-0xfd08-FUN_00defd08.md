# FUN_00defd08 (0xfd08)

- Ticket: T-333
- RVA: `0xfd08` / VA: `0xdefd08`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 16 instructions
- Body SHA256: `6f4acd9fdfe64be5993a95b022522a79175992c5f3eb11f3b5403d4a74754861`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xfd08.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfd08.txt`

<!-- procedure-contracts: 0xfd08 -->

## Observed static contract
- Direct callees observed: 0xfcbf (FUN_00defcbf), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdefcbf, 0xdefd23, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xfcbf (FUN_00defcbf), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfd08; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00defd08 push ebp
00defd09 mov ebp esp
00defd0b push esi
00defd0c mov esi ecx
00defd0e call 0xdefcbf
00defd13 test byte ptr [ebp + 8] 1
00defd17 je 0xdefd23
00defd19 push 0x60
00defd1b push esi
00defd1c call 0xe52e8d
00defd21 pop ecx
00defd22 pop ecx
00defd23 mov eax esi
00defd25 pop esi
00defd26 pop ebp
00defd27 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
