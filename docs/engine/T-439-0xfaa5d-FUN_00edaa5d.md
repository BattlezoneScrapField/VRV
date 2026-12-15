# FUN_00edaa5d (0xfaa5d)

- Ticket: T-439
- RVA: `0xfaa5d` / VA: `0xedaa5d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 19 instructions
- Body SHA256: `cd803d2db39f8f97e16b17a763163f3c7988bcb06803beafd49d80224f96ad61`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-439-0xfaa5d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfaa5d.txt`

<!-- procedure-contracts: 0xfaa5d -->

## Observed static contract
- Direct callees observed: 0x2664c0 (FUN_010464c0), 0x25e3bb (FUN_0103e3bb), 0x268413 (FUN_01048413), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0x118af4 (FUN_00ef8a0c)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, call:4, push:3, pop:3, xor:1, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x10464c0, 0x103e3bb, 0x1048413, 0xedaa91, 0xe52e8d

## Supported behavioral claims
This body a 19-instruction body over 60 retained bytes with 1 observed direct callers. Mnemonic profile: mov:5, call:4, push:3, pop:3, xor:1, test:1, je:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x2664c0 (FUN_010464c0), 0x25e3bb (FUN_0103e3bb), 0x268413 (FUN_01048413), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x118af4 (FUN_00ef8a0c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfaa5d; no runtime behavior is claimed.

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
00edaa5d push esi
00edaa5e call 0x10464c0
00edaa63 xor esi esi
00edaa65 mov dword ptr [0x65ee444] esi
00edaa6b mov dword ptr [0x65ee49c] esi
00edaa71 call 0x103e3bb
00edaa76 call 0x1048413
00edaa7b mov eax dword ptr [0x126aed8]
00edaa80 test eax eax
00edaa82 je 0xedaa91
00edaa84 push 0x40
00edaa86 push eax
00edaa87 mov dword ptr [eax + 0x10] esi
00edaa8a call 0xe52e8d
00edaa8f pop ecx
00edaa90 pop ecx
00edaa91 mov dword ptr [0x126aed8] esi
00edaa97 pop esi
00edaa98 ret
```

## Acceptance
The per-RVA result in [acceptance-t439.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t439.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-439` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
