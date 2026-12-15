# FUN_00f7b5df (0x19b5df)

- Ticket: T-523
- RVA: `0x19b5df` / VA: `0xf7b5df`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 45 instructions
- Body SHA256: `f722da7c9a7dd661a147e32739800daff23b1fe59cd89c25913a39bbc81f918f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-523-0x19b5df.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19b5df.txt`

<!-- procedure-contracts: 0x19b5df -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xda0f8 (FUN_00eba044)
- Branch census: `{"calls_indirect": 7, "returns": 1}`
- Mnemonic profile: push:22, mov:14, call:7, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11a95ec, 0x11a95f4, 0x11a95fc, 0x11a9604, 0x11a960c, 0x11a40c0, 0x11a9618

## Supported behavioral claims
A 45-instruction body over 136 retained bytes with 1 observed direct caller. Mnemonic profile: push:22, mov:14, call:7, pop:1, ret:1. Branch census: {"calls_indirect": 7, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xda0f8 (FUN_00eba044). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19b5df; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00f7b5df push esi
00f7b5e0 mov esi ecx
00f7b5e2 push 0x11a95ec
00f7b5e7 push 4
00f7b5e9 push 0x126ed68
00f7b5ee mov eax dword ptr [esi]
00f7b5f0 call dword ptr [eax + 0x30]
00f7b5f3 mov eax dword ptr [esi]
00f7b5f5 mov ecx esi
00f7b5f7 push 0x11a95f4
00f7b5fc push 4
00f7b5fe push 0x126ed64
00f7b603 call dword ptr [eax + 0x38]
00f7b606 mov eax dword ptr [esi]
00f7b608 mov ecx esi
00f7b60a push 0x11a95fc
00f7b60f push 4
00f7b611 push 0x126ed60
00f7b616 call dword ptr [eax + 0x38]
00f7b619 mov eax dword ptr [esi]
00f7b61b mov ecx esi
00f7b61d push 0x11a9604
00f7b622 push 4
00f7b624 push 0x126ed5c
00f7b629 call dword ptr [eax + 0x38]
00f7b62c mov eax dword ptr [esi]
00f7b62e mov ecx esi
00f7b630 push 0x11a960c
00f7b635 push 1
00f7b637 push 0x126e1ca
00f7b63c call dword ptr [eax + 0x4c]
00f7b63f mov eax dword ptr [esi]
```

## Acceptance
The per-RVA result in [acceptance-t523.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t523.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-523` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
