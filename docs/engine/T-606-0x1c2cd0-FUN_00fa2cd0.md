# FUN_00fa2cd0 (0x1c2cd0)

- Ticket: T-606
- RVA: `0x1c2cd0` / VA: `0xfa2cd0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1217 bytes, decoded 1217 bytes, 281 instructions
- Body SHA256: `2486904067d5b69152459228be2b65424034c79719da6aa3ea1ff553589fb2b1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c2cd0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c2cd0.txt`

<!-- procedure-contracts: 0x1c2cd0 -->

## Observed static contract
- Direct callees observed: 0x1c3d3f (FUN_00fa3d3f), 0x1c4e00 (FUN_00fa4e00), 0x1dfc91 (FUN_00fbfc91), 0x1dfcc6 (FUN_00fbfcc6), 0x1c531a (FUN_00fa531a), 0x207695 (FUN_00fe7695), 0x32d6a8 (FUN_0110d6a8), 0x1c4269 (FUN_00fa4269)
- Direct callers observed (3 total): 0x1c2c16 (FUN_00fa2aec), 0x1c2cbe (FUN_00fa2c36), 0x1d347e (FUN_00fb33a7)
- Branch census: `{"calls_direct": 37, "calls_indirect": 1, "jumps_conditional": 49, "jumps_direct": 32, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:59, cmp:40, call:38, jmp:33, jne:24, push:23, test:10, je:10, js:5, add:4, pop:4, sub:4
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0xfa318c, 0xfa309c, 0xfa318c, 0xfa3194, 0xfa3d3f, 0xfa318c, 0xfa318c, 0xfa4e00

## Supported behavioral claims
A 281-instruction body over 1217 retained bytes with 3 observed direct callers. Mnemonic profile: mov:59, cmp:40, call:38, jmp:33, jne:24, push:23, test:10, je:10, js:5, add:4, pop:4, sub:4. Branch census: {"calls_direct": 37, "calls_indirect": 1, "jumps_conditional": 49, "jumps_direct": 32, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x1c3d3f (FUN_00fa3d3f), 0x1c4e00 (FUN_00fa4e00), 0x1dfc91 (FUN_00fbfc91), 0x1dfcc6 (FUN_00fbfcc6), 0x1c531a (FUN_00fa531a), 0x207695 (FUN_00fe7695). Direct callers (sample): 0x1c2c16 (FUN_00fa2aec), 0x1c2cbe (FUN_00fa2c36), 0x1d347e (FUN_00fb33a7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c2cd0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 281 instructions)
```asm
00fa2cd0 push ebp
00fa2cd1 mov ebp esp
00fa2cd3 push ecx
00fa2cd4 push ebx
00fa2cd5 push esi
00fa2cd6 push edi
00fa2cd7 mov edi ecx
00fa2cd9 mov esi edx
00fa2cdb cmp edi 0x4000
00fa2ce1 jb 0xfa318c
00fa2ce7 mov al byte ptr [edi + 3]
00fa2cea movzx ecx al
00fa2ced test al al
00fa2cef jns 0xfa309c
00fa2cf5 add ecx -0x80
00fa2cf8 cmp ecx 0x20
00fa2cfb ja 0xfa318c
00fa2d01 jmp dword ptr [ecx*4 + 0xfa3194]
00fa2d08 mov ecx edi
00fa2d0a call 0xfa3d3f
00fa2d0f jmp 0xfa318c
00fa2d14 cmp byte ptr [0x129aa0d] 0
00fa2d1b je 0xfa318c
00fa2d21 mov ecx edi
00fa2d23 call 0xfa4e00
00fa2d28 jmp 0xfa318c
00fa2d2d cmp byte ptr [0x129aa0d] 0
00fa2d34 jne 0xfa2d4b
00fa2d36 test esi esi
00fa2d38 js 0xfa318c
00fa2d3e call 0xfbfc91
00fa2d43 test al al
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
