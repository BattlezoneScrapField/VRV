# StartCockpitTimer (0xd61b5)

- Ticket: T-605
- RVA: `0xd61b5` / VA: `0xeb61b5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 9 instructions
- Body SHA256: `b4a5c6f0f15ecda86477005f1b4af9089c67c717f26df56c1a73ed361e8fa870`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd61b5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd61b5.txt`

<!-- procedure-contracts: 0xd61b5 -->

## Observed static contract
- Direct callees observed: 0x10008 (FUN_00df0008)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:3, push:2, pop:2, call:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdf0008, 0xdf0036

## Supported behavioral claims
A 9-instruction body over 24 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, pop:2, call:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0x10008 (FUN_00df0008). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd61b5; no runtime behavior is claimed.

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
00eb61b5 push ebp
00eb61b6 mov ebp esp
00eb61b8 push dword ptr [ebp + 0x10]
00eb61bb mov edx dword ptr [ebp + 0xc]
00eb61be mov ecx dword ptr [ebp + 8]
00eb61c1 call 0xdf0008
00eb61c6 pop ecx
00eb61c7 pop ebp
00eb61c8 jmp 0xdf0036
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
