# FUN_00eea7ab (0x10a7ab)

- Ticket: T-310
- RVA: `0x10a7ab` / VA: `0xeea7ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 386 bytes, decoded 386 bytes, 116 instructions
- Body SHA256: `29b258566569a7ffaa7de2b7c91b9741945ccd328f8a7c95ab05a7328ff93ffb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-310-0x10a7ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10a7ab.txt`

<!-- procedure-contracts: 0x10a7ab -->

## Observed static contract
- Direct callees observed: 0x3334d4 (FUN_011134d4), 0x333594 (FUN_01113594), 0x3334d4 (FUN_011134d4), 0x3335c8 (FUN_011135c8), 0x33348d (FUN_0111348d), 0x3335c8 (FUN_011135c8), 0x33348d (FUN_0111348d), 0x3334d4 (FUN_011134d4)
- Direct callers observed (1 total): 0x10ac17 (unnamed)
- Branch census: `{"calls_direct": 23, "returns": 1}`
- Mnemonic profile: push:54, call:23, mov:18, add:8, xor:5, pop:4, xorps:2, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeea4a7, 0xeea643, 0xeea39e, 0x1195928, 0xee9e56, 0xee98ef, 0x11134d4, 0x1195938

## Supported behavioral claims
This body a 116-instruction body over 386 retained bytes with 1 observed direct callers. Mnemonic profile: push:54, call:23, mov:18, add:8, xor:5, pop:4, xorps:2, inc:1. Branch census: {"calls_direct": 23, "returns": 1}. Resolved callees (sample): 0x3334d4 (FUN_011134d4), 0x333594 (FUN_01113594), 0x3334d4 (FUN_011134d4), 0x3335c8 (FUN_011135c8), 0x33348d (FUN_0111348d), 0x3335c8 (FUN_011135c8). Direct callers (sample): 0x10ac17 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10a7ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 116 instructions)
```asm
00eea7ab push ebx
00eea7ac push esi
00eea7ad push edi
00eea7ae xor edi edi
00eea7b0 mov dword ptr [0x126b49c] 0xeea4a7
00eea7ba push edi
00eea7bb mov esi 0xeea643
00eea7c0 mov dword ptr [0x126b498] 0xeea39e
00eea7ca push esi
00eea7cb mov ebx 0x1195928
00eea7d0 mov dword ptr [0x126b494] 0xee9e56
00eea7da push ebx
00eea7db mov dword ptr [0x126b490] 0xee98ef
00eea7e5 call 0x11134d4
00eea7ea add esp 0xc
00eea7ed push edi
00eea7ee push 0x1195938
00eea7f3 call 0x1113594
00eea7f8 push edi
00eea7f9 push esi
00eea7fa push 0x119594c
00eea7ff call 0x11134d4
00eea804 add esp 0x14
00eea807 inc edi
00eea808 mov esi 0x1195960
00eea80d push 0x1247ba8
00eea812 push edi
00eea813 push 0x10
00eea815 push esi
00eea816 call 0x11135c8
00eea81b push 0x78
00eea81d mov edx edi
```

## Acceptance
The per-RVA result in [acceptance-t310.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t310.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-310` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
