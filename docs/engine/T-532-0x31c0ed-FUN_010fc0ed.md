# FUN_010fc0ed (0x31c0ed)

- Ticket: T-532
- RVA: `0x31c0ed` / VA: `0x10fc0ed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 104 bytes, decoded 104 bytes, 42 instructions
- Body SHA256: `b3e745b3bea4ad0e8dc8458a7cb8f3f2cf1fc1f654ca40489b41388fb02b9242`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-532-0x31c0ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31c0ed.txt`

<!-- procedure-contracts: 0x31c0ed -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x31c091 (FUN_010fbfc5), 0x31c250 (FUN_010fc155), 0x31c391 (FUN_010fc155), 0x31c51e (FUN_010fc495)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:12, mov:8, pop:4, lea:3, call:2, add:2, inc:2, test:2, jne:2, sub:2, cmp:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11fa7e0, 0x1133958, 0x10fc117, 0x10fc13c, 0x1133900, 0x10fc13f

## Supported behavioral claims
A 42-instruction body over 104 retained bytes with 4 observed direct callers. Mnemonic profile: push:12, mov:8, pop:4, lea:3, call:2, add:2, inc:2, test:2, jne:2, sub:2, cmp:1, je:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x31c091 (FUN_010fbfc5), 0x31c250 (FUN_010fc155), 0x31c391 (FUN_010fc155), 0x31c51e (FUN_010fc495). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31c0ed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
010fc0ed push ebp
010fc0ee mov ebp esp
010fc0f0 push ebx
010fc0f1 push esi
010fc0f2 push edi
010fc0f3 mov edi ecx
010fc0f5 mov ebx 0x80
010fc0fa push -1
010fc0fc push 0x11fa7e0
010fc101 push ebx
010fc102 lea esi [edi + 0x2c0]
010fc108 push esi
010fc109 call dword ptr [0x1133958]
010fc10f mov ecx esi
010fc111 add esp 0x10
010fc114 lea edx [ecx + 1]
010fc117 mov al byte ptr [ecx]
010fc119 inc ecx
010fc11a test al al
010fc11c jne 0x10fc117
010fc11e sub ecx edx
010fc120 cmp dword ptr [ebp + 8] 0
010fc124 mov dword ptr [edi + 0x344] ecx
010fc12a je 0x10fc13c
010fc12c push -1
010fc12e push dword ptr [ebp + 8]
010fc131 push ebx
010fc132 push esi
010fc133 call dword ptr [0x1133900]
010fc139 add esp 0x10
010fc13c lea ecx [esi + 1]
010fc13f mov al byte ptr [esi]
```

## Acceptance
The per-RVA result in [acceptance-t532.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t532.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-532` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
