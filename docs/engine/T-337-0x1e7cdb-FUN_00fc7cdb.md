# FUN_00fc7cdb (0x1e7cdb)

- Ticket: T-337
- RVA: `0x1e7cdb` / VA: `0xfc7cdb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 113 bytes, decoded 113 bytes, 32 instructions
- Body SHA256: `79f4cbf923feb868ac4730537e0b4542d220878f3fb0806e4e01302f7f0e1f08`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1e7cdb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e7cdb.txt`

<!-- procedure-contracts: 0x1e7cdb -->

## Observed static contract
- Direct callees observed: 0x21f83f (FUN_00fff83f), 0x21f83f (FUN_00fff83f), 0x21f53a (FUN_00fff53a), 0x21f83f (FUN_00fff83f), 0x21f83f (FUN_00fff83f), 0x21f83f (FUN_00fff83f), 0x21f53a (FUN_00fff53a)
- Direct callers observed (1 total): 0x1c8c75 (FUN_00fa8c6f)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, call:7, push:3, pop:3, cmp:1, je:1, jmp:1, test:1, sete:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfff83f, 0xfc7d1d, 0xfff83f, 0xfff53a, 0xfff83f, 0xfc7d42, 0xfff83f, 0xfff83f

## Supported behavioral claims
This body a 32-instruction body over 113 retained bytes with 1 observed direct callers. Mnemonic profile: mov:13, call:7, push:3, pop:3, cmp:1, je:1, jmp:1, test:1. Branch census: {"calls_direct": 7, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x21f83f (FUN_00fff83f), 0x21f83f (FUN_00fff83f), 0x21f53a (FUN_00fff53a), 0x21f83f (FUN_00fff83f), 0x21f83f (FUN_00fff83f), 0x21f83f (FUN_00fff83f). Direct callers (sample): 0x1c8c75 (FUN_00fa8c6f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e7cdb; no runtime behavior is claimed.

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
00fc7cdb push ebp
00fc7cdc mov ebp esp
00fc7cde mov ecx dword ptr [0x12a2ec0]
00fc7ce4 push esi
00fc7ce5 call 0xfff83f
00fc7cea mov esi dword ptr [ebp + 8]
00fc7ced mov ecx dword ptr [0x12a2ec0]
00fc7cf3 cmp dword ptr [eax + 0x7c] esi
00fc7cf6 je 0xfc7d1d
00fc7cf8 call 0xfff83f
00fc7cfd mov ecx eax
00fc7cff mov dword ptr [eax + 0x7c] esi
00fc7d02 call 0xfff53a
00fc7d07 mov ecx dword ptr [0x12a2ec0]
00fc7d0d call 0xfff83f
00fc7d12 mov ecx eax
00fc7d14 mov byte ptr [ecx + 0x80] 1
00fc7d1b jmp 0xfc7d42
00fc7d1d push ebx
00fc7d1e call 0xfff83f
00fc7d23 mov ecx dword ptr [0x12a2ec0]
00fc7d29 mov bl byte ptr [eax + 0x80]
00fc7d2f call 0xfff83f
00fc7d34 mov ecx eax
00fc7d36 test bl bl
00fc7d38 pop ebx
00fc7d39 sete al
00fc7d3c mov byte ptr [ecx + 0x80] al
00fc7d42 call 0xfff53a
00fc7d47 pop esi
00fc7d48 pop ebp
00fc7d49 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
