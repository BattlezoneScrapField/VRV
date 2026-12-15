# FUN_0104facd (0x26facd)

- Ticket: T-416
- RVA: `0x26facd` / VA: `0x104facd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 478 bytes, decoded 478 bytes, 157 instructions
- Body SHA256: `4aad0cc0cf521753fc66ed301fc1ed085a6017088a970e0dac80ba6f1fa3d6a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-416-0x26facd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x26facd.txt`

<!-- procedure-contracts: 0x26facd -->

## Observed static contract
- Direct callees observed: 0x32c5dc (FUN_0110c5dc), 0x32c5dc (FUN_0110c5dc), 0x210905 (FUN_00ff0905), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset), 0x2757fc (FUN_010557fc)
- Direct callers observed (1 total): 0x118b29 (FUN_00ef8a0c)
- Branch census: `{"calls_direct": 19, "jumps_conditional": 14, "returns": 1}`
- Mnemonic profile: mov:40, push:26, call:19, add:8, and:7, xor:6, je:6, test:5, inc:5, cmp:5, pop:5, jl:4
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0x1196900, 0x110c5dc, 0x11969c8, 0x110c5dc, 0xff0905, 0xe5458d, 0xe5458d, 0xe5458d

## Supported behavioral claims
This body a 157-instruction body over 478 retained bytes with 1 observed direct callers. Mnemonic profile: mov:40, push:26, call:19, add:8, and:7, xor:6, je:6, test:5, inc:5, cmp:5, pop:5, jl:4. Branch census: {"calls_direct": 19, "jumps_conditional": 14, "returns": 1}. Resolved callees (sample): 0x32c5dc (FUN_0110c5dc), 0x32c5dc (FUN_0110c5dc), 0x210905 (FUN_00ff0905), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset). Direct callers (sample): 0x118b29 (FUN_00ef8a0c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x26facd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 157 instructions)
```asm
0104facd push ebp
0104face mov ebp esp
0104fad0 sub esp 0x1c
0104fad3 push ebx
0104fad4 push esi
0104fad5 push edi
0104fad6 mov ecx 0x1196900
0104fadb call 0x110c5dc
0104fae0 mov ecx 0x11969c8
0104fae5 mov dword ptr [ebp - 0x14] eax
0104fae8 call 0x110c5dc
0104faed mov dword ptr [ebp - 0x18] eax
0104faf0 call 0xff0905
0104faf5 mov ebx 0x100
0104fafa push ebx
0104fafb push 0
0104fafd push 0x12fa9b0
0104fb02 call 0xe5458d
0104fb07 add esp 0xc
0104fb0a push ebx
0104fb0b push 0
0104fb0d push 0x12fa8b0
0104fb12 call 0xe5458d
0104fb17 add esp 0xc
0104fb1a push ebx
0104fb1b push 0
0104fb1d push 0x12fabb0
0104fb22 call 0xe5458d
0104fb27 add esp 0xc
0104fb2a push ebx
0104fb2b push 0
0104fb2d push 0x12faab0
```

## Acceptance
The per-RVA result in [acceptance-t416.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t416.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-416` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
