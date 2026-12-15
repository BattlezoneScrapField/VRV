# FUN_0110dbba (0x32dbba)

- Ticket: T-305
- RVA: `0x32dbba` / VA: `0x110dbba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 19 instructions
- Body SHA256: `266eb240df1d9cb0209ff114c5741835806638fa4d3a1839b767fe0af813759b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-305-0x32dbba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x32dbba.txt`

<!-- procedure-contracts: 0x32dbba -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0xfc82f (FUN_00edc76a), 0x1d1801 (FUN_00fb17ad)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:5, xor:2, call:2, lea:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0x1133850, 0xe52e4c

## Supported behavioral claims
This body a 19-instruction body over 47 retained bytes with 2 observed direct callers. Mnemonic profile: push:6, mov:5, xor:2, call:2, lea:1, add:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0xfc82f (FUN_00edc76a), 0x1d1801 (FUN_00fb17ad). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x32dbba; no runtime behavior is claimed.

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
0110dbba push ebp
0110dbbb mov ebp esp
0110dbbd push ecx
0110dbbe push ecx
0110dbbf mov eax dword ptr [0x123c034]
0110dbc4 xor eax ebp
0110dbc6 mov dword ptr [ebp - 4] eax
0110dbc9 push 0
0110dbcb lea eax [ebp - 8]
0110dbce push 0
0110dbd0 push eax
0110dbd1 call dword ptr [0x1133850]
0110dbd7 mov ecx dword ptr [ebp - 4]
0110dbda add esp 0xc
0110dbdd mov eax dword ptr [ebp - 8]
0110dbe0 xor ecx ebp
0110dbe2 call 0xe52e4c
0110dbe7 leave
0110dbe8 ret
```

## Acceptance
The per-RVA result in [acceptance-t305.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t305.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-305` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
