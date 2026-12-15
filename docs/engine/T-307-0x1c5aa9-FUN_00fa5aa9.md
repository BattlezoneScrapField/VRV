# FUN_00fa5aa9 (0x1c5aa9)

- Ticket: T-307
- RVA: `0x1c5aa9` / VA: `0xfa5aa9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 396 bytes, decoded 396 bytes, 124 instructions
- Body SHA256: `589b7c964a833c3470f802d5a0e0a442fa02633ed472c41663326b075dcdf320`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x1c5aa9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c5aa9.txt`

<!-- procedure-contracts: 0x1c5aa9 -->

## Observed static contract
- Direct callees observed: 0xaf2c (FUN_00deaf2c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c)
- Direct callers observed (1 total): 0x1d4306 (FUN_00fb4290)
- Branch census: `{"calls_direct": 18, "calls_indirect": 2, "jumps_conditional": 8, "returns": 1}`
- Mnemonic profile: push:47, call:20, mov:14, add:8, cmp:7, lea:7, pop:5, je:4, xor:3, jb:3, and:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xfa5c20, 0xfa5c20, 0x11ae838, 0x1185ba4, 0xdeaf2c, 0x11a7eac, 0x1133890

## Supported behavioral claims
This body a 124-instruction body over 396 retained bytes with 1 observed direct callers. Mnemonic profile: push:47, call:20, mov:14, add:8, cmp:7, lea:7, pop:5, je:4. Branch census: {"calls_direct": 18, "calls_indirect": 2, "jumps_conditional": 8, "returns": 1}. Resolved callees (sample): 0xaf2c (FUN_00deaf2c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c). Direct callers (sample): 0x1d4306 (FUN_00fb4290). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c5aa9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 124 instructions)
```asm
00fa5aa9 push ebp
00fa5aaa mov ebp esp
00fa5aac and esp 0xfffffff8
00fa5aaf sub esp 0x22c
00fa5ab5 mov eax dword ptr [0x123c034]
00fa5aba xor eax esp
00fa5abc mov dword ptr [esp + 0x228] eax
00fa5ac3 cmp byte ptr [0xb673b08] 0
00fa5aca push ebx
00fa5acb push esi
00fa5acc push edi
00fa5acd je 0xfa5c20
00fa5ad3 xor ebx ebx
00fa5ad5 mov byte ptr [0xb673b08] bl
00fa5adb cmp word ptr [0x1261fb8] bx
00fa5ae2 je 0xfa5c20
00fa5ae8 push 0x11ae838
00fa5aed push 0x1261fb8
00fa5af2 lea eax [esp + 0x30]
00fa5af6 push 0x1185ba4
00fa5afb push eax
00fa5afc call 0xdeaf2c
00fa5b01 push 0x20
00fa5b03 lea eax [esp + 0x3c]
00fa5b07 push 0x11a7eac
00fa5b0c push eax
00fa5b0d call dword ptr [0x1133890]
00fa5b13 mov esi eax
00fa5b15 add esp 0x1c
00fa5b18 test esi esi
00fa5b1a je 0xfa5c20
00fa5b20 mov edi 0x11ae8c8
```

## Acceptance
The per-RVA result in [acceptance-t307.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t307.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-307` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
