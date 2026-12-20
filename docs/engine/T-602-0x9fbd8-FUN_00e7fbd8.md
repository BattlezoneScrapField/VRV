# FUN_00e7fbd8 (0x9fbd8)

- Ticket: T-602
- RVA: `0x9fbd8` / VA: `0xe7fbd8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 16 instructions
- Body SHA256: `d64e1c7566be12db219ea0439be2a8054f8eed0e910002b61bdd5a61ae3ccc2f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9fbd8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9fbd8.txt`

<!-- procedure-contracts: 0x9fbd8 -->

## Observed static contract
- Direct callees observed: 0xb0e04 (FUN_00e90e04)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:3, mov:3, pop:3, call:2, test:1, je:1, cmp:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe7fbf5, 0xe7fbf5, 0xe90e04

## Supported behavioral claims
A 16-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, mov:3, pop:3, call:2, test:1, je:1, cmp:1, jne:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb0e04 (FUN_00e90e04). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9fbd8; no runtime behavior is claimed.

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
00e7fbd8 push ebp
00e7fbd9 mov ebp esp
00e7fbdb push ecx
00e7fbdc mov eax dword ptr [0x1263da4]
00e7fbe1 test eax eax
00e7fbe3 je 0xe7fbf5
00e7fbe5 cmp dword ptr [0x1263dc4] 0
00e7fbec jne 0xe7fbf5
00e7fbee push dword ptr [ebp + 8]
00e7fbf1 call dword ptr [eax + 0x48]
00e7fbf4 pop ecx
00e7fbf5 mov ecx dword ptr [ebp + 8]
00e7fbf8 call 0xe90e04
00e7fbfd pop ecx
00e7fbfe pop ebp
00e7fbff ret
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
