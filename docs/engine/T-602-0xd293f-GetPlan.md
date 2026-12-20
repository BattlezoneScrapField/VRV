# GetPlan (0xd293f)

- Ticket: T-602
- RVA: `0xd293f` / VA: `0xeb293f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 64 bytes, decoded 64 bytes, 27 instructions
- Body SHA256: `3804a1748044c502a756bb86f1a6df8d8a8d917a8fba6aa305ae8462a661f03a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd293f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd293f.txt`

<!-- procedure-contracts: 0xd293f -->

## Observed static contract
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:5, add:3, pop:3, call:2, cmp:1, ja:1, shl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe5458d, 0xeb2979, 0x1133958

## Supported behavioral claims
A 27-instruction body over 64 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:5, add:3, pop:3, call:2, cmp:1, ja:1, shl:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd293f; no runtime behavior is claimed.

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
00eb293f push ebp
00eb2940 mov ebp esp
00eb2942 push esi
00eb2943 push edi
00eb2944 mov edi 0x100
00eb2949 mov esi 0xb6d9918
00eb294e push edi
00eb294f push 0
00eb2951 push esi
00eb2952 call 0xe5458d
00eb2957 mov ecx dword ptr [ebp + 8]
00eb295a add esp 0xc
00eb295d cmp ecx 0xf
00eb2960 ja 0xeb2979
00eb2962 shl ecx 6
00eb2965 push -1
00eb2967 add ecx 0x13cb820
00eb296d push ecx
00eb296e push edi
00eb296f push esi
00eb2970 call dword ptr [0x1133958]
00eb2976 add esp 0x10
00eb2979 pop edi
00eb297a mov eax esi
00eb297c pop esi
00eb297d pop ebp
00eb297e ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
