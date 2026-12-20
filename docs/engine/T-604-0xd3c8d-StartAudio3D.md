# StartAudio3D (0xd3c8d)

- Ticket: T-604
- RVA: `0xd3c8d` / VA: `0xeb3c8d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 205 bytes, decoded 205 bytes, 68 instructions
- Body SHA256: `acb0a08225114ddd2e2fa5d62e9738f7f4853b6b9936862cd852b85c76d8a592`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3c8d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3c8d.txt`

<!-- procedure-contracts: 0xd3c8d -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0x32dd81 (FUN_0110dd81), 0xf32b3 (FUN_00ed32b3), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:12, mov:12, call:6, cmp:5, lea:5, pop:5, xor:4, movss:4, je:2, ja:2, add:2, and:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 16
- Image immediates referenced: 0x123c034, 0xeb3d44, 0xeb3d44, 0xeb3d44, 0xe5458d, 0xdf0a16, 0xeb3cef, 0xeb3cf7

## Supported behavioral claims
A 68-instruction body over 205 retained bytes with 0 observed direct callers. Mnemonic profile: push:12, mov:12, call:6, cmp:5, lea:5, pop:5, xor:4, movss:4, je:2, ja:2, add:2, and:1. Branch census: {"calls_direct": 6, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0x32dd81 (FUN_0110dd81), 0xf32b3 (FUN_00ed32b3), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd3c8d; no runtime behavior is claimed.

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
00eb3c8d push ebp
00eb3c8e mov ebp esp
00eb3c90 and esp 0xfffffff8
00eb3c93 sub esp 0xa0
00eb3c99 mov eax dword ptr [0x123c034]
00eb3c9e xor eax esp
00eb3ca0 mov dword ptr [esp + 0x9c] eax
00eb3ca7 push esi
00eb3ca8 push edi
00eb3ca9 mov edi dword ptr [ebp + 8]
00eb3cac test edi edi
00eb3cae je 0xeb3d44
00eb3cb4 cmp byte ptr [edi] 0
00eb3cb7 je 0xeb3d44
00eb3cbd mov esi dword ptr [ebp + 0x18]
00eb3cc0 cmp esi 9
00eb3cc3 ja 0xeb3d44
00eb3cc5 push 0x78
00eb3cc7 lea eax [esp + 0x2c]
00eb3ccb push 0
00eb3ccd push eax
00eb3cce call 0xe5458d
00eb3cd3 add esp 0xc
00eb3cd6 lea ecx [esp + 0x28]
00eb3cda push esi
00eb3cdb call 0xdf0a16
00eb3ce0 xor edx edx
00eb3ce2 inc edx
00eb3ce3 cmp esi 3
00eb3ce6 jle 0xeb3cef
00eb3ce8 lea eax [esi - 8]
00eb3ceb cmp eax edx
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
