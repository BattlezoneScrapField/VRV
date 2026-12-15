# FUN_00ebf8e9 (0xdf8e9)

- Ticket: T-338
- RVA: `0xdf8e9` / VA: `0xebf8e9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 27 instructions
- Body SHA256: `523d5833caf36bf7b0c0ff7444a8ea80f0b964b185f43a7af3a0fee994daa507`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdf8e9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdf8e9.txt`

<!-- procedure-contracts: 0xdf8e9 -->

## Observed static contract
- Direct callees observed: 0xe6cb5 (FUN_00ec6cb5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1186914, 0x1186924, 0xec6cb5

## Supported behavioral claims
This body a 27-instruction body over 66 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0xe6cb5 (FUN_00ec6cb5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdf8e9; no runtime behavior is claimed.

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
00ebf8e9 push ebp
00ebf8ea mov ebp esp
00ebf8ec push esi
00ebf8ed mov esi dword ptr [ebp + 8]
00ebf8f0 push edi
00ebf8f1 mov edi ecx
00ebf8f3 mov ecx esi
00ebf8f5 push 0x1186914
00ebf8fa mov edx dword ptr [esi]
00ebf8fc push 4
00ebf8fe lea eax [edi + 0x158]
00ebf904 push eax
00ebf905 call dword ptr [edx + 0x30]
00ebf908 mov edx dword ptr [esi]
00ebf90a lea eax [edi + 0x15c]
00ebf910 push 0x1186924
00ebf915 push 4
00ebf917 push eax
00ebf918 mov ecx esi
00ebf91a call dword ptr [edx + 0x30]
00ebf91d push esi
00ebf91e mov ecx edi
00ebf920 call 0xec6cb5
00ebf925 pop edi
00ebf926 pop esi
00ebf927 pop ebp
00ebf928 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
