# FUN_00fb89bc (0x1d89bc)

- Ticket: T-607
- RVA: `0x1d89bc` / VA: `0xfb89bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 21 instructions
- Body SHA256: `9c885f8fea3ee68a61390eaf6db2bd50490ba3d419f0b4682402582ab7bed9da`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d89bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d89bc.txt`

<!-- procedure-contracts: 0x1d89bc -->

## Observed static contract
- Direct callees observed: 0x72ea4 (free), 0x72ea4 (free)
- Direct callers observed (1 total): 0x1d8acf (FUN_00fb8ac4)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:5, push:3, test:3, pop:3, je:2, call:2, cmovne:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb89e2, 0xe52ea4, 0xfb89fa, 0xe52ea4

## Supported behavioral claims
A 21-instruction body over 63 retained bytes with 1 observed direct caller. Mnemonic profile: mov:5, push:3, test:3, pop:3, je:2, call:2, cmovne:1, and:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x72ea4 (free), 0x72ea4 (free). Direct callers (sample): 0x1d8acf (FUN_00fb8ac4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d89bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00fb89bc push esi
00fb89bd mov esi dword ptr [0x129aa24]
00fb89c3 test esi esi
00fb89c5 je 0xfb89e2
00fb89c7 push esi
00fb89c8 call 0xe52ea4
00fb89cd mov eax dword ptr [0x129aa24]
00fb89d2 test esi esi
00fb89d4 pop ecx
00fb89d5 mov ecx 0x8123
00fb89da cmovne eax ecx
00fb89dd mov dword ptr [0x129aa24] eax
00fb89e2 mov eax dword ptr [0x129aa54]
00fb89e7 pop esi
00fb89e8 test eax eax
00fb89ea je 0xfb89fa
00fb89ec push eax
00fb89ed call 0xe52ea4
00fb89f2 and dword ptr [0x129aa54] 0
00fb89f9 pop ecx
00fb89fa ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
