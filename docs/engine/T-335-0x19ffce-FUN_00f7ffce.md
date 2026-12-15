# FUN_00f7ffce (0x19ffce)

- Ticket: T-335
- RVA: `0x19ffce` / VA: `0xf7ffce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 98 bytes, decoded 98 bytes, 31 instructions
- Body SHA256: `dbcb39735833fd0c860938cc4d9dc7e6eb04d92d36132707b75c7167306904dc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x19ffce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19ffce.txt`

<!-- procedure-contracts: 0x19ffce -->

## Observed static contract
- Direct callees observed: 0x1a00c2 (FUN_00f800c2), 0x21f83f (FUN_00fff83f)
- Direct callers observed (4 total): 0xde4ca (FUN_00ebe3bd), 0xe154c (FUN_00ec11b2), 0xe1627 (FUN_00ec11b2), 0x1acdf1 (FUN_00f8cda4)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:10, call:3, mov:2, movss:2, lea:2, movsd:2, pop:2, add:1, cvtpd2ps:1, addss:1, cvtps2pd:1, fadd:1
- SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss
- Stack memory operands: 5
- Image immediates referenced: 0xf800c2, 0xfff83f, 0x11337d4

## Supported behavioral claims
This body a 31-instruction body over 98 retained bytes with 4 observed direct callers. Mnemonic profile: push:10, call:3, mov:2, movss:2, lea:2, movsd:2, pop:2, add:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x1a00c2 (FUN_00f800c2), 0x21f83f (FUN_00fff83f). Direct callers (sample): 0xde4ca (FUN_00ebe3bd), 0xe154c (FUN_00ec11b2), 0xe1627 (FUN_00ec11b2), 0x1acdf1 (FUN_00f8cda4). SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss. These are static observations from the retained linear decode of 0x19ffce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00f7ffce push ebp
00f7ffcf mov ebp esp
00f7ffd1 push ecx
00f7ffd2 push ecx
00f7ffd3 push dword ptr [ebp + 8]
00f7ffd6 movss xmm2 dword ptr [0x12710dc]
00f7ffde lea eax [ebp - 4]
00f7ffe1 movss xmm1 dword ptr [0x12710e0]
00f7ffe9 push edx
00f7ffea push ecx
00f7ffeb push ecx
00f7ffec push eax
00f7ffed lea edx [ebp - 8]
00f7fff0 call 0xf800c2
00f7fff5 mov ecx dword ptr [0x12a2ec0]
00f7fffb add esp 0x14
00f7fffe call 0xfff83f
00f80003 push ecx
00f80004 push ecx
00f80005 movsd xmm0 qword ptr [eax + 0x90]
00f8000d cvtpd2ps xmm0 xmm0
00f80011 addss xmm0 xmm0
00f80015 cvtps2pd xmm0 xmm0
00f80018 movsd qword ptr [esp] xmm0
00f8001d call dword ptr [0x11337d4]
00f80023 fadd dword ptr [ebp - 4]
00f80026 pop ecx
00f80027 pop ecx
00f80028 fstp dword ptr [0x12710dc]
00f8002e leave
00f8002f ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
