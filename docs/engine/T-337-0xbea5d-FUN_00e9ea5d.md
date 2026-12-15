# FUN_00e9ea5d (0xbea5d)

- Ticket: T-337
- RVA: `0xbea5d` / VA: `0xe9ea5d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 16 instructions
- Body SHA256: `879affefc04c6aea23ddafd3ef407095d302f6c77f31ee187c44f245b181383a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xbea5d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbea5d.txt`

<!-- procedure-contracts: 0xbea5d -->

## Observed static contract
- Direct callees observed: 0x160b6b (FUN_00f40b6b), 0xbde0a (FUN_00e9de0a)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:4, mov:3, call:2, jne:2, pop:2, test:1, cmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf40b6b, 0xe9ea8a, 0xe9ea8a, 0xe9de0a

## Supported behavioral claims
This body a 16-instruction body over 50 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:3, call:2, jne:2, pop:2, test:1, cmp:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x160b6b (FUN_00f40b6b), 0xbde0a (FUN_00e9de0a). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbea5d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e9ea5d push ebp
00e9ea5e mov ebp esp
00e9ea60 push esi
00e9ea61 push dword ptr [ebp + 8]
00e9ea64 mov esi ecx
00e9ea66 call 0xf40b6b
00e9ea6b test dword ptr [esi + 0x2e8] 0x400
00e9ea75 jne 0xe9ea8a
00e9ea77 cmp dword ptr [esi + 0x590] 2
00e9ea7e jne 0xe9ea8a
00e9ea80 push dword ptr [ebp + 8]
00e9ea83 mov ecx esi
00e9ea85 call 0xe9de0a
00e9ea8a pop esi
00e9ea8b pop ebp
00e9ea8c ret 4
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
