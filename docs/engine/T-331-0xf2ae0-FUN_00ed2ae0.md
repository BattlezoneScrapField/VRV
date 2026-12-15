# FUN_00ed2ae0 (0xf2ae0)

- Ticket: T-331
- RVA: `0xf2ae0` / VA: `0xed2ae0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 27 instructions
- Body SHA256: `85c32e5089c1fd54f2734f3994aecf2cafd400738a7b3bbf13d08c1b01919c17`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xf2ae0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf2ae0.txt`

<!-- procedure-contracts: 0xf2ae0 -->

## Observed static contract
- Direct callees observed: 0x12533 (FUN_00df2533), 0xf2b25 (FUN_00ed2b25)
- Direct callers observed (1 total): 0xf320a (FUN_00ed314a)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:5, pop:4, je:2, call:2, cmp:2, jmp:2, test:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xed2b06, 0xdf2533, 0xed2b00, 0xed2b22, 0xed2b15, 0xed2af9, 0xed2b25

## Supported behavioral claims
This body a 27-instruction body over 69 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:5, pop:4, je:2, call:2, cmp:2, jmp:2, test:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x12533 (FUN_00df2533), 0xf2b25 (FUN_00ed2b25). Direct callers (sample): 0xf320a (FUN_00ed314a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf2ae0; no runtime behavior is claimed.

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
00ed2ae0 push ebp
00ed2ae1 mov ebp esp
00ed2ae3 push esi
00ed2ae4 mov esi ecx
00ed2ae6 test edx edx
00ed2ae8 je 0xed2b06
00ed2aea mov ecx edx
00ed2aec call 0xdf2533
00ed2af1 cmp esi 0x584b1e4a
00ed2af7 jne 0xed2b00
00ed2af9 mov eax 0x7ffffffe
00ed2afe jmp 0xed2b22
00ed2b00 push 1
00ed2b02 mov ecx eax
00ed2b04 jmp 0xed2b15
00ed2b06 cmp esi 0x584b1e4a
00ed2b0c je 0xed2af9
00ed2b0e push 0
00ed2b10 mov ecx 0x65edb3c
00ed2b15 push dword ptr [ebp + 0xc]
00ed2b18 mov edx dword ptr [ebp + 8]
00ed2b1b call 0xed2b25
00ed2b20 pop ecx
00ed2b21 pop ecx
00ed2b22 pop esi
00ed2b23 pop ebp
00ed2b24 ret
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
