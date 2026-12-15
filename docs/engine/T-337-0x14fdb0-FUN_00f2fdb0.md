# FUN_00f2fdb0 (0x14fdb0)

- Ticket: T-337
- RVA: `0x14fdb0` / VA: `0xf2fdb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 165 bytes, decoded 165 bytes, 58 instructions
- Body SHA256: `5623ce3d65f30696e96721019eecbf8649c1c2c70126366bdc207e21e05dd46b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x14fdb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14fdb0.txt`

<!-- procedure-contracts: 0x14fdb0 -->

## Observed static contract
- Direct callees observed: 0x14fbd9 (FUN_00f2fbd9), 0xae50 (FUN_00deae50), 0x32f6a2 (FUN_0110f6a2), 0x14fbd9 (FUN_00f2fbd9)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: mov:14, push:9, call:5, and:5, test:4, je:3, cmp:3, add:3, pop:3, xor:2, jne:1, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xf2fbd9, 0xf2fe06, 0xf2fe06, 0xf2fdea, 0xf2fdda, 0xf2fe06, 0xdeae50, 0xf2fdf6

## Supported behavioral claims
This body a 58-instruction body over 165 retained bytes with 0 observed direct callers. Mnemonic profile: mov:14, push:9, call:5, and:5, test:4, je:3, cmp:3, add:3. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x14fbd9 (FUN_00f2fbd9), 0xae50 (FUN_00deae50), 0x32f6a2 (FUN_0110f6a2), 0x14fbd9 (FUN_00f2fbd9). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14fdb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 58 instructions)
```asm
00f2fdb0 push ebp
00f2fdb1 mov ebp esp
00f2fdb3 push ecx
00f2fdb4 push ebx
00f2fdb5 push esi
00f2fdb6 push edi
00f2fdb7 mov ebx ecx
00f2fdb9 mov dword ptr [ebp - 4] 0x1513e30
00f2fdc0 xor edi edi
00f2fdc2 mov esi 0x1573e3c
00f2fdc7 push edi
00f2fdc8 mov ecx ebx
00f2fdca call 0xf2fbd9
00f2fdcf test esi esi
00f2fdd1 je 0xf2fe06
00f2fdd3 mov eax dword ptr [esi + 0x10]
00f2fdd6 test eax eax
00f2fdd8 je 0xf2fe06
00f2fdda mov eax dword ptr [esi + 4]
00f2fddd mov ecx dword ptr [eax + 0xc]
00f2fde0 test ecx ecx
00f2fde2 je 0xf2fdea
00f2fde4 mov eax dword ptr [ecx]
00f2fde6 push 1
00f2fde8 call dword ptr [eax]
00f2fdea cmp dword ptr [esi + 0x10] 0
00f2fdee jne 0xf2fdda
00f2fdf0 xor eax eax
00f2fdf2 test eax eax
00f2fdf4 jle 0xf2fe06
00f2fdf6 push dword ptr [esi + 4]
00f2fdf9 mov ecx esi
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
