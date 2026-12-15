# FUN_00fcda5b (0x1eda5b)

- Ticket: T-309
- RVA: `0x1eda5b` / VA: `0xfcda5b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 97 bytes, decoded 97 bytes, 27 instructions
- Body SHA256: `e2c18bcfda66dd094ac51c9e0af409d39782ee5e5142ff9898f8153b229e51e4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1eda5b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eda5b.txt`

<!-- procedure-contracts: 0x1eda5b -->

## Observed static contract
- Direct callees observed: 0x1edabc (FUN_00fcdabc), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x1d5a34 (FUN_00fb58b6)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:3, xor:3, call:3, and:1, sub:1, cmp:1, je:1, lea:1, test:1, jne:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x123c034, 0xfcda83, 0xfcdabc, 0x1133684, 0xfcdaa1, 0xfcdaaa, 0xe52e4c

## Supported behavioral claims
This body a 27-instruction body over 97 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, push:3, xor:3, call:3, and:1, sub:1, cmp:1, je:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1edabc (FUN_00fcdabc), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1d5a34 (FUN_00fb58b6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eda5b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00fcda5b push ebp
00fcda5c mov ebp esp
00fcda5e and esp 0xfffffff8
00fcda61 sub esp 0x198
00fcda67 mov eax dword ptr [0x123c034]
00fcda6c xor eax esp
00fcda6e mov dword ptr [esp + 0x194] eax
00fcda75 cmp byte ptr [0x12a2393] 0
00fcda7c je 0xfcda83
00fcda7e call 0xfcdabc
00fcda83 lea eax [esp]
00fcda86 push eax
00fcda87 push 0x202
00fcda8c call dword ptr [0x1133684]
00fcda92 test eax eax
00fcda94 jne 0xfcdaa1
00fcda96 mov byte ptr [0x12a2393] 1
00fcda9d mov al 1
00fcda9f jmp 0xfcdaaa
00fcdaa1 mov byte ptr [0x12a2393] 0
00fcdaa8 xor al al
00fcdaaa mov ecx dword ptr [esp + 0x194]
00fcdab1 xor ecx esp
00fcdab3 call 0xe52e4c
00fcdab8 mov esp ebp
00fcdaba pop ebp
00fcdabb ret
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
