# FUN_00eeb4ef (0x10b4ef)

- Ticket: T-332
- RVA: `0x10b4ef` / VA: `0xeeb4ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 100 bytes, decoded 100 bytes, 28 instructions
- Body SHA256: `603a82676ecfe6329f2ce95bd70a6f0f860f64163fe8aac462bc59260298297a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x10b4ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10b4ef.txt`

<!-- procedure-contracts: 0x10b4ef -->

## Observed static contract
- Direct callees observed: 0x333966 (FUN_01113966), 0x10ae9e (FUN_00eeae9e), 0x2b8e10 (FUN_01098e10), 0x10b0b1 (FUN_00eeb0b1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, call:4, je:3, movaps:3, test:2, lea:2, movups:2, push:1, and:1, sub:1, cmp:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x1247c58, 0x1113966, 0xeeb52b, 0xeeb51b, 0x11fdf10, 0xeeb522, 0x11fde80, 0xeeae9e

## Supported behavioral claims
This body a 28-instruction body over 100 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, call:4, je:3, movaps:3, test:2, lea:2, movups:2, push:1. Branch census: {"calls_direct": 4, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x333966 (FUN_01113966), 0x10ae9e (FUN_00eeae9e), 0x2b8e10 (FUN_01098e10), 0x10b0b1 (FUN_00eeb0b1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10b4ef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00eeb4ef push ebp
00eeb4f0 mov ebp esp
00eeb4f2 and esp 0xfffffff8
00eeb4f5 sub esp 0x10
00eeb4f8 mov ecx 0x1247c58
00eeb4fd call 0x1113966
00eeb502 test eax eax
00eeb504 je 0xeeb52b
00eeb506 cmp dword ptr [0x126c0b8] 0
00eeb50d lea ecx [esp]
00eeb510 je 0xeeb51b
00eeb512 movaps xmm0 xmmword ptr [0x11fdf10]
00eeb519 jmp 0xeeb522
00eeb51b movaps xmm0 xmmword ptr [0x11fde80]
00eeb522 movups xmmword ptr [esp] xmm0
00eeb526 call 0xeeae9e
00eeb52b mov ecx dword ptr [0x126c0b8]
00eeb531 test ecx ecx
00eeb533 je 0xeeb54f
00eeb535 call 0x1098e10
00eeb53a movaps xmm0 xmmword ptr [0x11fde00]
00eeb541 lea edx [esp]
00eeb544 mov ecx eax
00eeb546 movups xmmword ptr [esp] xmm0
00eeb54a call 0xeeb0b1
00eeb54f mov esp ebp
00eeb551 pop ebp
00eeb552 ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
