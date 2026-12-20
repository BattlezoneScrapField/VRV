# FUN_00fd2e3b (0x1f2e3b)

- Ticket: T-607
- RVA: `0x1f2e3b` / VA: `0xfd2e3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 27 instructions
- Body SHA256: `810857885faecd5de33b5f31a4f43ba41a19e1c42310d11ee6eb2b28c7f48413`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1f2e3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f2e3b.txt`

<!-- procedure-contracts: 0x1f2e3b -->

## Observed static contract
- Direct callees observed: 0xdb5b (FUN_00dedb5b), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0x15cc09 (FUN_00f3cc05), 0x1f2d8c (FUN_00fd2733), 0x205594 (FUN_00fe5590)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:4, xor:3, lea:2, call:2, sub:1, cmp:1, pop:1, jne:1, jmp:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123c034, 0xdedb5b, 0xfd2e70, 0xfd2e73, 0xe52e4c

## Supported behavioral claims
A 27-instruction body over 68 retained bytes with 3 observed direct callers. Mnemonic profile: mov:9, push:4, xor:3, lea:2, call:2, sub:1, cmp:1, pop:1, jne:1, jmp:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xdb5b (FUN_00dedb5b), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x15cc09 (FUN_00f3cc05), 0x1f2d8c (FUN_00fd2733), 0x205594 (FUN_00fe5590). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f2e3b; no runtime behavior is claimed.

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
00fd2e3b push ebp
00fd2e3c mov ebp esp
00fd2e3e sub esp 0xc
00fd2e41 mov eax dword ptr [0x123c034]
00fd2e46 xor eax ebp
00fd2e48 mov dword ptr [ebp - 4] eax
00fd2e4b push esi
00fd2e4c mov esi dword ptr [0x12a23d0]
00fd2e52 lea eax [ebp - 8]
00fd2e55 push eax
00fd2e56 lea eax [ebp - 0xc]
00fd2e59 mov dword ptr [ebp - 8] ecx
00fd2e5c push eax
00fd2e5d mov ecx esi
00fd2e5f call 0xdedb5b
00fd2e64 mov eax dword ptr [eax]
00fd2e66 cmp eax dword ptr [esi + 4]
00fd2e69 pop esi
00fd2e6a jne 0xfd2e70
00fd2e6c xor eax eax
00fd2e6e jmp 0xfd2e73
00fd2e70 mov eax dword ptr [eax + 0xc]
00fd2e73 mov ecx dword ptr [ebp - 4]
00fd2e76 xor ecx ebp
00fd2e78 call 0xe52e4c
00fd2e7d leave
00fd2e7e ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
