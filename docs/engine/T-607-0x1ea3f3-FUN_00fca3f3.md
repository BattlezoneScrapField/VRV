# FUN_00fca3f3 (0x1ea3f3)

- Ticket: T-607
- RVA: `0x1ea3f3` / VA: `0xfca3f3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 185 bytes, decoded 185 bytes, 51 instructions
- Body SHA256: `79b8581cef25bf0fcdbbd78cecfb69574c12fe147f5de3c308d3a3ee25b480db`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ea3f3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea3f3.txt`

<!-- procedure-contracts: 0x1ea3f3 -->

## Observed static contract
- Direct callees observed: 0x1df166 (FUN_00fbf166), 0x1e56f2 (FUN_00fc56f2), 0x1bd0ce (FUN_00f9d0ce), 0x1c1cf5 (FUN_00fa1cf5), 0x1de63c (FUN_00fbe63c), 0x7458d (memset), 0x7458d (memset), 0x207695 (FUN_00fe7695)
- Direct callers observed (6 total): 0x1c6d53 (FUN_00fa6d3b), 0x1cdf74 (FUN_00fadf3a), 0x1cf91d (FUN_00faf8e3), 0x1d5b52 (FUN_00fb5b1a), 0x1e9851 (FUN_00fc9847), 0x1ea751 (FUN_00fca6d5)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 1, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:11, call:8, pop:8, xor:2, add:2, cmp:1, je:1, rep movsd:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b5910, 0xfbf166, 0xfca4a8, 0x1247a48, 0x1247a90, 0x1247a4c, 0xfc56f2, 0xf9d0ce

## Supported behavioral claims
A 51-instruction body over 185 retained bytes with 6 observed direct callers. Mnemonic profile: mov:15, push:11, call:8, pop:8, xor:2, add:2, cmp:1, je:1, rep movsd:1, jmp:1, ret:1. Branch census: {"calls_direct": 8, "jumps_conditional": 1, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x1df166 (FUN_00fbf166), 0x1e56f2 (FUN_00fc56f2), 0x1bd0ce (FUN_00f9d0ce), 0x1c1cf5 (FUN_00fa1cf5), 0x1de63c (FUN_00fbe63c), 0x7458d (memset). Direct callers (sample): 0x1c6d53 (FUN_00fa6d3b), 0x1cdf74 (FUN_00fadf3a), 0x1cf91d (FUN_00faf8e3), 0x1d5b52 (FUN_00fb5b1a), 0x1e9851 (FUN_00fc9847), 0x1ea751 (FUN_00fca6d5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea3f3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00fca3f3 push ebx
00fca3f4 push esi
00fca3f5 push edi
00fca3f6 push 0x33c
00fca3fb mov edx 0x11b5910
00fca400 xor ecx ecx
00fca402 call 0xfbf166
00fca407 cmp byte ptr [0x12a229a] 0
00fca40e pop ecx
00fca40f je 0xfca4a8
00fca415 mov eax dword ptr [0x1247a48]
00fca41a mov esi 0x1247a90
00fca41f push 0x10
00fca421 pop ecx
00fca422 mov edi 0x14b82a0
00fca427 mov dword ptr [0x14b8294] eax
00fca42c mov eax dword ptr [0x1247a4c]
00fca431 rep movsd dword ptr es:[edi] dword ptr [esi]
00fca433 mov ecx dword ptr [0x12a21a0]
00fca439 mov byte ptr [0x129a614] 1
00fca440 mov dword ptr [0x14b8298] eax
00fca445 call 0xfc56f2
00fca44a call 0xf9d0ce
00fca44f mov ecx dword ptr [0x129a574]
00fca455 xor ebx ebx
00fca457 mov byte ptr [0x12a229a] bl
00fca45d call 0xfa1cf5
00fca462 mov byte ptr [0x129aa0d] bl
00fca468 call 0xfbe63c
00fca46d push 0x102
00fca472 push ebx
00fca473 push 0xb6745a8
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
