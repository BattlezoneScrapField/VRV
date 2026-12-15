# FUN_00eabcd0 (0xcbcd0)

- Ticket: T-335
- RVA: `0xcbcd0` / VA: `0xeabcd0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 32 instructions
- Body SHA256: `d25bd6d02d0ecf9b6b463637905b6dc6ce1198f9315a5bd7cea207ed195e26fe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xcbcd0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbcd0.txt`

<!-- procedure-contracts: 0xcbcd0 -->

## Observed static contract
- Direct callees observed: 0xca7c5 (FUN_00eaa7c5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:10, call:3, pop:3, lea:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x118b0e0, 0xeabd02, 0x118b0e8, 0xeaa7c5

## Supported behavioral claims
This body a 32-instruction body over 81 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:10, call:3, pop:3, lea:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xca7c5 (FUN_00eaa7c5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbcd0; no runtime behavior is claimed.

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
00eabcd0 push ebp
00eabcd1 mov ebp esp
00eabcd3 push esi
00eabcd4 mov esi dword ptr [ebp + 8]
00eabcd7 push edi
00eabcd8 mov edi ecx
00eabcda mov ecx esi
00eabcdc push 0x118b0e0
00eabce1 mov edx dword ptr [esi]
00eabce3 push 1
00eabce5 lea eax [edi + 0x7c]
00eabce8 push eax
00eabce9 call dword ptr [edx + 0x4c]
00eabcec mov eax dword ptr [edi + 0x80]
00eabcf2 lea ecx [edi + 0x84]
00eabcf8 test eax eax
00eabcfa je 0xeabd02
00eabcfc mov eax dword ptr [eax + 0x2e0]
00eabd02 push 0x118b0e8
00eabd07 mov dword ptr [ecx] eax
00eabd09 mov eax dword ptr [esi]
00eabd0b push 4
00eabd0d push ecx
00eabd0e mov ecx esi
00eabd10 call dword ptr [eax + 0x3c]
00eabd13 push esi
00eabd14 mov ecx edi
00eabd16 call 0xeaa7c5
00eabd1b pop edi
00eabd1c pop esi
00eabd1d pop ebp
00eabd1e ret 4
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
