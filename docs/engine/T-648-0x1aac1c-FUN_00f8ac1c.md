# FUN_00f8ac1c (0x1aac1c)

- Ticket: T-648
- RVA: `0x1aac1c` / VA: `0xf8ac1c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 35 instructions
- Body SHA256: `094f94b138a490b21f9ca1401351a03572f531d54f308e4154ddfbe69c04de8f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-648-0x1aac1c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aac1c.txt`

<!-- procedure-contracts: 0x1aac1c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1a4bb3 (FUN_00f849b4)
- Branch census: `{"jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, push:4, pop:4, sub:3, cmp:3, jne:2, je:2, and:2, jmp:1, test:1, cmovl:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf8ac48, 0xf8ac59, 0xf8ac66, 0xf8ac59, 0xf8ac35

## Supported behavioral claims
A 35-instruction body over 88 retained bytes with 1 observed direct caller. Mnemonic profile: mov:10, push:4, pop:4, sub:3, cmp:3, jne:2, je:2, and:2, jmp:1, test:1, cmovl:1, add:1. Branch census: {"jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1a4bb3 (FUN_00f849b4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aac1c; no runtime behavior is claimed.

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
00f8ac1c push ebp
00f8ac1d mov ebp esp
00f8ac1f mov ecx dword ptr [ebp + 8]
00f8ac22 mov edx 0x1607dcc
00f8ac27 push esi
00f8ac28 push edi
00f8ac29 mov esi 0x1607da0
00f8ac2e push 0xb
00f8ac30 sub esi ecx
00f8ac32 sub edx ecx
00f8ac34 pop edi
00f8ac35 cmp dword ptr [esi + ecx] 0
00f8ac39 mov eax dword ptr [ecx]
00f8ac3b jne 0xf8ac48
00f8ac3d mov dword ptr [esi + ecx] eax
00f8ac40 mov eax dword ptr [ecx + 0x2c]
00f8ac43 mov dword ptr [edx + ecx] eax
00f8ac46 jmp 0xf8ac59
00f8ac48 test eax eax
00f8ac4a je 0xf8ac66
00f8ac4c cmp dword ptr [esi + ecx] eax
00f8ac4f je 0xf8ac59
00f8ac51 and dword ptr [esi + ecx] 0
00f8ac55 and dword ptr [edx + ecx] 0
00f8ac59 mov eax dword ptr [ecx + 0x2c]
00f8ac5c cmp dword ptr [edx + ecx] eax
00f8ac5f cmovl eax dword ptr [edx + ecx]
00f8ac63 mov dword ptr [edx + ecx] eax
00f8ac66 add ecx 4
00f8ac69 sub edi 1
00f8ac6c jne 0xf8ac35
00f8ac6e pop edi
```

## Acceptance
The per-RVA result in [acceptance-t648.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t648.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-648` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
