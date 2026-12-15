# FUN_00defd7a (0xfd7a)

- Ticket: T-338
- RVA: `0xfd7a` / VA: `0xdefd7a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `8908ba51bfd8183f109df5bbe788a3c642c43f524fc6812f51028571498f6a7f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xfd7a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfd7a.txt`

<!-- procedure-contracts: 0xfd7a -->

## Observed static contract
- Direct callees observed: 0xcf989 (FUN_00eaf989), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeaf989, 0xdefdab, 0xdefd9e, 0x110c88b, 0xdefdab, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xcf989 (FUN_00eaf989), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfd7a; no runtime behavior is claimed.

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
00defd7a push ebp
00defd7b mov ebp esp
00defd7d push esi
00defd7e mov esi ecx
00defd80 call 0xeaf989
00defd85 test byte ptr [ebp + 8] 1
00defd89 je 0xdefdab
00defd8b test byte ptr [ebp + 8] 4
00defd8f jne 0xdefd9e
00defd91 push esi
00defd92 mov ecx 0x14b3220
00defd97 call 0x110c88b
00defd9c jmp 0xdefdab
00defd9e push 0x158
00defda3 push esi
00defda4 call 0xdeabb0
00defda9 pop ecx
00defdaa pop ecx
00defdab mov eax esi
00defdad pop esi
00defdae pop ebp
00defdaf ret 4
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
