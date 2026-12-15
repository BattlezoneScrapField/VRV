# FUN_00f2cb2a (0x14cb2a)

- Ticket: T-443
- RVA: `0x14cb2a` / VA: `0xf2cb2a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 101 bytes, decoded 101 bytes, 42 instructions
- Body SHA256: `72dfaa53c59f2ba429bd6d2d03b27a0c4a007be1522ece401778e65d0762004a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-443-0x14cb2a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14cb2a.txt`

<!-- procedure-contracts: 0x14cb2a -->

## Observed static contract
- Direct callees observed: 0x1aacd4 (FUN_00f8acd4), 0x1aacee (FUN_00f8acee), 0x1aae90 (FUN_00f8ae90)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:10, push:8, pop:6, cmp:4, call:3, jmp:3, jne:2, xor:2, jb:1, lea:1, ja:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf2cb67, 0xf8acd4, 0xf8acee, 0xf2cb62, 0xf8ae90, 0xf2cb8a, 0xf2cb79, 0xf2cb8a

## Supported behavioral claims
This body a 42-instruction body over 101 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, push:8, pop:6, cmp:4, call:3, jmp:3, jne:2, xor:2, jb:1, lea:1, ja:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x1aacd4 (FUN_00f8acd4), 0x1aacee (FUN_00f8acee), 0x1aae90 (FUN_00f8ae90). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14cb2a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00f2cb2a push ebp
00f2cb2b mov ebp esp
00f2cb2d mov eax dword ptr [ebp + 0xc]
00f2cb30 push esi
00f2cb31 mov esi ecx
00f2cb33 cmp eax 0x37
00f2cb36 jb 0xf2cb67
00f2cb38 mov ecx dword ptr [ebp + 8]
00f2cb3b push edi
00f2cb3c mov edi dword ptr [eax + 0x1c]
00f2cb3f push eax
00f2cb40 mov dword ptr [esi + 0x528] eax
00f2cb46 call 0xf8acd4
00f2cb4b push eax
00f2cb4c call 0xf8acee
00f2cb51 cmp eax 2
00f2cb54 jne 0xf2cb62
00f2cb56 push edi
00f2cb57 push 0x16
00f2cb59 pop edx
00f2cb5a mov ecx esi
00f2cb5c call 0xf8ae90
00f2cb61 pop ecx
00f2cb62 xor al al
00f2cb64 pop edi
00f2cb65 jmp 0xf2cb8a
00f2cb67 lea ecx [eax - 0x2d]
00f2cb6a cmp ecx 9
00f2cb6d ja 0xf2cb79
00f2cb6f mov dword ptr [esi + 0x868] ecx
00f2cb75 xor al al
00f2cb77 jmp 0xf2cb8a
```

## Acceptance
The per-RVA result in [acceptance-t443.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t443.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-443` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
