# StartAudio3D (0xd3d5a)

- Ticket: T-604
- RVA: `0xd3d5a` / VA: `0xeb3d5a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 196 bytes, decoded 196 bytes, 70 instructions
- Body SHA256: `687544b20e04e2931ca1ce8ba3bf2e2d727fe3f4a29a79bbe73a8666d2ac0515`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3d5a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3d5a.txt`

<!-- procedure-contracts: 0xd3d5a -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0x1f0eb1 (FUN_00fd0eb1), 0x32dd81 (FUN_0110dd81), 0xf314a (FUN_00ed314a), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:14, mov:14, call:7, pop:6, cmp:5, lea:5, xor:4, je:2, ja:2, add:2, and:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 14
- Image immediates referenced: 0x123c034, 0xeb3e07, 0xeb3e07, 0xeb3e07, 0xe5458d, 0xdf0a16, 0xeb3dbc, 0xeb3dc4

## Supported behavioral claims
A 70-instruction body over 196 retained bytes with 0 observed direct callers. Mnemonic profile: push:14, mov:14, call:7, pop:6, cmp:5, lea:5, xor:4, je:2, ja:2, add:2, and:1, sub:1. Branch census: {"calls_direct": 7, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0x1f0eb1 (FUN_00fd0eb1), 0x32dd81 (FUN_0110dd81), 0xf314a (FUN_00ed314a). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3d5a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 70 instructions)
```asm
00eb3d5a push ebp
00eb3d5b mov ebp esp
00eb3d5d and esp 0xfffffff8
00eb3d60 sub esp 0x9c
00eb3d66 mov eax dword ptr [0x123c034]
00eb3d6b xor eax esp
00eb3d6d mov dword ptr [esp + 0x98] eax
00eb3d74 push ebx
00eb3d75 mov ebx dword ptr [ebp + 0xc]
00eb3d78 push esi
00eb3d79 push edi
00eb3d7a mov edi dword ptr [ebp + 8]
00eb3d7d test edi edi
00eb3d7f je 0xeb3e07
00eb3d85 cmp byte ptr [edi] 0
00eb3d88 je 0xeb3e07
00eb3d8a mov esi dword ptr [ebp + 0x10]
00eb3d8d cmp esi 9
00eb3d90 ja 0xeb3e07
00eb3d92 push 0x78
00eb3d94 lea eax [esp + 0x2c]
00eb3d98 push 0
00eb3d9a push eax
00eb3d9b call 0xe5458d
00eb3da0 add esp 0xc
00eb3da3 lea ecx [esp + 0x28]
00eb3da7 push esi
00eb3da8 call 0xdf0a16
00eb3dad xor edx edx
00eb3daf inc edx
00eb3db0 cmp esi 3
00eb3db3 jle 0xeb3dbc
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
