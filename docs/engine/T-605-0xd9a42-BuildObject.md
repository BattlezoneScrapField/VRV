# BuildObject (0xd9a42)

- Ticket: T-605
- RVA: `0xd9a42` / VA: `0xeb9a42`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 108 bytes, decoded 108 bytes, 43 instructions
- Body SHA256: `df6dee4567f8383a7b393f15c2be750981a07c7aee1cd33ce3e9d24296433f60`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd9a42.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9a42.txt`

<!-- procedure-contracts: 0xd9a42 -->

## Observed static contract
- Direct callees observed: 0xa3170 (FUN_00e83170), 0xda8b0 (SetBestGroup), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:10, push:9, pop:5, xor:3, call:3, je:3, lea:2, test:2, and:1, sub:1, rep movsd:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x123c034, 0xe83170, 0xeb9a9b, 0xeb9a9b, 0x123ce42, 0xeb9a9b, 0xeba8b0, 0xe52e4c

## Supported behavioral claims
A 43-instruction body over 108 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, push:9, pop:5, xor:3, call:3, je:3, lea:2, test:2, and:1, sub:1, rep movsd:1, add:1. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xa3170 (FUN_00e83170), 0xda8b0 (SetBestGroup), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd9a42; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00eb9a42 push ebp
00eb9a43 mov ebp esp
00eb9a45 and esp 0xfffffff0
00eb9a48 sub esp 0x58
00eb9a4b mov eax dword ptr [0x123c034]
00eb9a50 xor eax esp
00eb9a52 mov dword ptr [esp + 0x54] eax
00eb9a56 mov eax dword ptr [ebp + 0xc]
00eb9a59 mov edx dword ptr [ebp + 8]
00eb9a5c push esi
00eb9a5d mov esi dword ptr [ebp + 0x10]
00eb9a60 push edi
00eb9a61 push 0x10
00eb9a63 pop ecx
00eb9a64 push -1
00eb9a66 push eax
00eb9a67 lea edi [esp + 0x18]
00eb9a6b push edx
00eb9a6c lea eax [esp + 0x1c]
00eb9a70 rep movsd dword ptr es:[edi] dword ptr [esi]
00eb9a72 push eax
00eb9a73 xor esi esi
00eb9a75 call 0xe83170
00eb9a7a add esp 0x10
00eb9a7d test eax eax
00eb9a7f je 0xeb9a9b
00eb9a81 mov esi dword ptr [eax + 0x2e0]
00eb9a87 test esi esi
00eb9a89 je 0xeb9a9b
00eb9a8b cmp byte ptr [0x123ce42] 0
00eb9a92 je 0xeb9a9b
00eb9a94 push esi
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
