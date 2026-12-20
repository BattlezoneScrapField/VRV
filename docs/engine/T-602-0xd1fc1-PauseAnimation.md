# PauseAnimation (0xd1fc1)

- Ticket: T-602
- RVA: `0xd1fc1` / VA: `0xeb1fc1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 14 instructions
- Body SHA256: `c0a0b5d4c97f6f705107904d95f8b9b15bdcb47d503ef2357af7048fec58abf6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd1fc1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1fc1.txt`

<!-- procedure-contracts: 0xd1fc1 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, pop:2, ret:2, and:2, push:1, call:1, test:1, jne:1, cvttss2si:1
- SSE/FPU mnemonics: cvttss2si
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb1fd4

## Supported behavioral claims
A 14-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, ret:2, and:2, push:1, call:1, test:1, jne:1, cvttss2si:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: cvttss2si. These are static observations from the retained linear decode of 0xd1fc1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb1fc1 push ebp
00eb1fc2 mov ebp esp
00eb1fc4 mov ecx dword ptr [ebp + 8]
00eb1fc7 call 0xf36c88
00eb1fcc mov ecx eax
00eb1fce test ecx ecx
00eb1fd0 jne 0xeb1fd4
00eb1fd2 pop ebp
00eb1fd3 ret
00eb1fd4 cvttss2si eax dword ptr [ecx + 0x27c]
00eb1fdc and dword ptr [ecx + 0x27c] 0
00eb1fe3 and dword ptr [ecx + 0x24c] 0xfffffffe
00eb1fea pop ebp
00eb1feb ret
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
