# FUN_00fd0ab1 (0x1f0ab1)

- Ticket: T-498
- RVA: `0x1f0ab1` / VA: `0xfd0ab1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 19 instructions
- Body SHA256: `547011157be8be1273a6e35ce63e1d6f366549a687f9514656733fa779c48a0d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-498-0x1f0ab1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f0ab1.txt`

<!-- procedure-contracts: 0x1f0ab1 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (13 total): 0x118c7f (FUN_00ef8a0c), 0x118c98 (FUN_00ef8a0c), 0x118db4 (unnamed), 0x118dc3 (unnamed), 0x1928a2 (FUN_00f72897), 0x1eea80 (FUN_00fce9fa), 0x1f0807 (FUN_00fd07bc), 0x1f0856 (FUN_00fd07bc)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:5, push:2, test:2, je:2, xor:1, call:1, inc:1, cmp:1, jb:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfd0adb, 0xfd0ad6, 0xfd0abe

## Supported behavioral claims
A 19-instruction body over 51 retained bytes with 13 observed direct callers. Mnemonic profile: mov:5, push:2, test:2, je:2, xor:1, call:1, inc:1, cmp:1, jb:1, and:1, pop:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x118c7f (FUN_00ef8a0c), 0x118c98 (FUN_00ef8a0c), 0x118db4 (unnamed), 0x118dc3 (unnamed), 0x1928a2 (FUN_00f72897), 0x1eea80 (FUN_00fce9fa). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f0ab1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00fd0ab1 mov edx dword ptr [0x12a23c0]
00fd0ab7 push esi
00fd0ab8 xor esi esi
00fd0aba test edx edx
00fd0abc je 0xfd0adb
00fd0abe mov eax dword ptr [0x12a23c8]
00fd0ac3 mov ecx dword ptr [eax + esi*4]
00fd0ac6 test ecx ecx
00fd0ac8 je 0xfd0ad6
00fd0aca mov eax dword ptr [ecx]
00fd0acc push 1
00fd0ace call dword ptr [eax]
00fd0ad0 mov edx dword ptr [0x12a23c0]
00fd0ad6 inc esi
00fd0ad7 cmp esi edx
00fd0ad9 jb 0xfd0abe
00fd0adb and dword ptr [0x12a23c0] 0
00fd0ae2 pop esi
00fd0ae3 ret
```

## Acceptance
The per-RVA result in [acceptance-t498.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t498.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-498` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
