# FUN_00deff1f (0xff1f)

- Ticket: T-335
- RVA: `0xff1f` / VA: `0xdeff1f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 15 instructions
- Body SHA256: `2aeec133e692f410fb77eed29f91f556d7510e2668e66bf0b763bba4a54f3896`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xff1f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xff1f.txt`

<!-- procedure-contracts: 0xff1f -->

## Observed static contract
- Direct callees observed: 0xc1c1 (FUN_00dec1c1), 0xc1c1 (FUN_00dec1c1)
- Direct callers observed (15 total): 0xff00 (FUN_00defedf), 0x3e4a7 (FUN_00e1e375), 0x3e50e (FUN_00e1e4bf), 0x3e52c (FUN_00e1e4bf), 0x3e5b1 (FUN_00e1e4bf), 0x3e5d7 (FUN_00e1e4bf), 0x3ef68 (FUN_00e1eeaf), 0x3efa3 (FUN_00e1eeaf)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, push:3, call:2, sub:1, lea:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xdec1c1, 0xdec1c1

## Supported behavioral claims
This body a 15-instruction body over 38 retained bytes with 15 observed direct callers. Mnemonic profile: mov:5, push:3, call:2, sub:1, lea:1, add:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xc1c1 (FUN_00dec1c1), 0xc1c1 (FUN_00dec1c1). Direct callers (sample): 0xff00 (FUN_00defedf), 0x3e4a7 (FUN_00e1e375), 0x3e50e (FUN_00e1e4bf), 0x3e52c (FUN_00e1e4bf), 0x3e5b1 (FUN_00e1e4bf), 0x3e5d7 (FUN_00e1e4bf). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xff1f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00deff1f push ebp
00deff20 mov ebp esp
00deff22 sub esp 0xc
00deff25 push ecx
00deff26 lea ecx [ebp - 0xc]
00deff29 call 0xdec1c1
00deff2e mov eax dword ptr [ebp + 0xc]
00deff31 add dword ptr [ebp - 4] eax
00deff34 mov eax ecx
00deff36 mov ecx dword ptr [ebp + 8]
00deff39 push eax
00deff3a call 0xdec1c1
00deff3f mov eax ecx
00deff41 leave
00deff42 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
