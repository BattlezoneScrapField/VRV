# FUN_0108af3b (0x2aaf3b)

- Ticket: T-333
- RVA: `0x2aaf3b` / VA: `0x108af3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 70 bytes, decoded 70 bytes, 24 instructions
- Body SHA256: `b23e6d993f6720795dc3b17405fc79fc49c0f387e756c5b7709edaf5b542b325`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2aaf3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2aaf3b.txt`

<!-- procedure-contracts: 0x2aaf3b -->

## Observed static contract
- Direct callees observed: 0x29a712 (FUN_0107a712), 0x72e8d (FUN_00e52e8d), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:6, pop:6, mov:4, call:3, and:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x108af5a, 0x107a712, 0xe52e8d, 0xe52e8d

## Supported behavioral claims
This body a 24-instruction body over 70 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, pop:6, mov:4, call:3, and:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x29a712 (FUN_0107a712), 0x72e8d (FUN_00e52e8d), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2aaf3b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
0108af3b push esi
0108af3c mov esi ecx
0108af3e push edi
0108af3f mov edi dword ptr [esi + 0x628]
0108af45 test edi edi
0108af47 je 0x108af5a
0108af49 mov ecx edi
0108af4b call 0x107a712
0108af50 push 0x3c
0108af52 push edi
0108af53 call 0xe52e8d
0108af58 pop ecx
0108af59 pop ecx
0108af5a and dword ptr [esi + 0x628] 0
0108af61 push 0x40
0108af63 push dword ptr [esi + 0x62c]
0108af69 call 0xe52e8d
0108af6e and dword ptr [esi + 0x62c] 0
0108af75 pop ecx
0108af76 pop ecx
0108af77 pop edi
0108af78 mov byte ptr [esi + 0x5e4] 0
0108af7f pop esi
0108af80 ret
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
