# FUN_00f6ae6f (0x18ae6f)

- Ticket: T-324
- RVA: `0x18ae6f` / VA: `0xf6ae6f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 210 bytes, decoded 210 bytes, 60 instructions
- Body SHA256: `bca45acd88a9d30fadc44fdd06aff342ad3c645eb667f5394b7ab417fe2d16c8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-324-0x18ae6f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18ae6f.txt`

<!-- procedure-contracts: 0x18ae6f -->

## Observed static contract
- Direct callees observed: 0x2b7d70 (FUN_01097d70), 0x32d6a8 (FUN_0110d6a8), 0x15cce7 (FUN_00f3cce7), 0x10886 (FUN_00df0886), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0xb6396 (FUN_00e962e3), 0xbbb37 (FUN_00e9ba84), 0x18af62 (FUN_00f6af41)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:20, push:17, call:5, lea:4, xor:3, pop:3, and:2, sub:1, test:1, jne:1, add:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123c034, 0x1097d70, 0xf6aefd, 0x1185e58, 0x11a6a38, 0x11a6a68, 0x110d6a8, 0xf6af2e

## Supported behavioral claims
This body a 60-instruction body over 210 retained bytes with 3 observed direct callers. Mnemonic profile: mov:20, push:17, call:5, lea:4, xor:3, pop:3, and:2, sub:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2b7d70 (FUN_01097d70), 0x32d6a8 (FUN_0110d6a8), 0x15cce7 (FUN_00f3cce7), 0x10886 (FUN_00df0886), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xb6396 (FUN_00e962e3), 0xbbb37 (FUN_00e9ba84), 0x18af62 (FUN_00f6af41). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18ae6f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 60 instructions)
```asm
00f6ae6f push ebp
00f6ae70 mov ebp esp
00f6ae72 and esp 0xfffffff0
00f6ae75 sub esp 0x58
00f6ae78 mov eax dword ptr [0x123c034]
00f6ae7d xor eax esp
00f6ae7f mov dword ptr [esp + 0x54] eax
00f6ae83 push esi
00f6ae84 mov esi dword ptr [ebp + 8]
00f6ae87 lea eax [esp + 0xc]
00f6ae8b push edi
00f6ae8c mov edi ecx
00f6ae8e push 0
00f6ae90 push eax
00f6ae91 mov ecx dword ptr [edi + esi*4 + 0x950]
00f6ae98 call 0x1097d70
00f6ae9d mov ecx dword ptr [edi + 0x478]
00f6aea3 mov edx dword ptr [ecx + esi*4 + 0x395c]
00f6aeaa test edx edx
00f6aeac jne 0xf6aefd
00f6aeae lea eax [ecx + 0x620]
00f6aeb4 mov dword ptr [0xb642060] 0x1185e58
00f6aebe push eax
00f6aebf lea eax [ecx + 0x68]
00f6aec2 mov dword ptr [0xb642058] 0x11a6a38
00f6aecc push eax
00f6aecd push esi
00f6aece push 0x11a6a68
00f6aed3 push 0xb642054
00f6aed8 mov dword ptr [0xb64205c] 0x340
00f6aee2 mov dword ptr [0xb642064] 2
00f6aeec mov byte ptr [0xb642069] 1
```

## Acceptance
The per-RVA result in [acceptance-t324.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t324.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-324` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
