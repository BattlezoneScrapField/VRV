# FUN_010f4abf (0x314abf)

- Ticket: T-655
- RVA: `0x314abf` / VA: `0x10f4abf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 8 instructions
- Body SHA256: `1ec966bd35a153584a19706c55177dc92ab314242651ff5e12bbe534df4bfda2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-655-0x314abf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x314abf.txt`

<!-- procedure-contracts: 0x314abf -->

## Observed static contract
- Direct callees observed: 0x58e05 (FUN_00e38e05)
- Direct callers observed (1 total): 0x719fd (FUN_00e519ca)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: and:2, mov:1, test:1, je:1, push:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x10f4ace, 0xe38e05

## Supported behavioral claims
A 8-instruction body over 30 retained bytes with 1 observed direct caller. Mnemonic profile: and:2, mov:1, test:1, je:1, push:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x58e05 (FUN_00e38e05). Direct callers (sample): 0x719fd (FUN_00e519ca). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x314abf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
010f4abf mov eax dword ptr [0xb640400]
010f4ac4 test eax eax
010f4ac6 je 0x10f4ace
010f4ac8 push eax
010f4ac9 call 0xe38e05
010f4ace and dword ptr [0xb640400] 0
010f4ad5 and dword ptr [0xb640404] 0
010f4adc ret
```

## Acceptance
The per-RVA result in [acceptance-t655.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t655.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-655` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
