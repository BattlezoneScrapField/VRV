# Attack (0xd7163)

- Ticket: T-333
- RVA: `0xd7163` / VA: `0xeb7163`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 21 instructions
- Body SHA256: `d0a1e64046ca58ff8079ea9d6309d3dd8b51926c01e99618490d487ef566fe5a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd7163.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd7163.txt`

<!-- procedure-contracts: 0xd7163 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x1553de (FUN_00f353de)
- Direct callers observed (3 total): 0x28a194 (FUN_01069e34), 0x28a341 (FUN_01069e34), 0x28a4c7 (FUN_0106a3a0)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:8, and:3, push:2, call:2, sub:1, test:1, je:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0xdeb37d, 0xeb719f, 0xf353de

## Supported behavioral claims
This body a 21-instruction body over 62 retained bytes with 3 observed direct callers. Mnemonic profile: mov:8, and:3, push:2, call:2, sub:1, test:1, je:1, lea:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x1553de (FUN_00f353de). Direct callers (sample): 0x28a194 (FUN_01069e34), 0x28a341 (FUN_01069e34), 0x28a4c7 (FUN_0106a3a0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd7163; no runtime behavior is claimed.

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
00eb7163 push ebp
00eb7164 mov ebp esp
00eb7166 mov ecx dword ptr [ebp + 8]
00eb7169 sub esp 0x1c
00eb716c call 0xdeb37d
00eb7171 test eax eax
00eb7173 je 0xeb719f
00eb7175 mov ecx dword ptr [ebp + 0x10]
00eb7178 and dword ptr [ebp - 0xc] 0
00eb717c and dword ptr [ebp - 0x10] 0
00eb7180 and dword ptr [ebp - 8] 0
00eb7184 mov dword ptr [ebp - 0x1c] ecx
00eb7187 mov ecx dword ptr [ebp + 0xc]
00eb718a mov dword ptr [ebp - 0x14] ecx
00eb718d lea ecx [ebp - 0x1c]
00eb7190 push ecx
00eb7191 mov ecx eax
00eb7193 mov dword ptr [ebp - 0x18] 4
00eb719a call 0xf353de
00eb719f leave
00eb71a0 ret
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
