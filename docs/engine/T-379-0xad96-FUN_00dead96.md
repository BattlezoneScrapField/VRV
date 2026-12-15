# FUN_00dead96 (0xad96)

- Ticket: T-379
- RVA: `0xad96` / VA: `0xdead96`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 27 instructions
- Body SHA256: `a027462d79db5ffef7e7f4287f4c468b24c3303efb35ab054778203ed47a3b80`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0xad96.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xad96.txt`

<!-- procedure-contracts: 0xad96 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0xa06a3 (FUN_00e80621), 0x28bd12 (FUN_0106bce0), 0x28ce54 (FUN_0106ce22)
- Branch census: `{"calls_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:8, pop:3, add:2, lea:1, sub:1, call:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x11335fc

## Supported behavioral claims
This body a 27-instruction body over 57 retained bytes with 3 observed direct callers. Mnemonic profile: mov:9, push:8, pop:3, add:2, lea:1, sub:1, call:1, leave:1, ret:1. Branch census: {"calls_indirect": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xa06a3 (FUN_00e80621), 0x28bd12 (FUN_0106bce0), 0x28ce54 (FUN_0106ce22). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xad96; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00dead96 push ebp
00dead97 mov ebp esp
00dead99 push ecx
00dead9a mov edx dword ptr [ebp + 0xc]
00dead9d mov eax dword ptr [ebp + 8]
00deada0 push ebx
00deada1 push esi
00deada2 mov ebx ecx
00deada4 mov dword ptr [ebp - 4] eax
00deada7 push edi
00deada8 lea edi [edx + 4]
00deadab mov esi dword ptr [ebx + 4]
00deadae sub esi edi
00deadb0 push esi
00deadb1 push edi
00deadb2 push edx
00deadb3 call dword ptr [0x11335fc]
00deadb9 mov eax dword ptr [ebp - 4]
00deadbc add esp 0xc
00deadbf add dword ptr [ebx + 4] -4
00deadc3 mov ecx dword ptr [ebp + 0xc]
00deadc6 pop edi
00deadc7 pop esi
00deadc8 mov dword ptr [eax] ecx
00deadca pop ebx
00deadcb leave
00deadcc ret 8
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
