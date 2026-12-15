# FUN_00ea4b2f (0xc4b2f)

- Ticket: T-558
- RVA: `0xc4b2f` / VA: `0xea4b2f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 20 instructions
- Body SHA256: `da6d485990e2899f391bff1970a6911838ed8ddeb7b0a8f6495c1e5c0a46d751`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-558-0xc4b2f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc4b2f.txt`

<!-- procedure-contracts: 0xc4b2f -->

## Observed static contract
- Direct callees observed: 0xe100b (FUN_00ec100b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x118a0d8, 0xec100b

## Supported behavioral claims
A 20-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0xe100b (FUN_00ec100b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc4b2f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00ea4b2f push ebp
00ea4b30 mov ebp esp
00ea4b32 push esi
00ea4b33 mov esi dword ptr [ebp + 8]
00ea4b36 push edi
00ea4b37 mov edi ecx
00ea4b39 mov ecx esi
00ea4b3b push 0x118a0d8
00ea4b40 mov edx dword ptr [esi]
00ea4b42 push 4
00ea4b44 lea eax [edi + 0x60]
00ea4b47 push eax
00ea4b48 call dword ptr [edx + 0x30]
00ea4b4b push esi
00ea4b4c mov ecx edi
00ea4b4e call 0xec100b
00ea4b53 pop edi
00ea4b54 pop esi
00ea4b55 pop ebp
00ea4b56 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t558.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t558.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-558` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
