# FUN_00ecb10b (0xeb10b)

- Ticket: T-337
- RVA: `0xeb10b` / VA: `0xecb10b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 21 instructions
- Body SHA256: `f09ebae4df7b298511f57daedc366166b00e538841039c9c3cca8797b5315641`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xeb10b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb10b.txt`

<!-- procedure-contracts: 0xeb10b -->

## Observed static contract
- Direct callees observed: 0xe6042 (FUN_00ec6042)
- Direct callers observed (1 total): 0xeb1bd (FUN_00ecb192)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:3, sub:3, je:3, pop:3, dec:2, jmp:2, push:1, jne:1, call:1, cmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecb142, 0xecb13c, 0xecb13a, 0xec6042, 0xecb13a, 0xec6a84, 0xec7be5

## Supported behavioral claims
This body a 21-instruction body over 61 retained bytes with 1 observed direct callers. Mnemonic profile: mov:3, sub:3, je:3, pop:3, dec:2, jmp:2, push:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xe6042 (FUN_00ec6042). Direct callers (sample): 0xeb1bd (FUN_00ecb192). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb10b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00ecb10b push esi
00ecb10c mov esi ecx
00ecb10e mov eax dword ptr [esi + 0x11c]
00ecb114 dec eax
00ecb115 sub eax 1
00ecb118 je 0xecb142
00ecb11a sub eax 1
00ecb11d je 0xecb13c
00ecb11f dec eax
00ecb120 sub eax 1
00ecb123 jne 0xecb13a
00ecb125 call 0xec6042
00ecb12a cmp byte ptr [esi + 0x158] 0
00ecb131 je 0xecb13a
00ecb133 mov byte ptr [esi + 0x158] 0
00ecb13a pop esi
00ecb13b ret
00ecb13c pop esi
00ecb13d jmp 0xec6a84
00ecb142 pop esi
00ecb143 jmp 0xec7be5
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
