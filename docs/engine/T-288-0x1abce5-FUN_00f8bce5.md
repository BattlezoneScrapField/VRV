# FUN_00f8bce5 (0x1abce5)

- Ticket: T-288
- RVA: `0x1abce5` / VA: `0xf8bce5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 519 bytes, decoded 519 bytes, 177 instructions
- Body SHA256: `ef81de4a15e0e2c5fdd6aa1253f73c731e3355b041e583b92fd9656efe813701`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-288-0x1abce5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1abce5.txt`

<!-- procedure-contracts: 0x1abce5 -->

## Observed static contract
- Direct callees observed: 0xd980 (FUN_00ded980), 0xd980 (FUN_00ded980), 0xc1e0 (FUN_00dec1e0), 0xc1e0 (FUN_00dec1e0), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "calls_indirect": 16, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: push:65, mov:24, call:21, xor:8, lea:8, add:8, sub:5, inc:5, dec:4, neg:4, sbb:4, cmp:4
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0x123c034, 0xf8be0c, 0xf8be05, 0xf8bd31, 0xf8be05, 0x11334bc, 0xf8bed8, 0x1133494

## Supported behavioral claims
This body a 177-instruction body over 519 retained bytes with 0 observed direct callers. Mnemonic profile: push:65, mov:24, call:21, xor:8, lea:8, add:8, sub:5, inc:5. Branch census: {"calls_direct": 5, "calls_indirect": 16, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xd980 (FUN_00ded980), 0xd980 (FUN_00ded980), 0xc1e0 (FUN_00dec1e0), 0xc1e0 (FUN_00dec1e0), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1abce5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 177 instructions)
```asm
00f8bce5 push ebp
00f8bce6 mov ebp esp
00f8bce8 sub esp 0x44
00f8bceb mov eax dword ptr [0x123c034]
00f8bcf0 xor eax ebp
00f8bcf2 mov dword ptr [ebp - 4] eax
00f8bcf5 mov eax dword ptr [ebp + 0xc]
00f8bcf8 push ebx
00f8bcf9 mov ebx dword ptr [ebp + 8]
00f8bcfc push esi
00f8bcfd push edi
00f8bcfe sub eax 0x110
00f8bd03 je 0xf8be0c
00f8bd09 sub eax 1
00f8bd0c jne 0xf8be05
00f8bd12 movzx eax word ptr [ebp + 0x10]
00f8bd16 sub eax 1
00f8bd19 je 0xf8bd31
00f8bd1b sub eax 1
00f8bd1e jne 0xf8be05
00f8bd24 push eax
00f8bd25 push ebx
00f8bd26 call dword ptr [0x11334bc]
00f8bd2c jmp 0xf8bed8
00f8bd31 mov edi dword ptr [0x1133494]
00f8bd37 push 0x40
00f8bd39 push 0xb65caf0
00f8bd3e push 0x3e8
00f8bd43 push ebx
00f8bd44 call edi
00f8bd46 mov esi dword ptr [0x1133490]
00f8bd4c push 0x3ea
```

## Acceptance
The per-RVA result in [acceptance-t288.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t288.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-288` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
