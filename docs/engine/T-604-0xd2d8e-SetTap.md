# SetTap (0xd2d8e)

- Ticket: T-604
- RVA: `0xd2d8e` / VA: `0xeb2d8e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 85 bytes, decoded 85 bytes, 33 instructions
- Body SHA256: `ac4c36c3ac879eb9dd87915a4cc4a8785cf20800fed64f51dd68e1cad093056c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2d8e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2d8e.txt`

<!-- procedure-contracts: 0xd2d8e -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:12, test:4, je:4, push:3, call:3, pop:3, cmp:1, ja:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xeb2de0, 0xeb2de0, 0xf36c88, 0xeb2ddf, 0xeb2dc7, 0xeb2ddf, 0xeb2ddf

## Supported behavioral claims
A 33-instruction body over 85 retained bytes with 0 observed direct callers. Mnemonic profile: mov:12, test:4, je:4, push:3, call:3, pop:3, cmp:1, ja:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2d8e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00eb2d8e push ebp
00eb2d8f mov ebp esp
00eb2d91 mov ecx dword ptr [ebp + 8]
00eb2d94 push edi
00eb2d95 mov edi dword ptr [ebp + 0xc]
00eb2d98 test ecx ecx
00eb2d9a je 0xeb2de0
00eb2d9c cmp edi 7
00eb2d9f ja 0xeb2de0
00eb2da1 push esi
00eb2da2 call 0xf36c88
00eb2da7 mov esi eax
00eb2da9 test esi esi
00eb2dab je 0xeb2ddf
00eb2dad mov edx dword ptr [esi]
00eb2daf mov ecx esi
00eb2db1 call dword ptr [edx + 0xe0]
00eb2db7 test al al
00eb2db9 je 0xeb2dc7
00eb2dbb mov eax dword ptr [ebp + 0x10]
00eb2dbe mov dword ptr [esi + edi*4 + 0x82c] eax
00eb2dc5 jmp 0xeb2ddf
00eb2dc7 mov eax dword ptr [esi]
00eb2dc9 mov ecx esi
00eb2dcb call dword ptr [eax + 0xfc]
00eb2dd1 test al al
00eb2dd3 je 0xeb2ddf
00eb2dd5 mov eax dword ptr [ebp + 0x10]
00eb2dd8 mov dword ptr [esi + edi*4 + 0x970] eax
00eb2ddf pop esi
00eb2de0 pop edi
00eb2de1 pop ebp
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
