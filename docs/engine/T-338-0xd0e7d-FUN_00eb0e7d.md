# FUN_00eb0e7d (0xd0e7d)

- Ticket: T-338
- RVA: `0xd0e7d` / VA: `0xeb0e7d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 15 instructions
- Body SHA256: `df2b588612c0639ef2169cd5177249c5ae5536e3a27bd5b412460d6f26ea430b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd0e7d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd0e7d.txt`

<!-- procedure-contracts: 0xd0e7d -->

## Observed static contract
- Direct callees observed: 0xe1be6 (FUN_00ec1be6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, cmp:2, je:2, and:2, push:1, call:1, jmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeb0e93, 0xeb0e93, 0xec1be6, 0xeb0e9f

## Supported behavioral claims
This body a 15-instruction body over 44 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, cmp:2, je:2, and:2, push:1, call:1, jmp:1, pop:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xe1be6 (FUN_00ec1be6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd0e7d; no runtime behavior is claimed.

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
00eb0e7d push esi
00eb0e7e mov esi ecx
00eb0e80 cmp dword ptr [esi + 0x24] 5
00eb0e84 je 0xeb0e93
00eb0e86 cmp dword ptr [esi + 0x24] 0x13
00eb0e8a je 0xeb0e93
00eb0e8c call 0xec1be6
00eb0e91 jmp 0xeb0e9f
00eb0e93 mov eax dword ptr [esi + 0x34]
00eb0e96 mov eax dword ptr [eax + 0x444]
00eb0e9c mov dword ptr [esi + 0x3c] eax
00eb0e9f and dword ptr [esi + 0x28] 0
00eb0ea3 and dword ptr [esi + 0x2c] 0
00eb0ea7 pop esi
00eb0ea8 ret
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
