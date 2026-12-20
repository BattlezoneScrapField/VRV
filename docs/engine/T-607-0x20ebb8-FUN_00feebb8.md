# FUN_00feebb8 (0x20ebb8)

- Ticket: T-607
- RVA: `0x20ebb8` / VA: `0xfeebb8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 20 instructions
- Body SHA256: `a65a640022eb9371d7d514a25e0802cb8a918bf98d525848adf8a835eaffb407`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x20ebb8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20ebb8.txt`

<!-- procedure-contracts: 0x20ebb8 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x20eb46 (FUN_00fee89e), 0x20eb86 (FUN_00fee89e), 0x20fc78 (FUN_00fef1d1), 0x210211 (FUN_00fef1d1)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:8, push:4, pop:4, movzx:1, lea:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: none

## Supported behavioral claims
A 20-instruction body over 44 retained bytes with 4 observed direct callers. Mnemonic profile: mov:8, push:4, pop:4, movzx:1, lea:1, inc:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x20eb46 (FUN_00fee89e), 0x20eb86 (FUN_00fee89e), 0x20fc78 (FUN_00fef1d1), 0x210211 (FUN_00fef1d1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x20ebb8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00feebb8 push ebp
00feebb9 mov ebp esp
00feebbb push ebx
00feebbc movzx ebx word ptr [ecx + 0xe]
00feebc0 push esi
00feebc1 push edi
00feebc2 mov edi dword ptr [ecx + 0x14]
00feebc5 mov eax ebx
00feebc7 lea esi [ebx + 1]
00feebca mov word ptr [ecx + 0xe] si
00feebce inc word ptr [edx + 0x36]
00feebd2 mov ecx dword ptr [ebp + 8]
00feebd5 mov dword ptr [edi + eax*8] ecx
00feebd8 mov ecx dword ptr [ebp + 0xc]
00feebdb mov dword ptr [edi + eax*8 + 4] ecx
00feebdf pop edi
00feebe0 pop esi
00feebe1 pop ebx
00feebe2 pop ebp
00feebe3 ret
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
