# FUN_00f62ece (0x182ece)

- Ticket: T-329
- RVA: `0x182ece` / VA: `0xf62ece`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 97 bytes, decoded 97 bytes, 23 instructions
- Body SHA256: `9078f1ec4cfe5574c9062296c86989b23f4f49bad62248e2b7d8e71e0f1d2435`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x182ece.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x182ece.txt`

<!-- procedure-contracts: 0x182ece -->

## Observed static contract
- Direct callees observed: 0x173d30 (FUN_00f53d30)
- Direct callers observed (1 total): 0x470e (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, push:7, pop:2, call:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11a60fc, 0xf53d30, 0x11a610c

## Supported behavioral claims
This body a 23-instruction body over 97 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:7, pop:2, call:1, and:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x173d30 (FUN_00f53d30). Direct callers (sample): 0x470e (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x182ece; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00f62ece push ebp
00f62ecf mov ebp esp
00f62ed1 push ecx
00f62ed2 push esi
00f62ed3 push ecx
00f62ed4 push 0x11a60fc
00f62ed9 mov esi 0x15dfe10
00f62ede push 0x54454c45
00f62ee3 mov ecx esi
00f62ee5 call 0xf53d30
00f62eea and dword ptr [0x15e29a0] 0
00f62ef1 mov eax esi
00f62ef3 push 2
00f62ef5 pop ecx
00f62ef6 mov dword ptr [0x15dfe10] 0x11a610c
00f62f00 mov dword ptr [0x15e0484] ecx
00f62f06 mov dword ptr [0x15e0488] ecx
00f62f0c mov dword ptr [0x15e29a4] 0x250000
00f62f16 mov dword ptr [0x15e29a8] 0xff000f1f
00f62f20 mov dword ptr [0x15e29ac] 0x3dcccccd
00f62f2a pop esi
00f62f2b leave
00f62f2c ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
