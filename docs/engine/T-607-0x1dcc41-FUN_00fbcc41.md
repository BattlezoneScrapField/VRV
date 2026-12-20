# FUN_00fbcc41 (0x1dcc41)

- Ticket: T-607
- RVA: `0x1dcc41` / VA: `0xfbcc41`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 376 bytes, decoded 376 bytes, 114 instructions
- Body SHA256: `e071c60053fb48e50febb24fcc9734fdad224dfeadcdf298fb6cb1cfdc4f0acb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dcc41.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dcc41.txt`

<!-- procedure-contracts: 0x1dcc41 -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x1e05a2 (FUN_00fc05a2), 0x74575 (memcpy), 0x1d8c57 (FUN_00fb8c57)
- Direct callers observed (5 total): 0x1c3b35 (FUN_00fa3a3b), 0x1c4a00 (FUN_00fa4269), 0x1c51c2 (FUN_00fa4e00), 0x1c521a (FUN_00fa4e00), 0x1cfd99 (FUN_00fafb15)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:35, push:20, lea:8, xor:7, movzx:6, cmp:5, call:5, add:4, pop:4, test:3, sub:2, cmove:2
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0xfbcc8f, 0xfbcc6c, 0x123da00, 0xfbcca1, 0xfbcca5, 0xfbcd9f, 0xfbcd9f, 0xfbcd24

## Supported behavioral claims
A 114-instruction body over 376 retained bytes with 5 observed direct callers. Mnemonic profile: mov:35, push:20, lea:8, xor:7, movzx:6, cmp:5, call:5, add:4, pop:4, test:3, sub:2, cmove:2. Branch census: {"calls_direct": 5, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x1e05a2 (FUN_00fc05a2), 0x74575 (memcpy), 0x1d8c57 (FUN_00fb8c57). Direct callers (sample): 0x1c3b35 (FUN_00fa3a3b), 0x1c4a00 (FUN_00fa4269), 0x1c51c2 (FUN_00fa4e00), 0x1c521a (FUN_00fa4e00), 0x1cfd99 (FUN_00fafb15). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dcc41; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 114 instructions)
```asm
00fbcc41 push ebp
00fbcc42 mov ebp esp
00fbcc44 sub esp 0x5b4
00fbcc4a push ebx
00fbcc4b push esi
00fbcc4c mov esi dword ptr [0x129aa58]
00fbcc52 xor eax eax
00fbcc54 push edi
00fbcc55 mov edi ecx
00fbcc57 xor dl dl
00fbcc59 mov dword ptr [ebp - 4] edi
00fbcc5c lea ebx [eax + 1]
00fbcc5f test esi esi
00fbcc61 jle 0xfbcc8f
00fbcc63 mov edi dword ptr [0x129aa54]
00fbcc69 add edi 0xc
00fbcc6c xor ecx ecx
00fbcc6e movzx eax bl
00fbcc71 cmp dword ptr [edi] 5
00fbcc74 lea edi [edi + 0xf70]
00fbcc7a push 1
00fbcc7c cmove ecx eax
00fbcc7f movzx edx dl
00fbcc82 pop eax
00fbcc83 cmove edx eax
00fbcc86 mov bl cl
00fbcc88 sub esi eax
00fbcc8a jne 0xfbcc6c
00fbcc8c mov edi dword ptr [ebp - 4]
00fbcc8f cmp dword ptr [0x123da00] 0
00fbcc96 jl 0xfbcca1
00fbcc98 cmp dword ptr [0x12a219c] 5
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
