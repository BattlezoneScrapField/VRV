# FUN_00e1cfce (0x3cfce)

- Ticket: T-299
- RVA: `0x3cfce` / VA: `0xe1cfce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 137 bytes, decoded 137 bytes, 54 instructions
- Body SHA256: `904cebc4c85458a1ba5527d56e354ee6d4fc5daf59a607b2fa86b171ce16799d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-299-0x3cfce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3cfce.txt`

<!-- procedure-contracts: 0x3cfce -->

## Observed static contract
- Direct callees observed: 0x3cf5a (FUN_00e1cf5a), 0x19aea (FUN_00df9aea), 0xe038 (FUN_00dee038), 0xb814 (FUN_00deb814), 0x72e4c (__security_check_cookie)
- Direct callers observed (14 total): 0x238b68 (FUN_01018ab1), 0x238b98 (FUN_01018ab1), 0x238bc8 (FUN_01018ab1), 0x238bf8 (FUN_01018ab1), 0x238c28 (FUN_01018ab1), 0x238c58 (FUN_01018ab1), 0x238c88 (FUN_01018ab1), 0x238cb8 (FUN_01018ab1)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:18, push:15, call:5, lea:3, pop:3, xor:2, add:2, sub:1, and:1, cmp:1, jne:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x123c034, 0xe1cf5a, 0xe1d044, 0xdf9aea, 0xdee038, 0xdeb814, 0xe52e4c

## Supported behavioral claims
This body a 54-instruction body over 137 retained bytes with 14 observed direct callers. Mnemonic profile: mov:18, push:15, call:5, lea:3, pop:3, xor:2, add:2, sub:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x3cf5a (FUN_00e1cf5a), 0x19aea (FUN_00df9aea), 0xe038 (FUN_00dee038), 0xb814 (FUN_00deb814), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x238b68 (FUN_01018ab1), 0x238b98 (FUN_01018ab1), 0x238bc8 (FUN_01018ab1), 0x238bf8 (FUN_01018ab1), 0x238c28 (FUN_01018ab1), 0x238c58 (FUN_01018ab1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3cfce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00e1cfce push ebp
00e1cfcf mov ebp esp
00e1cfd1 sub esp 0xc
00e1cfd4 mov eax dword ptr [0x123c034]
00e1cfd9 xor eax ebp
00e1cfdb mov dword ptr [ebp - 4] eax
00e1cfde and dword ptr [ebp - 8] 0
00e1cfe2 lea eax [ebp - 8]
00e1cfe5 push ebx
00e1cfe6 push esi
00e1cfe7 mov esi dword ptr [ebp + 8]
00e1cfea push esi
00e1cfeb push eax
00e1cfec call 0xe1cf5a
00e1cff1 mov ebx dword ptr [0xb6925a4]
00e1cff7 mov eax dword ptr [ebp - 8]
00e1cffa cmp eax ebx
00e1cffc jne 0xe1d044
00e1cffe mov ebx dword ptr [ebx]
00e1d000 lea eax [ebp - 8]
00e1d003 push edi
00e1d004 push ecx
00e1d005 push eax
00e1d006 mov edi dword ptr [ebx + 4]
00e1d009 push ecx
00e1d00a push edi
00e1d00b push ebx
00e1d00c mov dword ptr [ebp - 8] esi
00e1d00f call 0xdf9aea
00e1d014 push ecx
00e1d015 mov ecx 0xb6925a4
00e1d01a mov esi eax
```

## Acceptance
The per-RVA result in [acceptance-t299.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t299.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-299` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
