# FUN_00ecb9aa (0xeb9aa)

- Ticket: T-338
- RVA: `0xeb9aa` / VA: `0xecb9aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 13 instructions
- Body SHA256: `3362eedf96feca465389490cb0836612eedff739af9c0c8608f079c9f21c33a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xeb9aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb9aa.txt`

<!-- procedure-contracts: 0xeb9aa -->

## Observed static contract
- Direct callees observed: 0xe6ab8 (FUN_00ec6ab8)
- Direct callers observed (1 total): 0xeba08 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:3, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec6ab8, 0x119013c

## Supported behavioral claims
This body a 13-instruction body over 33 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:3, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6ab8 (FUN_00ec6ab8). Direct callers (sample): 0xeba08 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb9aa; no runtime behavior is claimed.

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
00ecb9aa push ebp
00ecb9ab mov ebp esp
00ecb9ad push ecx
00ecb9ae push esi
00ecb9af mov esi ecx
00ecb9b1 mov dword ptr [ebp - 4] esi
00ecb9b4 call 0xec6ab8
00ecb9b9 mov dword ptr [esi] 0x119013c
00ecb9bf mov eax esi
00ecb9c1 mov byte ptr [esi + 0x158] 0
00ecb9c8 pop esi
00ecb9c9 leave
00ecb9ca ret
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
