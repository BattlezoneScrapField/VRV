# FUN_00feab8c (0x20ab8c)

- Ticket: T-607
- RVA: `0x20ab8c` / VA: `0xfeab8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 238 bytes, decoded 238 bytes, 68 instructions
- Body SHA256: `af3ea7f2813a2bb28d67769d8563d530822093108f8abce2147241d4bca585df`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x20ab8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20ab8c.txt`

<!-- procedure-contracts: 0x20ab8c -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x16406 (FUN_00df6406), 0x16338 (FUN_00df6338), 0x16338 (FUN_00df6338), 0x229fa (FUN_00e029fa), 0x32d6a8 (FUN_0110d6a8), 0x208f96 (FUN_00fe8f96), 0x120ed (FUN_00df20ed)
- Direct callers observed (4 total): 0x1211e9 (unnamed), 0x1cd3f3 (FUN_00face1e), 0x1ce0dc (FUN_00fae0c3), 0x1d405e (FUN_00fb3a62)
- Branch census: `{"calls_direct": 9, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:21, push:13, call:10, lea:6, cmp:4, pop:3, add:2, and:1, je:1, jb:1, jne:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0x112716e, 0xe53a29, 0x11bbff0, 0xdf6406, 0xfeac03, 0xfeabc9, 0xdf6338, 0x11ae1d4

## Supported behavioral claims
A 68-instruction body over 238 retained bytes with 4 observed direct callers. Mnemonic profile: mov:21, push:13, call:10, lea:6, cmp:4, pop:3, add:2, and:1, je:1, jb:1, jne:1, sub:1. Branch census: {"calls_direct": 9, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x16406 (FUN_00df6406), 0x16338 (FUN_00df6338), 0x16338 (FUN_00df6338), 0x229fa (FUN_00e029fa), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1211e9 (unnamed), 0x1cd3f3 (FUN_00face1e), 0x1ce0dc (FUN_00fae0c3), 0x1d405e (FUN_00fb3a62). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x20ab8c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 68 instructions)
```asm
00feab8c push 0x28
00feab8e mov eax 0x112716e
00feab93 call 0xe53a29
00feab98 mov ebx ecx
00feab9a mov dword ptr [ebp - 0x34] ebx
00feab9d push 0x11bbff0
00feaba2 lea ecx [ebp - 0x2c]
00feaba5 call 0xdf6406
00feabaa mov esi dword ptr [ebp + 8]
00feabad and dword ptr [ebp - 4] 0
00feabb1 mov edi dword ptr [esi + 4]
00feabb4 mov esi dword ptr [esi]
00feabb6 cmp esi edi
00feabb8 je 0xfeac03
00feabba lea eax [ebx + 0x50]
00feabbd mov ebx eax
00feabbf cmp dword ptr [esi + 0x14] 0x10
00feabc3 mov eax esi
00feabc5 jb 0xfeabc9
00feabc7 mov eax dword ptr [esi]
00feabc9 push dword ptr [esi + 0x10]
00feabcc lea ecx [ebp - 0x2c]
00feabcf push eax
00feabd0 call 0xdf6338
00feabd5 push 0x11ae1d4
00feabda call dword ptr [0x11338f4]
00feabe0 pop ecx
00feabe1 push eax
00feabe2 push 0x11ae1d4
00feabe7 lea ecx [ebp - 0x2c]
00feabea call 0xdf6338
00feabef push esi
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
