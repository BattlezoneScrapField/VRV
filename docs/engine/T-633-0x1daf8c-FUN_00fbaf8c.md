# FUN_00fbaf8c (0x1daf8c)

- Ticket: T-633
- RVA: `0x1daf8c` / VA: `0xfbaf8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 11 instructions
- Body SHA256: `e72c088cd8861f3a72ff36252d624658a21617218f3dddf0ed8805dd91c31ff7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-633-0x1daf8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1daf8c.txt`

<!-- procedure-contracts: 0x1daf8c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x1dc52e (FUN_00fbc4c2), 0x1dcc10 (FUN_00fbcbef)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:1, cmp:1, ja:1, imul:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfbafa9

## Supported behavioral claims
A 11-instruction body over 33 retained bytes with 2 observed direct callers. Mnemonic profile: mov:5, push:1, cmp:1, ja:1, imul:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1dc52e (FUN_00fbc4c2), 0x1dcc10 (FUN_00fbcbef). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1daf8c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00fbaf8c push ebp
00fbaf8d mov ebp esp
00fbaf8f mov eax dword ptr [ebp + 8]
00fbaf92 cmp eax 0xf
00fbaf95 ja 0xfbafa9
00fbaf97 mov ecx dword ptr [ecx + 0x1f0]
00fbaf9d imul edx eax 0x3e010
00fbafa3 mov eax dword ptr [ebp + 0xc]
00fbafa6 mov dword ptr [edx + ecx] eax
00fbafa9 pop ebp
00fbafaa ret 8
```

## Acceptance
The per-RVA result in [acceptance-t633.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t633.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-633` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
