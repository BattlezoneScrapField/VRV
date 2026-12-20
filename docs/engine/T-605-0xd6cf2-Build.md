# Build (0xd6cf2)

- Ticket: T-605
- RVA: `0xd6cf2` / VA: `0xeb6cf2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 30 instructions
- Body SHA256: `f3cbdc1b2e365bb40c8426a61582364bf9964a2ca8519656efc8f17fa373e136`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6cf2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6cf2.txt`

<!-- procedure-contracts: 0xd6cf2 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x15cc6c (FUN_00f3cc6c), 0x1553de (FUN_00f353de)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:11, and:4, push:3, call:3, test:2, je:2, pop:2, sub:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0xdeb37d, 0xeb6d47, 0xf3cc6c, 0xeb6d47, 0xf353de

## Supported behavioral claims
A 30-instruction body over 90 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, and:4, push:3, call:3, test:2, je:2, pop:2, sub:1, lea:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x15cc6c (FUN_00f3cc6c), 0x1553de (FUN_00f353de). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6cf2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00eb6cf2 push ebp
00eb6cf3 mov ebp esp
00eb6cf5 and esp 0xfffffff8
00eb6cf8 mov ecx dword ptr [ebp + 8]
00eb6cfb sub esp 0x1c
00eb6cfe push esi
00eb6cff call 0xdeb37d
00eb6d04 mov esi eax
00eb6d06 test esi esi
00eb6d08 je 0xeb6d47
00eb6d0a mov ecx dword ptr [ebp + 0xc]
00eb6d0d call 0xf3cc6c
00eb6d12 test eax eax
00eb6d14 je 0xeb6d47
00eb6d16 mov eax dword ptr [eax + 0x1c]
00eb6d19 mov ecx dword ptr [ebp + 0x10]
00eb6d1c and dword ptr [esp + 0x18] 0
00eb6d21 and dword ptr [esp + 0x10] 0
00eb6d26 and dword ptr [esp + 0x14] 0
00eb6d2b mov dword ptr [esp + 0x1c] eax
00eb6d2f lea eax [esp + 8]
00eb6d33 mov dword ptr [esp + 8] ecx
00eb6d37 mov ecx esi
00eb6d39 push eax
00eb6d3a mov dword ptr [esp + 0x10] 0x16
00eb6d42 call 0xf353de
00eb6d47 pop esi
00eb6d48 mov esp ebp
00eb6d4a pop ebp
00eb6d4b ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
