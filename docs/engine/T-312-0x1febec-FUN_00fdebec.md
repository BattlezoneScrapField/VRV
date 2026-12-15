# FUN_00fdebec (0x1febec)

- Ticket: T-312
- RVA: `0x1febec` / VA: `0xfdebec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 861 bytes, decoded 861 bytes, 210 instructions
- Body SHA256: `efc88b28a8fa5307d1e38a9cbf75e56ecbfe0403965d5dd228b35b0df2f0592d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-312-0x1febec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1febec.txt`

<!-- procedure-contracts: 0x1febec -->

## Observed static contract
- Direct callees observed: 0x2038a5 (FUN_00fe38a5), 0x1f0eb1 (FUN_00fd0eb1), 0x1f0eb1 (FUN_00fd0eb1), 0x20493b (FUN_00fe493b), 0x1f0eb1 (FUN_00fd0eb1), 0x20390a (FUN_00fe390a), 0x20392b (FUN_00fe392b), 0x7458d (memset)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 18, "jumps_conditional": 22, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:64, push:20, call:18, movss:14, je:14, test:13, lea:10, cmp:10, xor:5, jmp:5, jne:4, add:4
- SSE/FPU mnemonics: addss, comiss, minss, movss, subss
- Stack memory operands: 40
- Image immediates referenced: 0x123c034, 0xfe38a5, 0xfdec86, 0xfd0eb1, 0xfdec5f, 0xfdec9d, 0xfdeca2, 0xfdeef5

## Supported behavioral claims
This body a 210-instruction body over 861 retained bytes with 0 observed direct callers. Mnemonic profile: mov:64, push:20, call:18, movss:14, je:14, test:13, lea:10, cmp:10. Branch census: {"calls_direct": 18, "jumps_conditional": 22, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x2038a5 (FUN_00fe38a5), 0x1f0eb1 (FUN_00fd0eb1), 0x1f0eb1 (FUN_00fd0eb1), 0x20493b (FUN_00fe493b), 0x1f0eb1 (FUN_00fd0eb1), 0x20390a (FUN_00fe390a). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, minss, movss, subss. These are static observations from the retained linear decode of 0x1febec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 210 instructions)
```asm
00fdebec push ebp
00fdebed mov ebp esp
00fdebef and esp 0xfffffff0
00fdebf2 sub esp 0xf8
00fdebf8 mov eax dword ptr [0x123c034]
00fdebfd xor eax esp
00fdebff mov dword ptr [esp + 0xf4] eax
00fdec06 push esi
00fdec07 push edi
00fdec08 mov edi ecx
00fdec0a mov dword ptr [esp + 0x20] edi
00fdec0e mov eax dword ptr [edi + 0x4a0]
00fdec14 mov dword ptr [esp + 0x10] eax
00fdec18 mov eax dword ptr [ebp + 8]
00fdec1b push eax
00fdec1c movss xmm0 dword ptr [eax]
00fdec20 movss dword ptr [esp + 0x1c] xmm0
00fdec26 call 0xfe38a5
00fdec2b movss xmm0 dword ptr [edi + 0x4b0]
00fdec33 xor esi esi
00fdec35 addss xmm0 dword ptr [esp + 0x18]
00fdec3b mov ecx dword ptr [edi + 0x4d4]
00fdec41 mov dword ptr [esp + 0xc] esi
00fdec45 mov dword ptr [esp + 0x14] ecx
00fdec49 movss dword ptr [edi + 0x4b0] xmm0
00fdec51 test ecx ecx
00fdec53 je 0xfdec86
00fdec55 mov edi dword ptr [edi + 0x4d0]
00fdec5b mov dword ptr [esp + 0xc] ecx
00fdec5f mov ecx dword ptr [edi]
00fdec61 call 0xfd0eb1
00fdec66 test eax eax
```

## Acceptance
The per-RVA result in [acceptance-t312.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t312.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-312` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
