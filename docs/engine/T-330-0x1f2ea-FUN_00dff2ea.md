# FUN_00dff2ea (0x1f2ea)

- Ticket: T-330
- RVA: `0x1f2ea` / VA: `0xdff2ea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 27 instructions
- Body SHA256: `4f5e5c106b84e6456a26274a2e20d2fdb5326588aa99171ef76903b94fc52123`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1f2ea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f2ea.txt`

<!-- procedure-contracts: 0x1f2ea -->

## Observed static contract
- Direct callees observed: 0x73a60 (__EH_prolog3_catch), 0x1eb80 (FUN_00dfeb80), 0x1f3c8 (FUN_00dff3c8), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x169c6d (FUN_00f4982c)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:10, push:5, call:4, lea:4, and:1, pop:1, rep movsd:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x11198e0, 0xe53a60, 0xdfeb80, 0xdff3c8, 0xe539be

## Supported behavioral claims
This body a 27-instruction body over 81 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:5, call:4, lea:4, and:1, pop:1, rep movsd:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x73a60 (__EH_prolog3_catch), 0x1eb80 (FUN_00dfeb80), 0x1f3c8 (FUN_00dff3c8), 0x739be (__EH_epilog3). Direct callers (sample): 0x169c6d (FUN_00f4982c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f2ea; no runtime behavior is claimed.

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
00dff2ea push 4
00dff2ec mov eax 0x11198e0
00dff2f1 call 0xe53a60
00dff2f6 push dword ptr [ebp + 0xc]
00dff2f9 push dword ptr [ebp + 8]
00dff2fc call 0xdfeb80
00dff301 mov edx dword ptr [ebp + 0x10]
00dff304 mov ebx eax
00dff306 and dword ptr [ebp - 4] 0
00dff30a push 8
00dff30c mov dword ptr [ebp + 0xc] ebx
00dff30f mov ecx dword ptr [edx]
00dff311 lea eax [ebx + 0xc]
00dff314 mov dword ptr [ebx + 8] ecx
00dff317 lea esi [edx + 4]
00dff31a pop ecx
00dff31b mov edi eax
00dff31d mov dword ptr [ebp + 8] eax
00dff320 rep movsd dword ptr es:[edi] dword ptr [esi]
00dff322 lea ecx [eax + 0x20]
00dff325 lea eax [edx + 0x24]
00dff328 mov dword ptr [ebp + 8] ecx
00dff32b push eax
00dff32c call 0xdff3c8
00dff331 mov eax ebx
00dff333 call 0xe539be
00dff338 ret 0xc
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
