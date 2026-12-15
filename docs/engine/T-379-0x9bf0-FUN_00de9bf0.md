# FUN_00de9bf0 (0x9bf0)

- Ticket: T-379
- RVA: `0x9bf0` / VA: `0xde9bf0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 390 bytes, decoded 390 bytes, 124 instructions
- Body SHA256: `1a0e42ae0a06cc4965001c647cc4810f442d302df8d98c33ecb074fee6a2d039`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0x9bf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9bf0.txt`

<!-- procedure-contracts: 0x9bf0 -->

## Observed static contract
- Direct callees observed: 0x72e5d (FUN_00e52e5d), 0x72e5d (FUN_00e52e5d), 0x72e8d (FUN_00e52e8d), 0x733c5 (_atexit), 0xb067 (FUN_00deb067)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "calls_indirect": 4, "jumps_conditional": 10, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:30, push:21, cmp:11, add:10, call:9, lea:5, jmp:5, pop:5, xor:3, ja:3, or:3, jb:3
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x111b49a, 0x123c034, 0x11cccbc, 0x11338f4, 0x125880c, 0xde9c68, 0x1258808, 0x12587f8

## Supported behavioral claims
This body a 124-instruction body over 390 retained bytes with 0 observed direct callers. Mnemonic profile: mov:30, push:21, cmp:11, add:10, call:9, lea:5, jmp:5, pop:5, xor:3, ja:3, or:3, jb:3. Branch census: {"calls_direct": 5, "calls_indirect": 4, "jumps_conditional": 10, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x72e5d (FUN_00e52e5d), 0x72e5d (FUN_00e52e5d), 0x72e8d (FUN_00e52e8d), 0x733c5 (_atexit), 0xb067 (FUN_00deb067). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9bf0; no runtime behavior is claimed.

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
00de9bf0 push ebp
00de9bf1 mov ebp esp
00de9bf3 push -1
00de9bf5 push 0x111b49a
00de9bfa mov eax dword ptr fs:[0]
00de9c00 push eax
00de9c01 push ecx
00de9c02 push ebx
00de9c03 push esi
00de9c04 push edi
00de9c05 mov eax dword ptr [0x123c034]
00de9c0a xor eax ebp
00de9c0c push eax
00de9c0d lea eax [ebp - 0xc]
00de9c10 mov dword ptr fs:[0] eax
00de9c16 push 0x11cccbc
00de9c1b mov dword ptr [ebp - 4] 0
00de9c22 call dword ptr [0x11338f4]
00de9c28 mov ecx dword ptr [0x125880c]
00de9c2e mov edi eax
00de9c30 add esp 4
00de9c33 mov dword ptr [ebp - 0x10] ecx
00de9c36 cmp edi ecx
00de9c38 ja 0xde9c68
00de9c3a cmp ecx 0x10
00de9c3d mov dword ptr [0x1258808] edi
00de9c43 push edi
00de9c44 mov esi 0x12587f8
00de9c49 cmovae esi dword ptr [0x12587f8]
00de9c50 push 0x11cccbc
00de9c55 push esi
00de9c56 call dword ptr [0x11335fc]
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
