# FUN_00eab0a1 (0xcb0a1)

- Ticket: T-330
- RVA: `0xcb0a1` / VA: `0xeab0a1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 14 instructions
- Body SHA256: `5522830e9bcd48585cc8debd2e7b9d0a311c67fa51fb578d54e685e3afd753e4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xcb0a1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcb0a1.txt`

<!-- procedure-contracts: 0xcb0a1 -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, xor:3, push:2, call:2, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x123c034, 0xdeabb1, 0xe52e4c

## Supported behavioral claims
This body a 14-instruction body over 41 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, xor:3, push:2, call:2, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcb0a1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eab0a1 push ebp
00eab0a2 mov ebp esp
00eab0a4 push ecx
00eab0a5 mov eax dword ptr [0x123c034]
00eab0aa xor eax ebp
00eab0ac mov dword ptr [ebp - 4] eax
00eab0af mov ecx dword ptr [ecx + 0x170]
00eab0b5 call 0xdeabb1
00eab0ba mov ecx dword ptr [ebp - 4]
00eab0bd xor eax eax
00eab0bf xor ecx ebp
00eab0c1 call 0xe52e4c
00eab0c6 leave
00eab0c7 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
