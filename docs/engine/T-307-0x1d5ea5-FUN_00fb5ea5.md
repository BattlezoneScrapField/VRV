# FUN_00fb5ea5 (0x1d5ea5)

- Ticket: T-307
- RVA: `0x1d5ea5` / VA: `0xfb5ea5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 9 instructions
- Body SHA256: `3f7c95537f6908a4ba479ebba1af3858ee680b9158cf100e65e55846600caebc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x1d5ea5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d5ea5.txt`

<!-- procedure-contracts: 0x1d5ea5 -->

## Observed static contract
- Direct callees observed: 0x1df39d (FUN_00fbf39d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: ret:2, mov:2, call:1, test:1, jns:1, xor:1, imul:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbf39d, 0xfb5eb1

## Supported behavioral claims
This body a 9-instruction body over 28 retained bytes with 0 observed direct callers. Mnemonic profile: ret:2, mov:2, call:1, test:1, jns:1, xor:1, imul:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x1df39d (FUN_00fbf39d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d5ea5; no runtime behavior is claimed.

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
00fb5ea5 call 0xfbf39d
00fb5eaa test eax eax
00fb5eac jns 0xfb5eb1
00fb5eae xor eax eax
00fb5eb0 ret
00fb5eb1 imul ecx eax 0xf70
00fb5eb7 mov eax dword ptr [0x129aa54]
00fb5ebc mov eax dword ptr [ecx + eax + 0x54]
00fb5ec0 ret
```

## Acceptance
The per-RVA result in [acceptance-t307.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t307.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-307` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
