# ~ExternalContextBase (0xce4c2)

- Ticket: T-338
- RVA: `0xce4c2` / VA: `0xeae4c2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `eaf41bf9b63ee105163ba76b6f5fadf6d30d587493cc2ec06a94f91b7d7ae683`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xce4c2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xce4c2.txt`

<!-- procedure-contracts: 0xce4c2 -->

## Observed static contract
- Direct callees observed: 0xce40f (FUN_00eae40f), 0xa18e9 (FUN_00e818e9)
- Direct callers observed (1 total): 0xfc4c (FUN_00defc46)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e742, 0x123c034, 0x118bf18, 0xeae40f, 0xe818e9

## Supported behavioral claims
This body a 23-instruction body over 69 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xce40f (FUN_00eae40f), 0xa18e9 (FUN_00e818e9). Direct callers (sample): 0xfc4c (FUN_00defc46). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xce4c2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00eae4c2 push ebp
00eae4c3 mov ebp esp
00eae4c5 push -1
00eae4c7 push 0x111e742
00eae4cc mov eax dword ptr fs:[0]
00eae4d2 push eax
00eae4d3 push esi
00eae4d4 mov eax dword ptr [0x123c034]
00eae4d9 xor eax ebp
00eae4db push eax
00eae4dc lea eax [ebp - 0xc]
00eae4df mov dword ptr fs:[0] eax
00eae4e5 mov esi ecx
00eae4e7 mov dword ptr [esi] 0x118bf18
00eae4ed call 0xeae40f
00eae4f2 mov ecx esi
00eae4f4 call 0xe818e9
00eae4f9 mov ecx dword ptr [ebp - 0xc]
00eae4fc mov dword ptr fs:[0] ecx
00eae503 pop ecx
00eae504 pop esi
00eae505 leave
00eae506 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
