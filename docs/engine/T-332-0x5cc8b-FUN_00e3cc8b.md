# FUN_00e3cc8b (0x5cc8b)

- Ticket: T-332
- RVA: `0x5cc8b` / VA: `0xe3cc8b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 37 instructions
- Body SHA256: `6ffd67c5b69e74c6ff8a494e017a020a875cf9e9f107220d2154a0ab6dc2636c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x5cc8b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5cc8b.txt`

<!-- procedure-contracts: 0x5cc8b -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x5bc74 (FUN_00e3bc5a), 0x5cee9 (FUN_00e3cecc)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:7, xor:4, cmp:2, je:2, lea:2, call:2, add:2, pop:2, test:1, inc:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0xe3ccbf, 0x1133614, 0xe3ccd8, 0xe3cca3, 0xe52e4c, 0xe3ccca

## Supported behavioral claims
This body a 37-instruction body over 81 retained bytes with 2 observed direct callers. Mnemonic profile: push:8, mov:7, xor:4, cmp:2, je:2, lea:2, call:2, add:2. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x5bc74 (FUN_00e3bc5a), 0x5cee9 (FUN_00e3cecc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5cc8b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00e3cc8b push ebp
00e3cc8c mov ebp esp
00e3cc8e push ecx
00e3cc8f push ecx
00e3cc90 mov eax dword ptr [0x123c034]
00e3cc95 xor eax ebp
00e3cc97 mov dword ptr [ebp - 4] eax
00e3cc9a push esi
00e3cc9b push edi
00e3cc9c mov dword ptr [ebp - 8] edx
00e3cc9f mov esi ecx
00e3cca1 xor edi edi
00e3cca3 cmp dword ptr [esi] 0
00e3cca6 je 0xe3ccbf
00e3cca8 push 4
00e3ccaa lea eax [ebp - 8]
00e3ccad push eax
00e3ccae lea eax [esi + 4]
00e3ccb1 push eax
00e3ccb2 call dword ptr [0x1133614]
00e3ccb8 add esp 0xc
00e3ccbb test eax eax
00e3ccbd je 0xe3ccd8
00e3ccbf inc edi
00e3ccc0 add esi 0x24
00e3ccc3 cmp edi 8
00e3ccc6 jl 0xe3cca3
00e3ccc8 xor eax eax
00e3ccca mov ecx dword ptr [ebp - 4]
00e3cccd pop edi
00e3ccce xor ecx ebp
00e3ccd0 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
