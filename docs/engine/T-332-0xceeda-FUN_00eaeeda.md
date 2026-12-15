# FUN_00eaeeda (0xceeda)

- Ticket: T-332
- RVA: `0xceeda` / VA: `0xeaeeda`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 127 bytes, decoded 127 bytes, 32 instructions
- Body SHA256: `5a669c844bebb64156dfbfe39c07bc49c14662fd0912a99633df7e09fc956c84`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xceeda.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xceeda.txt`

<!-- procedure-contracts: 0xceeda -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xc0467 (FUN_00ea0467), 0xc0518 (FUN_00ea0518), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0xde110 (FUN_00ebe080), 0xe259c (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:14, push:5, call:5, xor:2, cmp:1, jne:1, jmp:1, inc:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x111e780, 0xe539f5, 0xec6bc0, 0x118c13c, 0xeaef1b, 0xeaef4f, 0xea0467, 0xea0518

## Supported behavioral claims
This body a 32-instruction body over 127 retained bytes with 2 observed direct callers. Mnemonic profile: mov:14, push:5, call:5, xor:2, cmp:1, jne:1, jmp:1, inc:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xc0467 (FUN_00ea0467), 0xc0518 (FUN_00ea0518), 0x739be (__EH_epilog3). Direct callers (sample): 0xde110 (FUN_00ebe080), 0xe259c (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xceeda; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00eaeeda push 4
00eaeedc mov eax 0x111e780
00eaeee1 call 0xe539f5
00eaeee6 mov esi ecx
00eaeee8 mov dword ptr [ebp - 0x10] esi
00eaeeeb push dword ptr [ebp + 0xc]
00eaeeee push dword ptr [ebp + 8]
00eaeef1 call 0xec6bc0
00eaeef6 xor eax eax
00eaeef8 mov dword ptr [ebp - 4] eax
00eaeefb mov dword ptr [esi] 0x118c13c
00eaef01 cmp dword ptr [esi + 0x124] eax
00eaef07 jne 0xeaef1b
00eaef09 mov dword ptr [esi + 0x9c] eax
00eaef0f mov dword ptr [esi + 0x11c] 0x13
00eaef19 jmp 0xeaef4f
00eaef1b mov ecx dword ptr [ebp + 0xc]
00eaef1e xor eax eax
00eaef20 inc eax
00eaef21 mov dword ptr [esi + 0xf0] 0x41c80000
00eaef2b push 0x12
00eaef2d pop edx
00eaef2e mov dword ptr [esi + 0x11c] eax
00eaef34 mov dword ptr [esi + 0x12c] eax
00eaef3a call 0xea0467
00eaef3f push dword ptr [ebp + 8]
00eaef42 mov ecx eax
00eaef44 mov dword ptr [esi + 0x9c] eax
00eaef4a call 0xea0518
00eaef4f mov eax esi
00eaef51 call 0xe539be
00eaef56 ret 8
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
