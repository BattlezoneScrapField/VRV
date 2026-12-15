# Stop (0xd6f05)

- Ticket: T-333
- RVA: `0xd6f05` / VA: `0xeb6f05`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 21 instructions
- Body SHA256: `d071ad034d446316e3b68ea130bab9cca19d0dbab6451cd714cd655a1ce452b7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd6f05.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6f05.txt`

<!-- procedure-contracts: 0xd6f05 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x1553de (FUN_00f353de)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:2, call:2, sub:1, test:1, je:1, and:1, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0xdeb37d, 0xeb6f3e, 0xf353de

## Supported behavioral claims
This body a 21-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:2, call:2, sub:1, test:1, je:1, and:1, xor:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x1553de (FUN_00f353de). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6f05; no runtime behavior is claimed.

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
00eb6f05 push ebp
00eb6f06 mov ebp esp
00eb6f08 mov ecx dword ptr [ebp + 8]
00eb6f0b sub esp 0x18
00eb6f0e call 0xdeb37d
00eb6f13 test eax eax
00eb6f15 je 0xeb6f3e
00eb6f17 mov ecx dword ptr [ebp + 0xc]
00eb6f1a and dword ptr [ebp - 8] 0
00eb6f1e mov dword ptr [ebp - 0x18] ecx
00eb6f21 xor ecx ecx
00eb6f23 mov dword ptr [ebp - 0x10] ecx
00eb6f26 mov dword ptr [ebp - 0xc] ecx
00eb6f29 mov dword ptr [ebp - 4] ecx
00eb6f2c lea ecx [ebp - 0x18]
00eb6f2f push ecx
00eb6f30 mov ecx eax
00eb6f32 mov dword ptr [ebp - 0x14] 2
00eb6f39 call 0xf353de
00eb6f3e leave
00eb6f3f ret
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
