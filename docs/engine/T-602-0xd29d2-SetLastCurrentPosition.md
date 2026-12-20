# SetLastCurrentPosition (0xd29d2)

- Ticket: T-602
- RVA: `0xd29d2` / VA: `0xeb29d2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 231 bytes, decoded 231 bytes, 68 instructions
- Body SHA256: `b84d8d31bd6ff0105589882b8513bea81c85a3da3c61c41fb8868c74f04b5064`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd29d2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd29d2.txt`

<!-- procedure-contracts: 0xd29d2 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x3370b0 (FUN_011170b0), 0x3370b0 (FUN_011170b0), 0x2b76d0 (FUN_010976d0), 0x2b7760 (FUN_01097760), 0x11de4d (FUN_00efde4d), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:15, push:11, lea:10, call:7, pop:5, movaps:4, movups:4, xor:2, test:2, je:2, rep movsd:2, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 23
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb2aa5, 0x11170b0, 0x11170b0, 0x10976d0, 0x1097760, 0xeb2aa5

## Supported behavioral claims
A 68-instruction body over 231 retained bytes with 0 observed direct callers. Mnemonic profile: mov:15, push:11, lea:10, call:7, pop:5, movaps:4, movups:4, xor:2, test:2, je:2, rep movsd:2, and:1. Branch census: {"calls_direct": 7, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x3370b0 (FUN_011170b0), 0x3370b0 (FUN_011170b0), 0x2b76d0 (FUN_010976d0), 0x2b7760 (FUN_01097760), 0x11de4d (FUN_00efde4d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd29d2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 68 instructions)
```asm
00eb29d2 push ebp
00eb29d3 mov ebp esp
00eb29d5 and esp 0xfffffff0
00eb29d8 sub esp 0xb8
00eb29de mov eax dword ptr [0x123c034]
00eb29e3 xor eax esp
00eb29e5 mov dword ptr [esp + 0xb4] eax
00eb29ec mov eax dword ptr [ebp + 0x10]
00eb29ef mov ecx dword ptr [ebp + 8]
00eb29f2 push esi
00eb29f3 mov esi dword ptr [ebp + 0xc]
00eb29f6 push edi
00eb29f7 mov dword ptr [esp + 8] eax
00eb29fb call 0xdeb37d
00eb2a00 mov dword ptr [esp + 0xc] eax
00eb2a04 test eax eax
00eb2a06 je 0xeb2aa5
00eb2a0c push 0x10
00eb2a0e pop ecx
00eb2a0f lea edi [esp + 0x70]
00eb2a13 rep movsd dword ptr es:[edi] dword ptr [esi]
00eb2a15 mov esi dword ptr [esp + 8]
00eb2a19 lea edi [esp + 0x30]
00eb2a1d push 0x10
00eb2a1f pop ecx
00eb2a20 rep movsd dword ptr es:[edi] dword ptr [esi]
00eb2a22 lea eax [esp + 0x30]
00eb2a26 push eax
00eb2a27 lea ecx [esp + 0x14]
00eb2a2b call 0x11170b0
00eb2a30 lea eax [esp + 0x70]
00eb2a34 push eax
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
