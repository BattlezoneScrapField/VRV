# FUN_00e1e4bf (0x3e4bf)

- Ticket: T-299
- RVA: `0x3e4bf` / VA: `0xe1e4bf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 304 bytes, decoded 304 bytes, 116 instructions
- Body SHA256: `07cfd64f88d329b5e2f2564ff73ba257429b6c19ff5140d872defa760b881cca`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-299-0x3e4bf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3e4bf.txt`

<!-- procedure-contracts: 0x3e4bf -->

## Observed static contract
- Direct callees observed: 0x3e64e (FUN_00e1e64e), 0xff1f (FUN_00deff1f), 0xff1f (FUN_00deff1f), 0x3e5ef (FUN_00e1e5ef), 0xc1c1 (FUN_00dec1c1), 0xc1c1 (FUN_00dec1c1), 0xff1f (FUN_00deff1f), 0x3ee1a (FUN_00e1ee1a)
- Direct callers observed (2 total): 0x25601d (FUN_01035db7), 0x25615c (FUN_01035db7)
- Branch census: `{"calls_direct": 10, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:56, push:15, call:10, lea:9, sub:8, xor:5, add:3, pop:3, shr:1, cmp:1, ja:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 31
- Image immediates referenced: 0x123c034, 0xe1e54a, 0xe1e64e, 0xdeff1f, 0xdeff1f, 0xe1e5b9, 0xe1e5ef, 0xdec1c1

## Supported behavioral claims
This body a 116-instruction body over 304 retained bytes with 2 observed direct callers. Mnemonic profile: mov:56, push:15, call:10, lea:9, sub:8, xor:5, add:3, pop:3. Branch census: {"calls_direct": 10, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x3e64e (FUN_00e1e64e), 0xff1f (FUN_00deff1f), 0xff1f (FUN_00deff1f), 0x3e5ef (FUN_00e1e5ef), 0xc1c1 (FUN_00dec1c1), 0xc1c1 (FUN_00dec1c1). Direct callers (sample): 0x25601d (FUN_01035db7), 0x25615c (FUN_01035db7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3e4bf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 116 instructions)
```asm
00e1e4bf push ebp
00e1e4c0 mov ebp esp
00e1e4c2 sub esp 0x30
00e1e4c5 mov eax dword ptr [0x123c034]
00e1e4ca xor eax ebp
00e1e4cc mov dword ptr [ebp - 4] eax
00e1e4cf mov eax dword ptr [ebp + 8]
00e1e4d2 push ebx
00e1e4d3 mov ebx dword ptr [ebp + 0x14]
00e1e4d6 push esi
00e1e4d7 push edi
00e1e4d8 push dword ptr [ebp + 0x18]
00e1e4db mov edi ecx
00e1e4dd mov dword ptr [ebp - 0x24] eax
00e1e4e0 mov eax dword ptr [edi + 0x10]
00e1e4e3 sub ebx dword ptr [edi + 0xc]
00e1e4e6 shr eax 1
00e1e4e8 cmp ebx eax
00e1e4ea ja 0xe1e54a
00e1e4ec call 0xe1e64e
00e1e4f1 mov eax dword ptr [edi + 0xc]
00e1e4f4 sub esp 0xc
00e1e4f7 mov dword ptr [ebp - 0x18] eax
00e1e4fa mov ecx esp
00e1e4fc mov eax dword ptr [edi]
00e1e4fe xor esi esi
00e1e500 mov dword ptr [ebp - 0x20] eax
00e1e503 lea eax [ebx + 1]
00e1e506 push eax
00e1e507 push ecx
00e1e508 lea ecx [ebp - 0x20]
00e1e50b mov dword ptr [ebp - 0x1c] esi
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
