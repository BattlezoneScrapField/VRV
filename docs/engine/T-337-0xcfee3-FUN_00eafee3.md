# FUN_00eafee3 (0xcfee3)

- Ticket: T-337
- RVA: `0xcfee3` / VA: `0xeafee3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `fa0e58fd8582390e5dad8c3c8a67999e690377924623513d59eb28c2ae1ef558`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xcfee3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcfee3.txt`

<!-- procedure-contracts: 0xcfee3 -->

## Observed static contract
- Direct callees observed: 0xcfe88 (FUN_00eafe88), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0xfd3c (FUN_00defd36)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e81f, 0x123c034, 0x118c508, 0xeafe88, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xcfe88 (FUN_00eafe88), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0xfd3c (FUN_00defd36). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcfee3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00eafee3 push ebp
00eafee4 mov ebp esp
00eafee6 push -1
00eafee8 push 0x111e81f
00eafeed mov eax dword ptr fs:[0]
00eafef3 push eax
00eafef4 push esi
00eafef5 mov eax dword ptr [0x123c034]
00eafefa xor eax ebp
00eafefc push eax
00eafefd lea eax [ebp - 0xc]
00eaff00 mov dword ptr fs:[0] eax
00eaff06 mov esi ecx
00eaff08 mov dword ptr [esi] 0x118c508
00eaff0e call 0xeafe88
00eaff13 mov ecx esi
00eaff15 mov dword ptr [esi + 0x11c] 0x13
00eaff1f call 0xec6af8
00eaff24 mov ecx dword ptr [ebp - 0xc]
00eaff27 mov dword ptr fs:[0] ecx
00eaff2e pop ecx
00eaff2f pop esi
00eaff30 leave
00eaff31 ret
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
