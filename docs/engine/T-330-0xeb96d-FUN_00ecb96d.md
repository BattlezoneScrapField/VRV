# FUN_00ecb96d (0xeb96d)

- Ticket: T-330
- RVA: `0xeb96d` / VA: `0xecb96d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 17 instructions
- Body SHA256: `d653859a61c8a48c626cd3b9bbcf3fd35a9a17b9e265ab2e4fe19f33e81d4cec`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xeb96d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb96d.txt`

<!-- procedure-contracts: 0xeb96d -->

## Observed static contract
- Direct callees observed: 0xe6bc0 (FUN_00ec6bc0)
- Direct callers observed (2 total): 0xeba9f (unnamed), 0xebb11 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:5, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xec6bc0, 0x119013c

## Supported behavioral claims
This body a 17-instruction body over 61 retained bytes with 2 observed direct callers. Mnemonic profile: mov:8, push:5, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6bc0 (FUN_00ec6bc0). Direct callers (sample): 0xeba9f (unnamed), 0xebb11 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb96d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00ecb96d push ebp
00ecb96e mov ebp esp
00ecb970 push ecx
00ecb971 push esi
00ecb972 push dword ptr [ebp + 0xc]
00ecb975 mov esi ecx
00ecb977 push dword ptr [ebp + 8]
00ecb97a mov dword ptr [ebp - 4] esi
00ecb97d call 0xec6bc0
00ecb982 mov dword ptr [esi] 0x119013c
00ecb988 mov eax esi
00ecb98a mov byte ptr [esi + 0x158] 0
00ecb991 mov dword ptr [esi + 0x11c] 1
00ecb99b mov dword ptr [esi + 0x12c] 5
00ecb9a5 pop esi
00ecb9a6 leave
00ecb9a7 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
