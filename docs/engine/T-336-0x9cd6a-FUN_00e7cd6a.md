# FUN_00e7cd6a (0x9cd6a)

- Ticket: T-336
- RVA: `0x9cd6a` / VA: `0xe7cd6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 13 instructions
- Body SHA256: `bd1f063910a9d041998d4c3ccc4d5f429bf811608fc141966e8951265189c24a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x9cd6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9cd6a.txt`

<!-- procedure-contracts: 0x9cd6a -->

## Observed static contract
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (3 total): 0xa6cf (unnamed), 0x9d267 (FUN_00e7d13d), 0x338199 (FUN_0111816b)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, lea:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe5458d

## Supported behavioral claims
This body a 13-instruction body over 33 retained bytes with 3 observed direct callers. Mnemonic profile: push:4, mov:4, lea:1, call:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset). Direct callers (sample): 0xa6cf (unnamed), 0x9d267 (FUN_00e7d13d), 0x338199 (FUN_0111816b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9cd6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00e7cd6a push esi
00e7cd6b mov esi ecx
00e7cd6d push 0x400
00e7cd72 push 0
00e7cd74 lea eax [esi + 0x68]
00e7cd77 mov byte ptr [esi + 0x17] 0
00e7cd7b push eax
00e7cd7c call 0xe5458d
00e7cd81 add esp 0xc
00e7cd84 mov byte ptr [esi] 0
00e7cd87 mov eax esi
00e7cd89 pop esi
00e7cd8a ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
