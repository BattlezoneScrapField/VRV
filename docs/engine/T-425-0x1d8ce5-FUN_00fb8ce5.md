# FUN_00fb8ce5 (0x1d8ce5)

- Ticket: T-425
- RVA: `0x1d8ce5` / VA: `0xfb8ce5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 12 instructions
- Body SHA256: `ef26d731c39bda45d8e8c03cd87a21e6df68b6588152483b00c047ce5ee43a40`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-425-0x1d8ce5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d8ce5.txt`

<!-- procedure-contracts: 0x1d8ce5 -->

## Observed static contract
- Direct callees observed: 0x72e5d (FUN_00e52e5d)
- Direct callers observed (1 total): 0xfc659 (FUN_00edc636)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:3, mov:3, cmp:1, jne:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfb8d02, 0xe52e5d

## Supported behavioral claims
This body a 12-instruction body over 31 retained bytes with 1 observed direct callers. Mnemonic profile: push:3, mov:3, cmp:1, jne:1, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e5d (FUN_00e52e5d). Direct callers (sample): 0xfc659 (FUN_00edc636). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d8ce5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00fb8ce5 push ebp
00fb8ce6 mov ebp esp
00fb8ce8 push ecx
00fb8ce9 cmp dword ptr [0x129b08c] 0
00fb8cf0 jne 0xfb8d02
00fb8cf2 push 1
00fb8cf4 call 0xe52e5d
00fb8cf9 pop ecx
00fb8cfa mov dword ptr [ebp - 4] eax
00fb8cfd mov dword ptr [0x129b08c] eax
00fb8d02 leave
00fb8d03 ret
```

## Acceptance
The per-RVA result in [acceptance-t425.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t425.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-425` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
