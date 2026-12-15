# FUN_00fcfbd5 (0x1efbd5)

- Ticket: T-309
- RVA: `0x1efbd5` / VA: `0xfcfbd5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 226 bytes, decoded 226 bytes, 78 instructions
- Body SHA256: `332a76b313b59fabd3e0a5781c8ef932fd2b0f04cc5ea237d0f8000f3fb0c9e4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1efbd5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1efbd5.txt`

<!-- procedure-contracts: 0x1efbd5 -->

## Observed static contract
- Direct callees observed: 0x1ef9b8 (FUN_00fcf9b8), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total): 0x134863 (FUN_00f14839), 0x1355ef (FUN_00f155d6), 0x2046ac (FUN_00fe4640), 0x2422ad (FUN_0102226b)
- Branch census: `{"calls_direct": 2, "calls_indirect": 7, "returns": 1}`
- Mnemonic profile: push:29, mov:21, call:9, lea:7, xor:4, pop:4, movzx:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123c034, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00

## Supported behavioral claims
This body a 78-instruction body over 226 retained bytes with 4 observed direct callers. Mnemonic profile: push:29, mov:21, call:9, lea:7, xor:4, pop:4, movzx:1, and:1. Branch census: {"calls_direct": 2, "calls_indirect": 7, "returns": 1}. Resolved callees (sample): 0x1ef9b8 (FUN_00fcf9b8), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x134863 (FUN_00f14839), 0x1355ef (FUN_00f155d6), 0x2046ac (FUN_00fe4640), 0x2422ad (FUN_0102226b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1efbd5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 78 instructions)
```asm
00fcfbd5 push ebp
00fcfbd6 mov ebp esp
00fcfbd8 push ecx
00fcfbd9 push ecx
00fcfbda mov eax dword ptr [0x123c034]
00fcfbdf xor eax ebp
00fcfbe1 mov dword ptr [ebp - 4] eax
00fcfbe4 push ebx
00fcfbe5 push esi
00fcfbe6 mov esi dword ptr [ebp + 8]
00fcfbe9 push edi
00fcfbea push 0x1185e00
00fcfbef mov edi ecx
00fcfbf1 mov ecx esi
00fcfbf3 mov edx dword ptr [esi]
00fcfbf5 push 4
00fcfbf7 pop ebx
00fcfbf8 push ebx
00fcfbf9 lea eax [edi + 0x254]
00fcfbff push eax
00fcfc00 call dword ptr [edx + 0x8c]
00fcfc06 mov edx dword ptr [esi]
00fcfc08 lea eax [edi + 0x258]
00fcfc0e push 0x1185e00
00fcfc13 push ebx
00fcfc14 push eax
00fcfc15 mov ecx esi
00fcfc17 call dword ptr [edx + 0x60]
00fcfc1a mov eax dword ptr [esi]
00fcfc1c lea ecx [ebp - 5]
00fcfc1f push 0x1185e00
00fcfc24 push 1
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
