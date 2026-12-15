# FUN_00f5fc8c (0x17fc8c)

- Ticket: T-336
- RVA: `0x17fc8c` / VA: `0xf5fc8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 18 instructions
- Body SHA256: `0d89f2c4e3961f733937a9eab141e06654b217016979219b6339c22ff41a42b0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x17fc8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17fc8c.txt`

<!-- procedure-contracts: 0x17fc8c -->

## Observed static contract
- Direct callees observed: 0x1827c4 (FUN_00f627c4), 0x1b31f5 (FUN_00f931f5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:6, push:4, call:2, pop:2, test:1, je:1, and:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf627c4, 0xf5fcbe, 0xf931f5, 0xf11dd6

## Supported behavioral claims
This body a 18-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:4, call:2, pop:2, test:1, je:1, and:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1}. Resolved callees (sample): 0x1827c4 (FUN_00f627c4), 0x1b31f5 (FUN_00f931f5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17fc8c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00f5fc8c push esi
00f5fc8d mov esi ecx
00f5fc8f mov eax dword ptr [esi + 0x478]
00f5fc95 mov ecx dword ptr [esi + 0x49c]
00f5fc9b push dword ptr [eax + 0x2758]
00f5fca1 push esi
00f5fca2 call 0xf627c4
00f5fca7 test al al
00f5fca9 je 0xf5fcbe
00f5fcab mov ecx dword ptr [esi + 0x2e8]
00f5fcb1 mov edx esi
00f5fcb3 push 4
00f5fcb5 and ecx 0xf
00f5fcb8 call 0xf931f5
00f5fcbd pop ecx
00f5fcbe mov ecx esi
00f5fcc0 pop esi
00f5fcc1 jmp 0xf11dd6
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
