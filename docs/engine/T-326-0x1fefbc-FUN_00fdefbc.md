# FUN_00fdefbc (0x1fefbc)

- Ticket: T-326
- RVA: `0x1fefbc` / VA: `0xfdefbc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 232 bytes, decoded 232 bytes, 63 instructions
- Body SHA256: `3a4ba3be65097f65ea9349fd8d4f82bd81d84be65b1740a2bc5177cef8a39b89`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x1fefbc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fefbc.txt`

<!-- procedure-contracts: 0x1fefbc -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1fd8fa (FUN_00fdd8fa), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x72e9b (FUN_00e52e9b), 0x7458d (memset), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1ff108 (unnamed)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:23, push:13, call:7, add:3, pop:3, cmp:2, and:1, jae:1, ja:1, lea:1, jmp:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1125d97, 0xe539f5, 0xfdd8fa, 0x11b91e4, 0xfdf046, 0x11b919c, 0x1185e58, 0x11b70f0

## Supported behavioral claims
This body a 63-instruction body over 232 retained bytes with 1 observed direct callers. Mnemonic profile: mov:23, push:13, call:7, add:3, pop:3, cmp:2, and:1, jae:1. Branch census: {"calls_direct": 7, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1fd8fa (FUN_00fdd8fa), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x72e9b (FUN_00e52e9b), 0x7458d (memset). Direct callers (sample): 0x1ff108 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fefbc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 63 instructions)
```asm
00fdefbc push 4
00fdefbe mov eax 0x1125d97
00fdefc3 call 0xe539f5
00fdefc8 mov esi ecx
00fdefca mov dword ptr [ebp - 0x10] esi
00fdefcd mov edi dword ptr [ebp + 8]
00fdefd0 push edi
00fdefd1 call 0xfdd8fa
00fdefd6 and dword ptr [ebp - 4] 0
00fdefda mov ecx 0x500
00fdefdf mov eax dword ptr [0x12a23b0]
00fdefe4 mov dword ptr [esi] 0x11b91e4
00fdefea cmp eax ecx
00fdefec jae 0xfdf046
00fdefee push eax
00fdefef mov ebx 0x11b919c
00fdeff4 mov dword ptr [0xb642060] 0x1185e58
00fdeffe mov dword ptr [0xb642058] ebx
00fdf004 mov dword ptr [0xb64205c] 0x1a
00fdf00e mov dword ptr [0xb642064] 1
00fdf018 mov byte ptr [0xb642069] 1
00fdf01f mov eax dword ptr [esi + 0x4a0]
00fdf025 push ecx
00fdf026 add eax 0x28
00fdf029 push eax
00fdf02a push 0x11b70f0
00fdf02f push 0xb642054
00fdf034 call 0x110d6a8
00fdf039 add esp 0x14
00fdf03c mov ecx ebx
00fdf03e push 0x1b
00fdf040 pop edx
```

## Acceptance
The per-RVA result in [acceptance-t326.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t326.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-326` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
