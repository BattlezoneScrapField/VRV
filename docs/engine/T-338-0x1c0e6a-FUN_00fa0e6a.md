# FUN_00fa0e6a (0x1c0e6a)

- Ticket: T-338
- RVA: `0x1c0e6a` / VA: `0xfa0e6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 15 instructions
- Body SHA256: `dd7868d7641dd6ea7a4ee1b303c98c4692d1a64dc95070eee1ddd478d46cb9a2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1c0e6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c0e6a.txt`

<!-- procedure-contracts: 0x1c0e6a -->

## Observed static contract
- Direct callees observed: 0x24189 (FUN_00e04189), 0x5c67b (FUN_00e3c67b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, call:2, pop:2, cmp:1, je:1, sub:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfa0e90, 0xe04189, 0xe3c67b

## Supported behavioral claims
This body a 15-instruction body over 41 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:2, call:2, pop:2, cmp:1, je:1, sub:1, add:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x24189 (FUN_00e04189), 0x5c67b (FUN_00e3c67b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c0e6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fa0e6a push ebp
00fa0e6b mov ebp esp
00fa0e6d push ecx
00fa0e6e cmp dword ptr [ebp + 0xc] 0
00fa0e72 je 0xfa0e90
00fa0e74 mov ecx dword ptr [ebp + 0x14]
00fa0e77 call 0xe04189
00fa0e7c mov edx dword ptr [ebp + 0x14]
00fa0e7f sub esp 0xc
00fa0e82 mov ecx dword ptr [0x129a56c]
00fa0e88 call 0xe3c67b
00fa0e8d add esp 0xc
00fa0e90 pop ecx
00fa0e91 pop ebp
00fa0e92 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
