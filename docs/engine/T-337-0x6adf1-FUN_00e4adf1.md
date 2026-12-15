# FUN_00e4adf1 (0x6adf1)

- Ticket: T-337
- RVA: `0x6adf1` / VA: `0xe4adf1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 49 bytes, decoded 49 bytes, 19 instructions
- Body SHA256: `eb89c5eb3aa2f92ca46cbf3f657dcdc594072d1708f8164787f655c9ea8cebf3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x6adf1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6adf1.txt`

<!-- procedure-contracts: 0x6adf1 -->

## Observed static contract
- Direct callees observed: 0x642e5 (FUN_00e442e5)
- Direct callers observed (1 total): 0x6ac3d (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xe442e5, 0x1135c4c

## Supported behavioral claims
This body a 19-instruction body over 49 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x642e5 (FUN_00e442e5). Direct callers (sample): 0x6ac3d (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6adf1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00e4adf1 push ebp
00e4adf2 mov ebp esp
00e4adf4 push ecx
00e4adf5 push esi
00e4adf6 push dword ptr [ebp + 0x10]
00e4adf9 mov esi ecx
00e4adfb push dword ptr [ebp + 0xc]
00e4adfe mov dword ptr [ebp - 4] esi
00e4ae01 push dword ptr [ebp + 8]
00e4ae04 call 0xe442e5
00e4ae09 mov eax dword ptr [ebp + 0x14]
00e4ae0c mov dword ptr [esi + 0x30] eax
00e4ae0f mov eax dword ptr [ebp + 0x18]
00e4ae12 mov dword ptr [esi + 0x34] eax
00e4ae15 mov eax esi
00e4ae17 mov dword ptr [esi] 0x1135c4c
00e4ae1d pop esi
00e4ae1e leave
00e4ae1f ret 0x14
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
