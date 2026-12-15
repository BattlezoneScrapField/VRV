# FUN_00deed64 (0xed64)

- Ticket: T-335
- RVA: `0xed64` / VA: `0xdeed64`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 22 instructions
- Body SHA256: `0502c551ef452a5d46b5e0c767c9e9ac56d60748a98f78f60717c1fe667c9ac3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xed64.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xed64.txt`

<!-- procedure-contracts: 0xed64 -->

## Observed static contract
- Direct callees observed: 0xf086 (FUN_00def086)
- Direct callers observed (3 total): 0xc026d (FUN_00ea01ff), 0xc0423 (FUN_00ea03b9), 0xc04df (FUN_00ea0467)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:6, pop:2, xor:1, lea:1, call:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1189acc, 0xdef086

## Supported behavioral claims
This body a 22-instruction body over 45 retained bytes with 3 observed direct callers. Mnemonic profile: mov:9, push:6, pop:2, xor:1, lea:1, call:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xf086 (FUN_00def086). Direct callers (sample): 0xc026d (FUN_00ea01ff), 0xc0423 (FUN_00ea03b9), 0xc04df (FUN_00ea0467). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xed64; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00deed64 push ebp
00deed65 mov ebp esp
00deed67 push ecx
00deed68 push esi
00deed69 push edi
00deed6a mov edi ecx
00deed6c xor eax eax
00deed6e push eax
00deed6f mov dword ptr [ebp - 4] edi
00deed72 push eax
00deed73 lea esi [edi + 8]
00deed76 mov dword ptr [edi] 0x1189acc
00deed7c mov dword ptr [ebp - 4] esi
00deed7f mov dword ptr [esi] eax
00deed81 mov dword ptr [esi + 4] eax
00deed84 call 0xdef086
00deed89 mov dword ptr [esi] eax
00deed8b mov eax edi
00deed8d pop edi
00deed8e pop esi
00deed8f leave
00deed90 ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
