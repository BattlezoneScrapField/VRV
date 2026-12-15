# FUN_00e2dcd0 (0x4dcd0)

- Ticket: T-469
- RVA: `0x4dcd0` / VA: `0xe2dcd0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 44 instructions
- Body SHA256: `7f496fb2c7e6a5a85ea0332f1b24ae939157323c710db9c7b29fbebdb4feb356`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-469-0x4dcd0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4dcd0.txt`

<!-- procedure-contracts: 0x4dcd0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (47 total): 0x27e435 (FUN_0105e370), 0x27e46e (FUN_0105e370), 0x27e485 (FUN_0105e370), 0x27e600 (FUN_0105e370), 0x27e644 (FUN_0105e370), 0x27e756 (FUN_0105e370), 0x27e78e (FUN_0105e370), 0x27e7a5 (FUN_0105e370)
- Branch census: `{"jumps_conditional": 6, "returns": 2}`
- Mnemonic profile: mov:12, pop:6, cmp:5, lea:4, push:3, xor:2, je:2, inc:2, jb:2, ret:2, jae:2, test:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe2dcf3, 0xe2dcfb, 0xe2dce7, 0xe2dd20, 0xe2dd1b, 0xe2dd06

## Supported behavioral claims
A 44-instruction body over 88 retained bytes with 47 observed direct callers. Mnemonic profile: mov:12, pop:6, cmp:5, lea:4, push:3, xor:2, je:2, inc:2, jb:2, ret:2, jae:2, test:1. Branch census: {"jumps_conditional": 6, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x27e435 (FUN_0105e370), 0x27e46e (FUN_0105e370), 0x27e485 (FUN_0105e370), 0x27e600 (FUN_0105e370), 0x27e644 (FUN_0105e370), 0x27e756 (FUN_0105e370). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4dcd0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
00e2dcd0 push ebp
00e2dcd1 mov ebp esp
00e2dcd3 push esi
00e2dcd4 push edi
00e2dcd5 mov edi ecx
00e2dcd7 xor eax eax
00e2dcd9 mov esi dword ptr [edi]
00e2dcdb test esi esi
00e2dcdd je 0xe2dcf3
00e2dcdf mov edx dword ptr [ebp + 8]
00e2dce2 mov ecx dword ptr [edi + 8]
00e2dce5 mov edx dword ptr [edx]
00e2dce7 cmp dword ptr [ecx] edx
00e2dce9 je 0xe2dcfb
00e2dceb inc eax
00e2dcec add ecx 4
00e2dcef cmp eax esi
00e2dcf1 jb 0xe2dce7
00e2dcf3 pop edi
00e2dcf4 xor al al
00e2dcf6 pop esi
00e2dcf7 pop ebp
00e2dcf8 ret 4
00e2dcfb cmp eax esi
00e2dcfd jae 0xe2dd20
00e2dcff lea ecx [esi - 1]
00e2dd02 cmp eax ecx
00e2dd04 jae 0xe2dd1b
00e2dd06 mov ecx dword ptr [edi + 8]
00e2dd09 lea edx [ecx + eax*4]
00e2dd0c inc eax
00e2dd0d mov ecx dword ptr [edx + 4]
```

## Acceptance
The per-RVA result in [acceptance-t469.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t469.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-469` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
