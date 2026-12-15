# FUN_00e52bed (0x72bed)

- Ticket: T-491
- RVA: `0x72bed` / VA: `0xe52bed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 26 instructions
- Body SHA256: `15b4d9a11e7474cf5aae4e505d719c888a4b7814b9858b8c225847f322600ee8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-491-0x72bed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x72bed.txt`

<!-- procedure-contracts: 0x72bed -->

## Observed static contract
- Direct callees observed: 0x6927e (FUN_00e4927e), 0x6926e (FUN_00e4926e), 0x6920f (FUN_00e4920f), 0x69cbd (FUN_00e49cbd), 0x69539 (FUN_00e49539)
- Direct callers observed (1 total): 0x70cac (FUN_00e50c57)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, call:5, push:4, jne:2, test:2, pop:2, jmp:1, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe52c20, 0xe52c20, 0xe4927e, 0xe4926e, 0xe4920f, 0xe52c20, 0xe49cbd, 0xe49539

## Supported behavioral claims
A 26-instruction body over 68 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, call:5, push:4, jne:2, test:2, pop:2, jmp:1, cmp:1, je:1, ret:1. Branch census: {"calls_direct": 5, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x6927e (FUN_00e4927e), 0x6926e (FUN_00e4926e), 0x6920f (FUN_00e4920f), 0x69cbd (FUN_00e49cbd), 0x69539 (FUN_00e49539). Direct callers (sample): 0x70cac (FUN_00e50c57). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x72bed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00e52bed push ebp
00e52bee mov ebp esp
00e52bf0 push esi
00e52bf1 jmp 0xe52c20
00e52bf3 cmp dword ptr [esi + 0x1c] 0x44568ac2
00e52bfa jne 0xe52c20
00e52bfc mov ecx esi
00e52bfe call 0xe4927e
00e52c03 mov ecx esi
00e52c05 call 0xe4926e
00e52c0a push 0
00e52c0c push 3
00e52c0e mov ecx esi
00e52c10 call 0xe4920f
00e52c15 test eax eax
00e52c17 je 0xe52c20
00e52c19 mov ecx eax
00e52c1b call 0xe49cbd
00e52c20 mov ecx dword ptr [ebp + 8]
00e52c23 call 0xe49539
00e52c28 mov esi eax
00e52c2a test esi esi
00e52c2c jne 0xe52bf3
00e52c2e pop esi
00e52c2f pop ebp
00e52c30 ret
```

## Acceptance
The per-RVA result in [acceptance-t491.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t491.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-491` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
