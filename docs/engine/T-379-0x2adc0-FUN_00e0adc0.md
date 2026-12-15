# FUN_00e0adc0 (0x2adc0)

- Ticket: T-379
- RVA: `0x2adc0` / VA: `0xe0adc0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 27 instructions
- Body SHA256: `29a0dd6ab7c7079fe08507fc91f6e6f51b8f926b30bb690e2b0e98814762c97b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0x2adc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2adc0.txt`

<!-- procedure-contracts: 0x2adc0 -->

## Observed static contract
- Direct callees observed: 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:10, push:9, call:3, lea:2, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1185e58, 0x11b2e74, 0x10724d2, 0x10724d2, 0x11b2fe0, 0x110d6a8

## Supported behavioral claims
This body a 27-instruction body over 125 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, push:9, call:3, lea:2, add:1, pop:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2adc0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00e0adc0 push ebp
00e0adc1 mov ebp esp
00e0adc3 push ecx
00e0adc4 push 1
00e0adc6 lea ecx [ebp + 0x38]
00e0adc9 mov dword ptr [0xb642060] 0x1185e58
00e0add3 mov dword ptr [0xb642058] 0x11b2e74
00e0addd mov dword ptr [0xb64205c] 0x8b
00e0ade7 mov dword ptr [0xb642064] 2
00e0adf1 mov byte ptr [0xb642069] 1
00e0adf8 call 0x10724d2
00e0adfd push eax
00e0adfe push ecx
00e0adff push 1
00e0ae01 lea ecx [ebp + 0x24]
00e0ae04 call 0x10724d2
00e0ae09 push eax
00e0ae0a push 0x11b2fe0
00e0ae0f push 0xb642054
00e0ae14 call 0x110d6a8
00e0ae19 mov eax dword ptr [0x12a21a0]
00e0ae1e add esp 0x10
00e0ae21 mov dword ptr [eax + 0x2c] 4
00e0ae28 mov byte ptr [0x129a173] 1
00e0ae2f mov dword ptr [0x129a57c] 0xa
00e0ae39 pop ebp
00e0ae3a ret 0x58
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
