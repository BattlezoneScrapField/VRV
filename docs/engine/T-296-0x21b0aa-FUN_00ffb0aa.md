# FUN_00ffb0aa (0x21b0aa)

- Ticket: T-296
- RVA: `0x21b0aa` / VA: `0xffb0aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 137 bytes, decoded 137 bytes, 52 instructions
- Body SHA256: `bd085aa2d6535b267ec037a4223bae183121949c165d76c1d1c94e09a0b702e9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-296-0x21b0aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21b0aa.txt`

<!-- procedure-contracts: 0x21b0aa -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x32f078 (FUN_0110f078), 0x21b309 (FUN_00ffb309), 0x21b531 (FUN_00ffb531), 0x32f2d0 (FUN_0110f2d0), 0x32f29f (FUN_0110f29f), 0x32f29f (FUN_0110f29f), 0x739d3 (FUN_00e539d3)
- Direct callers observed (4 total): 0x21b3e9 (FUN_00ffb3a7), 0x21b411 (FUN_00ffb3fd), 0x21b487 (FUN_00ffb419), 0x21cb10 (FUN_00ffcaef)
- Branch census: `{"calls_direct": 8, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:16, push:10, call:9, lea:5, stosd:4, xor:2, pop:2, test:1, je:1, sub:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x112782e, 0xe53a29, 0x110f078, 0xffb123, 0xffb309, 0x11bdec0, 0xffb531, 0x110f2d0

## Supported behavioral claims
This body a 52-instruction body over 137 retained bytes with 4 observed direct callers. Mnemonic profile: mov:16, push:10, call:9, lea:5, stosd:4, xor:2, pop:2, test:1. Branch census: {"calls_direct": 8, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x32f078 (FUN_0110f078), 0x21b309 (FUN_00ffb309), 0x21b531 (FUN_00ffb531), 0x32f2d0 (FUN_0110f2d0), 0x32f29f (FUN_0110f29f). Direct callers (sample): 0x21b3e9 (FUN_00ffb3a7), 0x21b411 (FUN_00ffb3fd), 0x21b487 (FUN_00ffb419), 0x21cb10 (FUN_00ffcaef). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21b0aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00ffb0aa push 0x18
00ffb0ac mov eax 0x112782e
00ffb0b1 call 0xe53a29
00ffb0b6 mov esi edx
00ffb0b8 mov ebx ecx
00ffb0ba xor eax eax
00ffb0bc lea edi [ebp - 0x24]
00ffb0bf stosd dword ptr es:[edi] eax
00ffb0c0 stosd dword ptr es:[edi] eax
00ffb0c1 stosd dword ptr es:[edi] eax
00ffb0c2 stosd dword ptr es:[edi] eax
00ffb0c3 xor edi edi
00ffb0c5 mov dword ptr [ebp - 0x24] edi
00ffb0c8 mov dword ptr [ebp - 0x20] edi
00ffb0cb mov dword ptr [ebp - 0x1c] edi
00ffb0ce push edi
00ffb0cf push 0xa
00ffb0d1 push ebx
00ffb0d2 lea ecx [ebp - 0x24]
00ffb0d5 mov dword ptr [ebp - 4] edi
00ffb0d8 call 0x110f078
00ffb0dd test al al
00ffb0df je 0xffb123
00ffb0e1 mov ecx esi
00ffb0e3 call 0xffb309
00ffb0e8 push dword ptr [ebp + 8]
00ffb0eb mov esi eax
00ffb0ed mov ecx ebx
00ffb0ef push 0x11bdec0
00ffb0f4 mov edx esi
00ffb0f6 call 0xffb531
00ffb0fb pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t296.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t296.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-296` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
