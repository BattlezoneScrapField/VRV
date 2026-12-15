# FUN_00fbaf48 (0x1daf48)

- Ticket: T-337
- RVA: `0x1daf48` / VA: `0xfbaf48`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 11 instructions
- Body SHA256: `9f803a18c01efead3a91ce0a6a0983e25f60aceaf6d0c838e9188c8f9e5e9759`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1daf48.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1daf48.txt`

<!-- procedure-contracts: 0x1daf48 -->

## Observed static contract
- Direct callees observed: 0x1db234 (FUN_00fbb234)
- Direct callers observed (3 total): 0x1dcc05 (FUN_00fbcbef), 0x1de34e (FUN_00fbe322), 0x1de46f (FUN_00fbe434)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:1, cmp:1, ja:1, imul:1, add:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfbaf66, 0xfbb234

## Supported behavioral claims
This body a 11-instruction body over 34 retained bytes with 3 observed direct callers. Mnemonic profile: mov:3, push:1, cmp:1, ja:1, imul:1, add:1, call:1, pop:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1db234 (FUN_00fbb234). Direct callers (sample): 0x1dcc05 (FUN_00fbcbef), 0x1de34e (FUN_00fbe322), 0x1de46f (FUN_00fbe434). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1daf48; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00fbaf48 push ebp
00fbaf49 mov ebp esp
00fbaf4b mov eax dword ptr [ebp + 8]
00fbaf4e mov edx ecx
00fbaf50 cmp eax 0xf
00fbaf53 ja 0xfbaf66
00fbaf55 imul ecx eax 0x3e010
00fbaf5b add ecx dword ptr [edx + 0x1f0]
00fbaf61 call 0xfbb234
00fbaf66 pop ebp
00fbaf67 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
