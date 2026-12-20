# IsIdle (0xd572c)

- Ticket: T-604
- RVA: `0xd572c` / VA: `0xeb572c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 21 instructions
- Body SHA256: `9fa4270c814b8cbb44eee578ffeb6535ada8e53601c131a7fa23d3bd818fe6fa`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd572c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd572c.txt`

<!-- procedure-contracts: 0xd572c -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 5, "returns": 2}`
- Mnemonic profile: jne:4, mov:3, cmp:3, test:2, xor:2, pop:2, ret:2, push:1, call:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb5762, 0xeb5762, 0xeb5762, 0xeb5762, 0xeb5762

## Supported behavioral claims
A 21-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: jne:4, mov:3, cmp:3, test:2, xor:2, pop:2, ret:2, push:1, call:1, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 5, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd572c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eb572c push ebp
00eb572d mov ebp esp
00eb572f mov ecx dword ptr [ebp + 8]
00eb5732 call 0xf36c88
00eb5737 test eax eax
00eb5739 je 0xeb5762
00eb573b test byte ptr [eax + 0x2e8] 0xc0
00eb5742 jne 0xeb5762
00eb5744 xor ecx ecx
00eb5746 cmp dword ptr [eax + 0x440] ecx
00eb574c jne 0xeb5762
00eb574e cmp dword ptr [eax + 0x458] ecx
00eb5754 jne 0xeb5762
00eb5756 cmp dword ptr [eax + 0x43c] ecx
00eb575c jne 0xeb5762
00eb575e mov al 1
00eb5760 pop ebp
00eb5761 ret
00eb5762 xor al al
00eb5764 pop ebp
00eb5765 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
