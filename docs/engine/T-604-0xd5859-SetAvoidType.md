# SetAvoidType (0xd5859)

- Ticket: T-604
- RVA: `0xd5859` / VA: `0xeb5859`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 22 instructions
- Body SHA256: `5becfe44a8198b0a2e38acec378314b820d876c616e70249ee483583c200b403`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd5859.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5859.txt`

<!-- procedure-contracts: 0xd5859 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:7, push:3, pop:3, call:2, test:2, je:2, cmp:1, ja:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb5888, 0xeb5888, 0xeb5888

## Supported behavioral claims
A 22-instruction body over 51 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:3, pop:3, call:2, test:2, je:2, cmp:1, ja:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5859; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00eb5859 push ebp
00eb585a mov ebp esp
00eb585c mov ecx dword ptr [ebp + 8]
00eb585f push esi
00eb5860 push edi
00eb5861 mov edi dword ptr [ebp + 0xc]
00eb5864 call 0xdeb37d
00eb5869 mov esi eax
00eb586b test esi esi
00eb586d je 0xeb5888
00eb586f mov edx dword ptr [esi]
00eb5871 mov ecx esi
00eb5873 call dword ptr [edx + 0xcc]
00eb5879 test al al
00eb587b je 0xeb5888
00eb587d cmp edi 2
00eb5880 ja 0xeb5888
00eb5882 mov dword ptr [esi + 0x734] edi
00eb5888 pop edi
00eb5889 pop esi
00eb588a pop ebp
00eb588b ret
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
