# FUN_00ed30ff (0xf30ff)

- Ticket: T-335
- RVA: `0xf30ff` / VA: `0xed30ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 22 instructions
- Body SHA256: `e704ed3e86fc5e26e283fb8668f4a2a243aca28bea5071ee53de574575b7ba8a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xf30ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf30ff.txt`

<!-- procedure-contracts: 0xf30ff -->

## Observed static contract
- Direct callees observed: 0xf3769 (FUN_00ed3769)
- Direct callers observed (6 total): 0xed404 (FUN_00ecd3eb), 0x11979d (unnamed), 0x119af9 (FUN_00ef9ae7), 0x119bfe (unnamed), 0x11db68 (unnamed), 0x124138 (FUN_00f0368d)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:6, je:3, cmp:2, test:2, and:2, push:1, xor:1, call:1, inc:1, jb:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xed3148, 0xed3148, 0xed3143, 0xed3769, 0xed311a

## Supported behavioral claims
This body a 22-instruction body over 75 retained bytes with 6 observed direct callers. Mnemonic profile: mov:6, je:3, cmp:2, test:2, and:2, push:1, xor:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0xf3769 (FUN_00ed3769). Direct callers (sample): 0xed404 (FUN_00ecd3eb), 0x11979d (unnamed), 0x119af9 (FUN_00ef9ae7), 0x119bfe (unnamed), 0x11db68 (unnamed), 0x124138 (FUN_00f0368d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf30ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00ed30ff cmp byte ptr [0x635524d] 0
00ed3106 push ebx
00ed3107 je 0xed3148
00ed3109 mov eax dword ptr [0x126ac74]
00ed310e xor ebx ebx
00ed3110 mov byte ptr [0x635524d] bl
00ed3116 test eax eax
00ed3118 je 0xed3148
00ed311a mov ecx dword ptr [ebx*4 + 0x126ac90]
00ed3121 mov edx dword ptr [ecx + 0xe0]
00ed3127 test dl 8
00ed312a je 0xed3143
00ed312c and dword ptr [ecx + 0x7c] 0xfffffff7
00ed3130 and edx 0xfffffff7
00ed3133 mov dword ptr [ecx + 0xe0] edx
00ed3139 call 0xed3769
00ed313e mov eax dword ptr [0x126ac74]
00ed3143 inc ebx
00ed3144 cmp ebx eax
00ed3146 jb 0xed311a
00ed3148 pop ebx
00ed3149 ret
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
