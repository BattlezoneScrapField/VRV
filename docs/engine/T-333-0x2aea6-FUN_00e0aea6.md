# FUN_00e0aea6 (0x2aea6)

- Ticket: T-333
- RVA: `0x2aea6` / VA: `0xe0aea6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 19 instructions
- Body SHA256: `be6817de0bd5e4a11d092240ca0fcb0dd14b6a828943449337a816d9f143ae1d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2aea6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2aea6.txt`

<!-- procedure-contracts: 0x2aea6 -->

## Observed static contract
- Direct callees observed: 0x2925e4 (FUN_010725e4)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, xor:1, lea:1, and:1, add:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1119c4c, 0x123c034, 0x10725e4

## Supported behavioral claims
This body a 19-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:5, xor:1, lea:1, and:1, add:1, call:1, pop:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2925e4 (FUN_010725e4). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2aea6; no runtime behavior is claimed.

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
00e0aea6 push ebp
00e0aea7 mov ebp esp
00e0aea9 push -1
00e0aeab push 0x1119c4c
00e0aeb0 mov eax dword ptr fs:[0]
00e0aeb6 push eax
00e0aeb7 mov eax dword ptr [0x123c034]
00e0aebc xor eax ebp
00e0aebe push eax
00e0aebf lea eax [ebp - 0xc]
00e0aec2 mov dword ptr fs:[0] eax
00e0aec8 and dword ptr [ebp - 4] 0
00e0aecc add ecx 0xc
00e0aecf call 0x10725e4
00e0aed4 mov ecx dword ptr [ebp - 0xc]
00e0aed7 mov dword ptr fs:[0] ecx
00e0aede pop ecx
00e0aedf leave
00e0aee0 ret
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
