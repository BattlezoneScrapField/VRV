# FUN_00f3cda3 (0x15cda3)

- Ticket: T-335
- RVA: `0x15cda3` / VA: `0xf3cda3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 25 instructions
- Body SHA256: `bb8d1a1633c1df7dc8f2885dc50894aa1727450b70b456bac36c1c6a01f864c3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x15cda3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x15cda3.txt`

<!-- procedure-contracts: 0x15cda3 -->

## Observed static contract
- Direct callees observed: 0xc868 (FUN_00dec868), 0x72e4c (__security_check_cookie)
- Direct callers observed (44 total): 0x131254 (unnamed), 0x131260 (unnamed), 0x1970a8 (FUN_00f76f4b), 0x1970b2 (FUN_00f76f4b), 0x1970bf (FUN_00f76f4b), 0x1970cc (FUN_00f76f4b), 0x1970d8 (FUN_00f76f4b), 0x1970e5 (FUN_00f76f4b)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:5, xor:2, add:2, call:2, imul:1, cmp:1, je:1, jmp:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0xf3cdce, 0xf3cdd8, 0xdec868, 0xe52e4c

## Supported behavioral claims
This body a 25-instruction body over 65 retained bytes with 44 observed direct callers. Mnemonic profile: mov:7, push:5, xor:2, add:2, call:2, imul:1, cmp:1, je:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc868 (FUN_00dec868), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x131254 (unnamed), 0x131260 (unnamed), 0x1970a8 (FUN_00f76f4b), 0x1970b2 (FUN_00f76f4b), 0x1970bf (FUN_00f76f4b), 0x1970cc (FUN_00f76f4b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x15cda3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00f3cda3 push ebp
00f3cda4 mov ebp esp
00f3cda6 push ecx
00f3cda7 push ecx
00f3cda8 mov eax dword ptr [0x123c034]
00f3cdad xor eax ebp
00f3cdaf mov dword ptr [ebp - 4] eax
00f3cdb2 imul ecx ecx 0xc
00f3cdb5 mov dword ptr [ebp - 8] edx
00f3cdb8 add ecx 0x1573e78
00f3cdbe mov eax dword ptr [ecx + 4]
00f3cdc1 cmp dword ptr [ecx + 8] eax
00f3cdc4 je 0xf3cdce
00f3cdc6 mov dword ptr [eax] edx
00f3cdc8 add dword ptr [ecx + 4] 4
00f3cdcc jmp 0xf3cdd8
00f3cdce lea edx [ebp - 8]
00f3cdd1 push edx
00f3cdd2 push eax
00f3cdd3 call 0xdec868
00f3cdd8 mov ecx dword ptr [ebp - 4]
00f3cddb xor ecx ebp
00f3cddd call 0xe52e4c
00f3cde2 leave
00f3cde3 ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
