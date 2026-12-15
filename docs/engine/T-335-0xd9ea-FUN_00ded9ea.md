# FUN_00ded9ea (0xd9ea)

- Ticket: T-335
- RVA: `0xd9ea` / VA: `0xded9ea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 178 bytes, decoded 178 bytes, 59 instructions
- Body SHA256: `fd48a81ec69661465280031e426c05c2c676a72a78e07439a48ec42b9c37b34d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xd9ea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9ea.txt`

<!-- procedure-contracts: 0xd9ea -->

## Observed static contract
- Direct callees observed: 0x3370b0 (FUN_011170b0), 0x3370b0 (FUN_011170b0), 0x336ea0 (FUN_01116ea0), 0xd9ab (FUN_00ded9ab)
- Direct callers observed (4 total): 0xaf6ce (FUN_00e8f338), 0x14762a (FUN_00f2752d), 0x18d557 (FUN_00f6d438), 0x233162 (FUN_01012ede)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:12, mov:11, movss:8, lea:6, call:4, pop:4, subss:3, mulss:3, addss:3, and:1, add:1, sub:1
- SSE/FPU mnemonics: addss, movss, mulss, subss
- Stack memory operands: 15
- Image immediates referenced: 0x11170b0, 0x11170b0, 0x1116ea0, 0xded9ab

## Supported behavioral claims
This body a 59-instruction body over 178 retained bytes with 4 observed direct callers. Mnemonic profile: push:12, mov:11, movss:8, lea:6, call:4, pop:4, subss:3, mulss:3. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x3370b0 (FUN_011170b0), 0x3370b0 (FUN_011170b0), 0x336ea0 (FUN_01116ea0), 0xd9ab (FUN_00ded9ab). Direct callers (sample): 0xaf6ce (FUN_00e8f338), 0x14762a (FUN_00f2752d), 0x18d557 (FUN_00f6d438), 0x233162 (FUN_01012ede). SSE/FPU mnemonics: addss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd9ea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 59 instructions)
```asm
00ded9ea push ebx
00ded9eb mov ebx esp
00ded9ed push ecx
00ded9ee push ecx
00ded9ef and esp 0xfffffff0
00ded9f2 add esp 4
00ded9f5 push ebp
00ded9f6 mov ebp dword ptr [ebx + 4]
00ded9f9 mov dword ptr [esp + 4] ebp
00ded9fd mov ebp esp
00ded9ff sub esp 0x58
00deda02 push esi
00deda03 mov esi dword ptr [ebx + 8]
00deda06 push edi
00deda07 mov dword ptr [ebp - 8] ecx
00deda0a mov edi edx
00deda0c push esi
00deda0d lea ecx [ebp - 0x30]
00deda10 movss dword ptr [ebp - 4] xmm3
00deda15 call 0x11170b0
00deda1a push edi
00deda1b lea ecx [ebp - 0x40]
00deda1e call 0x11170b0
00deda23 movss xmm0 dword ptr [esi + 0x30]
00deda28 lea eax [ebp - 0x30]
00deda2b subss xmm0 dword ptr [edi + 0x30]
00deda30 movss xmm1 dword ptr [ebp - 4]
00deda35 lea ecx [ebp - 0x40]
00deda38 push eax
00deda39 lea eax [ebp - 0x50]
00deda3c movaps xmm3 xmm1
00deda3f push eax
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
