# FreeCamera (0xd650a)

- Ticket: T-337
- RVA: `0xd650a` / VA: `0xeb650a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 18 instructions
- Body SHA256: `0b4f52cd083c2982dbac5e3349c40e66a12390c9f372a60befb458f8ee747f3b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xd650a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd650a.txt`

<!-- procedure-contracts: 0xd650a -->

## Observed static contract
- Direct callees observed: 0x116c0e (FUN_00ef6c0e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:5, cmp:2, movss:2, jne:1, push:1, pop:1, addss:1, je:1, inc:1, and:1, call:1, ret:1
- SSE/FPU mnemonics: addss, movss
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xeb6551, 0x11fd330, 0xeb6551, 0xef6c0e

## Supported behavioral claims
This body a 18-instruction body over 74 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, cmp:2, movss:2, jne:1, push:1, pop:1, addss:1, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x116c0e (FUN_00ef6c0e). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, movss. These are static observations from the retained linear decode of 0xd650a; no runtime behavior is claimed.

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
00eb650a cmp dword ptr [0x123d730] 0
00eb6511 jne 0xeb6551
00eb6513 mov ecx dword ptr [0x12a8e18]
00eb6519 push 0xa
00eb651b pop eax
00eb651c movss xmm0 dword ptr [ecx + 0xb0]
00eb6524 addss xmm0 dword ptr [0x11fd330]
00eb652c movss dword ptr [0x629f50c] xmm0
00eb6534 cmp dword ptr [0xb65b730] eax
00eb653a je 0xeb6551
00eb653c mov ecx dword ptr [ecx + 0x68]
00eb653f inc ecx
00eb6540 and ecx 0x7f
00eb6543 mov dword ptr [ecx*4 + 0xb65b740] eax
00eb654a mov cl 1
00eb654c call 0xef6c0e
00eb6551 mov al 1
00eb6553 ret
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
