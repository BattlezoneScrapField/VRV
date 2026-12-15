# FUN_00e4a7db (0x6a7db)

- Ticket: T-326
- RVA: `0x6a7db` / VA: `0xe4a7db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 344 bytes, decoded 344 bytes, 103 instructions
- Body SHA256: `aeafa63ddcdd120c3b58353ab5de82a4117aff0ecc226884f3cfbfb16ea0abc6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x6a7db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6a7db.txt`

<!-- procedure-contracts: 0x6a7db -->

## Observed static contract
- Direct callees observed: 0x32f240 (FUN_0110f240), 0x72e4c (__security_check_cookie), 0xb2eb (FUN_00deb2eb), 0x32d683 (FUN_0110d683), 0x32d6a8 (FUN_0110d6a8), 0x32d683 (FUN_0110d683), 0x10420 (operator_unsigned_int), 0x32f235 (FUN_0110f235)
- Direct callers observed (7 total): 0x6aa04 (FUN_00e4a934), 0x6aad2 (FUN_00e4a934), 0x6aae2 (FUN_00e4a934), 0x6aaf8 (FUN_00e4a934), 0x6ab11 (FUN_00e4a934), 0x6ab1e (FUN_00e4a934), 0x6ab2b (FUN_00e4a934)
- Branch census: `{"calls_direct": 18, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:45, mov:21, call:19, lea:5, add:4, xor:2, pop:2, sub:1, cmp:1, jne:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 14
- Image immediates referenced: 0x123c034, 0x110f240, 0xe4a820, 0xe52e4c, 0xdeb2eb, 0x11336f8, 0x1135c84, 0x1190d44

## Supported behavioral claims
This body a 103-instruction body over 344 retained bytes with 7 observed direct callers. Mnemonic profile: push:45, mov:21, call:19, lea:5, add:4, xor:2, pop:2, sub:1. Branch census: {"calls_direct": 18, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32f240 (FUN_0110f240), 0x72e4c (__security_check_cookie), 0xb2eb (FUN_00deb2eb), 0x32d683 (FUN_0110d683), 0x32d6a8 (FUN_0110d6a8), 0x32d683 (FUN_0110d683). Direct callers (sample): 0x6aa04 (FUN_00e4a934), 0x6aad2 (FUN_00e4a934), 0x6aae2 (FUN_00e4a934), 0x6aaf8 (FUN_00e4a934), 0x6ab11 (FUN_00e4a934), 0x6ab1e (FUN_00e4a934). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6a7db; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 103 instructions)
```asm
00e4a7db push ebp
00e4a7dc mov ebp esp
00e4a7de sub esp 0x110
00e4a7e4 mov eax dword ptr [0x123c034]
00e4a7e9 xor eax ebp
00e4a7eb mov dword ptr [ebp - 4] eax
00e4a7ee mov eax dword ptr [ebp + 8]
00e4a7f1 push ebx
00e4a7f2 push edi
00e4a7f3 push 1
00e4a7f5 push dword ptr [ebp + 0xc]
00e4a7f8 lea edi [ecx + 0x20]
00e4a7fb mov dword ptr [ebp - 0x110] ecx
00e4a801 push eax
00e4a802 mov ecx edi
00e4a804 call 0x110f240
00e4a809 mov ebx eax
00e4a80b cmp ebx dword ptr [ebp + 0xc]
00e4a80e jne 0xe4a820
00e4a810 mov ecx dword ptr [ebp - 4]
00e4a813 pop edi
00e4a814 xor ecx ebp
00e4a816 pop ebx
00e4a817 call 0xe52e4c
00e4a81c leave
00e4a81d ret 8
00e4a820 mov ecx dword ptr [ebp - 0x110]
00e4a826 push -1
00e4a828 add ecx 0x34
00e4a82b mov dword ptr [ebp - 0x10c] 0x104
00e4a835 call 0xdeb2eb
00e4a83a push eax
```

## Acceptance
The per-RVA result in [acceptance-t326.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t326.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-326` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
