# FUN_010fd1ed (0x31d1ed)

- Ticket: T-336
- RVA: `0x31d1ed` / VA: `0x10fd1ed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 16 instructions
- Body SHA256: `b212e75575f2baaf4af4896de4333d469b5f00c2f1325edbbb90f142ac0d4728`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x31d1ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31d1ed.txt`

<!-- procedure-contracts: 0x31d1ed -->

## Observed static contract
- Direct callees observed: 0x31f6d9 (FUN_010ff6d9), 0x59609 (FUN_00e39609)
- Direct callers observed (1 total): 0x32a072 (FUN_0110a027)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:7, mov:2, lea:2, call:2, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x10ff6d9, 0xe39609

## Supported behavioral claims
This body a 16-instruction body over 37 retained bytes with 1 observed direct callers. Mnemonic profile: push:7, mov:2, lea:2, call:2, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x31f6d9 (FUN_010ff6d9), 0x59609 (FUN_00e39609). Direct callers (sample): 0x32a072 (FUN_0110a027). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31d1ed; no runtime behavior is claimed.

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
010fd1ed push ebp
010fd1ee mov ebp esp
010fd1f0 push ecx
010fd1f1 push ecx
010fd1f2 push esi
010fd1f3 push dword ptr [ebp + 8]
010fd1f6 lea eax [ebp - 8]
010fd1f9 mov esi ecx
010fd1fb push eax
010fd1fc call 0x10ff6d9
010fd201 push eax
010fd202 lea ecx [esi + 0xd0]
010fd208 call 0xe39609
010fd20d pop esi
010fd20e leave
010fd20f ret 4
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
