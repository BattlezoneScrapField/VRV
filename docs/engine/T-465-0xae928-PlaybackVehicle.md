# PlaybackVehicle (0xae928)

- Ticket: T-465
- RVA: `0xae928` / VA: `0xe8e928`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 156 bytes, decoded 156 bytes, 46 instructions
- Body SHA256: `265c2ce7ea0f9c13fb7cc3764bf9167f3e3bdf783673d47b0aa8496101eed5e4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-465-0xae928.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xae928.txt`

<!-- procedure-contracts: 0xae928 -->

## Observed static contract
- Direct callees observed: 0xaea34 (FUN_00e8ea34), 0x134769 (FUN_00f14769)
- Direct callers observed (1 total): 0xb0d81 (FUN_00e90cd5)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:15, push:5, pop:5, cmp:3, xor:2, call:2, jmp:2, imul:2, lea:2, jne:1, sub:1, cdq:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x124699c, 0xe8e958, 0xe8ea34, 0x124699c, 0xe8e964, 0xe8e9b1, 0xe8e9ad, 0xf14769

## Supported behavioral claims
This body a 46-instruction body over 156 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:5, pop:5, cmp:3, xor:2, call:2, jmp:2, imul:2, lea:2, jne:1, sub:1, cdq:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xaea34 (FUN_00e8ea34), 0x134769 (FUN_00f14769). Direct callers (sample): 0xb0d81 (FUN_00e90cd5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xae928; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00e8e928 push ebp
00e8e929 mov ebp esp
00e8e92b push ebx
00e8e92c push esi
00e8e92d xor ebx ebx
00e8e92f cmp byte ptr [0x124699c] 1
00e8e936 push edi
00e8e937 jne 0xe8e958
00e8e939 mov ecx dword ptr [ebp + 8]
00e8e93c call 0xe8ea34
00e8e941 mov ecx dword ptr [0x12a8e18]
00e8e947 mov byte ptr [0x124699c] bl
00e8e94d mov edx dword ptr [ecx + 0x68]
00e8e950 mov dword ptr [0x186926c] edx
00e8e956 jmp 0xe8e964
00e8e958 mov edx dword ptr [0x186926c]
00e8e95e mov ecx dword ptr [0x12a8e18]
00e8e964 mov eax dword ptr [ecx + 0x68]
00e8e967 sub eax edx
00e8e969 imul eax eax 0xa
00e8e96c cdq
00e8e96d idiv dword ptr [ecx + 0xc4]
00e8e973 mov dword ptr [0x18698dc] eax
00e8e978 cmp eax dword ptr [0x1263dec]
00e8e97e jge 0xe8e9b1
00e8e980 mov edx dword ptr [0x126d8c8]
00e8e986 imul eax eax 0x1c
00e8e989 push 6
00e8e98b pop ecx
00e8e98c lea edi [edx + 0x710]
00e8e992 lea esi [eax + 0x1263df0]
00e8e998 rep movsd dword ptr es:[edi] dword ptr [esi]
```

## Acceptance
The per-RVA result in [acceptance-t465.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t465.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-465` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
