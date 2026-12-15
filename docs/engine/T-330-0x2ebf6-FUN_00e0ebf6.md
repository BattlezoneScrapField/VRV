# FUN_00e0ebf6 (0x2ebf6)

- Ticket: T-330
- RVA: `0x2ebf6` / VA: `0xe0ebf6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 32 instructions
- Body SHA256: `53e94979d53db9fc60f3890977d219aee7094e8c016cf466e31ef9395b962940`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x2ebf6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ebf6.txt`

<!-- procedure-contracts: 0x2ebf6 -->

## Observed static contract
- Direct callees observed: 0x2eb95 (FUN_00e0eb95), 0xb26e (FUN_00deb26e)
- Direct callers observed (2 total): 0x2ebeb (FUN_00e0ebba), 0x2ed55 (FUN_00e0ec94)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:7, pop:5, imul:3, call:2, add:2, cmp:1, je:1, sub:1, cdq:1, idiv:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe0ec23, 0xe0eb95, 0xdeb26e

## Supported behavioral claims
This body a 32-instruction body over 73 retained bytes with 2 observed direct callers. Mnemonic profile: push:7, mov:7, pop:5, imul:3, call:2, add:2, cmp:1, je:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x2eb95 (FUN_00e0eb95), 0xb26e (FUN_00deb26e). Direct callers (sample): 0x2ebeb (FUN_00e0ebba), 0x2ed55 (FUN_00e0ec94). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ebf6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00e0ebf6 push ebp
00e0ebf7 mov ebp esp
00e0ebf9 push esi
00e0ebfa mov esi ecx
00e0ebfc cmp dword ptr [esi] 0
00e0ebff je 0xe0ec23
00e0ec01 push dword ptr [esi + 4]
00e0ec04 push dword ptr [esi]
00e0ec06 call 0xe0eb95
00e0ec0b mov eax dword ptr [esi + 8]
00e0ec0e sub eax dword ptr [esi]
00e0ec10 push 0x30
00e0ec12 pop ecx
00e0ec13 cdq
00e0ec14 idiv ecx
00e0ec16 imul eax eax 0x30
00e0ec19 push eax
00e0ec1a push dword ptr [esi]
00e0ec1c call 0xdeb26e
00e0ec21 pop ecx
00e0ec22 pop ecx
00e0ec23 imul eax dword ptr [ebp + 0xc] 0x30
00e0ec27 mov ecx dword ptr [ebp + 8]
00e0ec2a mov dword ptr [esi] ecx
00e0ec2c add eax ecx
00e0ec2e mov dword ptr [esi + 4] eax
00e0ec31 imul eax dword ptr [ebp + 0x10] 0x30
00e0ec35 add eax ecx
00e0ec37 mov dword ptr [esi + 8] eax
00e0ec3a pop esi
00e0ec3b pop ebp
00e0ec3c ret 0xc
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
