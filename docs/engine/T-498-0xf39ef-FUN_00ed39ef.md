# FUN_00ed39ef (0xf39ef)

- Ticket: T-498
- RVA: `0xf39ef` / VA: `0xed39ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 35 instructions
- Body SHA256: `85d1cb2cdfa9d792645d9fa1b186be0f9c631fc94b64111cb95897686e285fdd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-498-0xf39ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf39ef.txt`

<!-- procedure-contracts: 0xf39ef -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (11 total): 0xc5ead (FUN_00ea5c5c), 0xc6c82 (FUN_00ea6c6a), 0xf12ec (unnamed), 0xf1382 (FUN_00ed1305), 0xf34e6 (FUN_00ed3426), 0xfc5b2 (FUN_00edc56a), 0x163878 (FUN_00f43817), 0x16d4b2 (FUN_00f4d2e5)
- Branch census: `{"jumps_conditional": 8, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:7, je:5, cmp:5, test:3, jmp:3, push:2, xor:2, inc:2, jb:2, pop:2, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xed3a22, 0xed3a19, 0xed3a14, 0xed3a1e, 0xed3a03, 0xed3a1b, 0xed3a19, 0xed3a3f

## Supported behavioral claims
A 35-instruction body over 84 retained bytes with 11 observed direct callers. Mnemonic profile: mov:7, je:5, cmp:5, test:3, jmp:3, push:2, xor:2, inc:2, jb:2, pop:2, jne:1, ret:1. Branch census: {"jumps_conditional": 8, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xc5ead (FUN_00ea5c5c), 0xc6c82 (FUN_00ea6c6a), 0xf12ec (unnamed), 0xf1382 (FUN_00ed1305), 0xf34e6 (FUN_00ed3426), 0xfc5b2 (FUN_00edc56a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf39ef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00ed39ef push esi
00ed39f0 xor eax eax
00ed39f2 push edi
00ed39f3 mov edi ecx
00ed39f5 test edx edx
00ed39f7 je 0xed3a22
00ed39f9 mov esi dword ptr [0x126ac74]
00ed39ff test esi esi
00ed3a01 je 0xed3a19
00ed3a03 mov ecx dword ptr [eax*4 + 0x126ac90]
00ed3a0a cmp dword ptr [ecx + 4] edx
00ed3a0d jne 0xed3a14
00ed3a0f cmp dword ptr [ecx + 0x64] edi
00ed3a12 je 0xed3a1e
00ed3a14 inc eax
00ed3a15 cmp eax esi
00ed3a17 jb 0xed3a03
00ed3a19 xor eax eax
00ed3a1b pop edi
00ed3a1c pop esi
00ed3a1d ret
00ed3a1e mov eax dword ptr [ecx]
00ed3a20 jmp 0xed3a1b
00ed3a22 mov ecx dword ptr [0x126ac74]
00ed3a28 test ecx ecx
00ed3a2a je 0xed3a19
00ed3a2c mov edx dword ptr [eax*4 + 0x126ac90]
00ed3a33 cmp dword ptr [edx + 0x64] edi
00ed3a36 je 0xed3a3f
00ed3a38 inc eax
00ed3a39 cmp eax ecx
00ed3a3b jb 0xed3a2c
```

## Acceptance
The per-RVA result in [acceptance-t498.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t498.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-498` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
