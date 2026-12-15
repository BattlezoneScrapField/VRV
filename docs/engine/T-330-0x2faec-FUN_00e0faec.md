# FUN_00e0faec (0x2faec)

- Ticket: T-330
- RVA: `0x2faec` / VA: `0xe0faec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 273 bytes, decoded 273 bytes, 94 instructions
- Body SHA256: `81bdbee72848120ff81fd7160647aabc72451cd90da51aeb1bc1a8c0024349e2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x2faec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2faec.txt`

<!-- procedure-contracts: 0x2faec -->

## Observed static contract
- Direct callees observed: 0x73a97 (__EH_prolog3_catch_GS), 0xb9f9 (_Fnv1a_append_bytes), 0xb26e (FUN_00deb26e), 0x739e4 (FUN_00e539e4), 0x2fc21 (FUN_00e0fc21)
- Direct callers observed (2 total): 0x2fa48 (FUN_00e0fa1f), 0x2fadd (FUN_00e0fa8f)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:59, cmp:7, push:6, call:5, je:4, jne:3, jmp:3, and:2, pop:2, add:1, dec:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0x111a209, 0xe53a97, 0xdeb9f9, 0xe0fb77, 0xe0fb77, 0xe0fb36, 0xdeb26e, 0xe539e4

## Supported behavioral claims
This body a 94-instruction body over 273 retained bytes with 2 observed direct callers. Mnemonic profile: mov:59, cmp:7, push:6, call:5, je:4, jne:3, jmp:3, and:2. Branch census: {"calls_direct": 5, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x73a97 (__EH_prolog3_catch_GS), 0xb9f9 (_Fnv1a_append_bytes), 0xb26e (FUN_00deb26e), 0x739e4 (FUN_00e539e4), 0x2fc21 (FUN_00e0fc21). Direct callers (sample): 0x2fa48 (FUN_00e0fa1f), 0x2fadd (FUN_00e0fa8f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2faec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 94 instructions)
```asm
00e0faec push 0x18
00e0faee mov eax 0x111a209
00e0faf3 call 0xe53a97
00e0faf8 mov dword ptr [ebp - 0x1c] ecx
00e0fafb mov esi dword ptr [ebp + 0xc]
00e0fafe mov eax dword ptr [ebp + 8]
00e0fb01 and dword ptr [ebp - 4] 0
00e0fb05 push 4
00e0fb07 push esi
00e0fb08 push 0x811c9dc5
00e0fb0d mov dword ptr [ebp - 0x24] ecx
00e0fb10 mov dword ptr [ebp - 0x20] eax
00e0fb13 call 0xdeb9f9
00e0fb18 mov ecx dword ptr [ebp - 0x1c]
00e0fb1b add esp 0xc
00e0fb1e mov ebx dword ptr [ecx + 0x18]
00e0fb21 mov edi dword ptr [ecx + 4]
00e0fb24 and ebx eax
00e0fb26 mov eax dword ptr [ecx + 0xc]
00e0fb29 mov edx dword ptr [eax + ebx*8]
00e0fb2c cmp edi edx
00e0fb2e je 0xe0fb77
00e0fb30 mov edi dword ptr [eax + ebx*8 + 4]
00e0fb34 mov edi dword ptr [edi]
00e0fb36 cmp edi edx
00e0fb38 je 0xe0fb77
00e0fb3a mov edi dword ptr [edi + 4]
00e0fb3d mov eax dword ptr [esi]
00e0fb3f cmp eax dword ptr [edi + 8]
00e0fb42 jne 0xe0fb36
00e0fb44 mov esi dword ptr [ebp + 0x10]
00e0fb47 push 0x10
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
