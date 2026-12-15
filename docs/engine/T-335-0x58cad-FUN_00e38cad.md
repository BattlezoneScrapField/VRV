# FUN_00e38cad (0x58cad)

- Ticket: T-335
- RVA: `0x58cad` / VA: `0xe38cad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 16 instructions
- Body SHA256: `66382ac9fd7db51b945bbb4ecb93c5d9bada409aafa0596983314d1a6b9f1917`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x58cad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x58cad.txt`

<!-- procedure-contracts: 0x58cad -->

## Observed static contract
- Direct callees observed: 0x121d8 (FUN_00df21d8), 0x58cd4 (FUN_00e38cd4)
- Direct callers observed (17 total): 0x59919 (FUN_00e398f4), 0x6571a (FUN_00e456dc), 0x313a9e (unnamed), 0x313b03 (unnamed), 0x3161cb (FUN_010f6166), 0x3162da (FUN_010f625d), 0x3162ed (FUN_010f625d), 0x316419 (FUN_010f63b8)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, call:3, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11338f4, 0xdf21d8, 0xe38cd4

## Supported behavioral claims
This body a 16-instruction body over 39 retained bytes with 17 observed direct callers. Mnemonic profile: push:5, mov:4, call:3, pop:3, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x121d8 (FUN_00df21d8), 0x58cd4 (FUN_00e38cd4). Direct callers (sample): 0x59919 (FUN_00e398f4), 0x6571a (FUN_00e456dc), 0x313a9e (unnamed), 0x313b03 (unnamed), 0x3161cb (FUN_010f6166), 0x3162da (FUN_010f625d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x58cad; no runtime behavior is claimed.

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
00e38cad push ebp
00e38cae mov ebp esp
00e38cb0 push esi
00e38cb1 push dword ptr [ebp + 8]
00e38cb4 mov esi ecx
00e38cb6 call dword ptr [0x11338f4]
00e38cbc pop ecx
00e38cbd push eax
00e38cbe push dword ptr [ebp + 8]
00e38cc1 mov ecx esi
00e38cc3 call 0xdf21d8
00e38cc8 mov ecx esi
00e38cca call 0xe38cd4
00e38ccf pop esi
00e38cd0 pop ebp
00e38cd1 ret 4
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
