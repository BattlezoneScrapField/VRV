# FUN_00deb19f (0xb19f)

- Ticket: T-489
- RVA: `0xb19f` / VA: `0xdeb19f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 34 instructions
- Body SHA256: `c4a646d489b390f274e7dc226be79eb8b86c85485cab80624eb1a4ab06b19e19`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-489-0xb19f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb19f.txt`

<!-- procedure-contracts: 0xb19f -->

## Observed static contract
- Direct callees observed: 0xb11e (FUN_00deb11e)
- Direct callers observed (15 total): 0x1875e (FUN_00df8738), 0x33795 (FUN_00e13716), 0x33879 (FUN_00e1382f), 0x39c7e (FUN_00e19c44), 0x65deb (FUN_00e45db6), 0x67cee (FUN_00e47cd8), 0x6864c (FUN_00e48610), 0x6865d (FUN_00e48610)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:9, pop:4, cmp:2, call:2, ja:1, jb:1, lea:1, add:1, xor:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xdeb1d9, 0xdeb1b9, 0x11335fc, 0xdeb1e9, 0xdeb11e

## Supported behavioral claims
A 34-instruction body over 79 retained bytes with 15 observed direct callers. Mnemonic profile: push:10, mov:9, pop:4, cmp:2, call:2, ja:1, jb:1, lea:1, add:1, xor:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb11e (FUN_00deb11e). Direct callers (sample): 0x1875e (FUN_00df8738), 0x33795 (FUN_00e13716), 0x33879 (FUN_00e1382f), 0x39c7e (FUN_00e19c44), 0x65deb (FUN_00e45db6), 0x67cee (FUN_00e47cd8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb19f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00deb19f push ebp
00deb1a0 mov ebp esp
00deb1a2 mov eax dword ptr [ebp + 0xc]
00deb1a5 push edi
00deb1a6 mov edi ecx
00deb1a8 cmp eax dword ptr [edi + 0x14]
00deb1ab ja 0xdeb1d9
00deb1ad cmp dword ptr [edi + 0x14] 8
00deb1b1 push ebx
00deb1b2 push esi
00deb1b3 mov ebx edi
00deb1b5 jb 0xdeb1b9
00deb1b7 mov ebx dword ptr [edi]
00deb1b9 lea esi [eax + eax]
00deb1bc mov dword ptr [edi + 0x10] eax
00deb1bf push esi
00deb1c0 push dword ptr [ebp + 8]
00deb1c3 push ebx
00deb1c4 call dword ptr [0x11335fc]
00deb1ca add esp 0xc
00deb1cd xor eax eax
00deb1cf mov word ptr [esi + ebx] ax
00deb1d3 mov eax edi
00deb1d5 pop esi
00deb1d6 pop ebx
00deb1d7 jmp 0xdeb1e9
00deb1d9 push dword ptr [ebp + 8]
00deb1dc mov byte ptr [ebp + 0xc] 0
00deb1e0 push dword ptr [ebp + 0xc]
00deb1e3 push eax
00deb1e4 call 0xdeb11e
00deb1e9 pop edi
```

## Acceptance
The per-RVA result in [acceptance-t489.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t489.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-489` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
