# FUN_00ec2ff6 (0xe2ff6)

- Ticket: T-336
- RVA: `0xe2ff6` / VA: `0xec2ff6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 12 instructions
- Body SHA256: `d24ecb3d2c214c078fde6370424d622d365b1c344a49b2de7fbb9e91933f9083`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xe2ff6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe2ff6.txt`

<!-- procedure-contracts: 0xe2ff6 -->

## Observed static contract
- Direct callees observed: 0xe2eff (FUN_00ec2eff), 0xe2d3a (FUN_00ec2d3a)
- Direct callers observed (1 total): 0xe312b (FUN_00ec3100)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: sub:2, push:2, call:2, ret:2, mov:1, dec:1, je:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec300f, 0xec3016, 0xec2eff, 0xec2d3a

## Supported behavioral claims
This body a 12-instruction body over 33 retained bytes with 1 observed direct callers. Mnemonic profile: sub:2, push:2, call:2, ret:2, mov:1, dec:1, je:1, jne:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0xe2eff (FUN_00ec2eff), 0xe2d3a (FUN_00ec2d3a). Direct callers (sample): 0xe312b (FUN_00ec3100). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe2ff6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00ec2ff6 mov eax dword ptr [ecx + 0x11c]
00ec2ffc dec eax
00ec2ffd sub eax 1
00ec3000 je 0xec300f
00ec3002 sub eax 4
00ec3005 jne 0xec3016
00ec3007 push 1
00ec3009 call 0xec2eff
00ec300e ret
00ec300f push 1
00ec3011 call 0xec2d3a
00ec3016 ret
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
