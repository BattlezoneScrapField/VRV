# IsPerson (0xd99f6)

- Ticket: T-605
- RVA: `0xd99f6` / VA: `0xeb99f6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 13 instructions
- Body SHA256: `78c8f7672e90511a3a35d8cb32573e9cf9dba8f91b530dad74b31fad6f0b0c03`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd99f6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd99f6.txt`

<!-- procedure-contracts: 0xd99f6 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, je:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb9a10

## Supported behavioral claims
A 13-instruction body over 30 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, je:1, jmp:1, xor:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd99f6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00eb99f6 push ebp
00eb99f7 mov ebp esp
00eb99f9 mov ecx dword ptr [ebp + 8]
00eb99fc call 0xf36c88
00eb9a01 test eax eax
00eb9a03 je 0xeb9a10
00eb9a05 mov edx dword ptr [eax]
00eb9a07 mov ecx eax
00eb9a09 pop ebp
00eb9a0a jmp dword ptr [edx + 0xd4]
00eb9a10 xor al al
00eb9a12 pop ebp
00eb9a13 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
