# FUN_00fba13f (0x1da13f)

- Ticket: T-607
- RVA: `0x1da13f` / VA: `0xfba13f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 330 bytes, decoded 330 bytes, 139 instructions
- Body SHA256: `a77338e97564752d925f1a2691bc29bc3564a6292d735ea7a08197b67a8c223e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1da13f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1da13f.txt`

<!-- procedure-contracts: 0x1da13f -->

## Observed static contract
- Direct callees observed: 0x1d722f (FUN_00fb722f), 0x1d7070 (FUN_00fb7070), 0x1d7791 (FUN_00fb7791), 0x1d7486 (FUN_00fb7486), 0x74575 (memcpy), 0x74575 (memcpy), 0x74575 (memcpy), 0x74575 (memcpy)
- Direct callers observed (1 total): 0x1d9f05 (FUN_00fb9e1e)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 9, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:36, push:31, lea:12, call:9, cmp:9, ja:8, pop:7, add:7, xor:4, test:4, cmove:4, jmp:3
- SSE/FPU mnemonics: none
- Stack memory operands: 40
- Image immediates referenced: 0x123c034, 0xfb722f, 0xfb7070, 0xfb7791, 0xfb7486, 0xfba216, 0xfba216, 0xfba216

## Supported behavioral claims
A 139-instruction body over 330 retained bytes with 1 observed direct caller. Mnemonic profile: mov:36, push:31, lea:12, call:9, cmp:9, ja:8, pop:7, add:7, xor:4, test:4, cmove:4, jmp:3. Branch census: {"calls_direct": 9, "jumps_conditional": 9, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x1d722f (FUN_00fb722f), 0x1d7070 (FUN_00fb7070), 0x1d7791 (FUN_00fb7791), 0x1d7486 (FUN_00fb7486), 0x74575 (memcpy), 0x74575 (memcpy). Direct callers (sample): 0x1d9f05 (FUN_00fb9e1e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1da13f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 139 instructions)
```asm
00fba13f push ebp
00fba140 mov ebp esp
00fba142 sub esp 0x6c
00fba145 mov eax dword ptr [0x123c034]
00fba14a xor eax ebp
00fba14c mov dword ptr [ebp - 4] eax
00fba14f mov eax dword ptr [ebp + 0x10]
00fba152 push ebx
00fba153 push esi
00fba154 mov esi dword ptr [ebp + 8]
00fba157 mov ecx esi
00fba159 push edi
00fba15a mov edi dword ptr [ebp + 0xc]
00fba15d mov dword ptr [ebp - 0x5c] eax
00fba160 mov eax dword ptr [ebp + 0x14]
00fba163 push 0x14
00fba165 pop ebx
00fba166 mov dword ptr [ebp - 0x58] eax
00fba169 lea eax [ebp - 0x60]
00fba16c push eax
00fba16d lea eax [ebp - 0x2c]
00fba170 mov dword ptr [ebp - 0x60] ebx
00fba173 push eax
00fba174 mov dword ptr [ebp - 0x64] ebx
00fba177 mov dword ptr [ebp - 0x68] ebx
00fba17a mov dword ptr [ebp - 0x6c] ebx
00fba17d call 0xfb722f
00fba182 mov ecx dword ptr [ebp - 0x60]
00fba185 test al al
00fba187 lea eax [ebp - 0x64]
00fba18a cmove ecx ebx
00fba18d push eax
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
