# FUN_00eac32e (0xcc32e)

- Ticket: T-650
- RVA: `0xcc32e` / VA: `0xeac32e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 13 instructions
- Body SHA256: `f17bdb32bc0ffc0299f0611eafb3b7574c3518b20887c2968469f25d6d32f3f2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-650-0xcc32e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcc32e.txt`

<!-- procedure-contracts: 0xcc32e -->

## Observed static contract
- Direct callees observed: 0x237e44 (FUN_01017e44)
- Direct callers observed (1 total): 0xcc3ce (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1017e44, 0x118b640

## Supported behavioral claims
A 13-instruction body over 31 retained bytes with 1 observed direct caller. Mnemonic profile: mov:5, push:4, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x237e44 (FUN_01017e44). Direct callers (sample): 0xcc3ce (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcc32e; no runtime behavior is claimed.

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
00eac32e push ebp
00eac32f mov ebp esp
00eac331 push ecx
00eac332 push esi
00eac333 push dword ptr [ebp + 8]
00eac336 mov esi ecx
00eac338 mov dword ptr [ebp - 4] esi
00eac33b call 0x1017e44
00eac340 mov dword ptr [esi] 0x118b640
00eac346 mov eax esi
00eac348 pop esi
00eac349 leave
00eac34a ret 4
```

## Acceptance
The per-RVA result in [acceptance-t650.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t650.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-650` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
