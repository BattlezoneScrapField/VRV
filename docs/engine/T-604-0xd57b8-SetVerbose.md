# SetVerbose (0xd57b8)

- Ticket: T-604
- RVA: `0xd57b8` / VA: `0xeb57b8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 14 instructions
- Body SHA256: `e0cca42abedd5026d2762c22476a9df9f7971d37345ac82c19604955f88e9f5c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd57b8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd57b8.txt`

<!-- procedure-contracts: 0xd57b8 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:1, call:1, test:1, je:1, movzx:1, and:1, shl:1, or:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf36c88, 0xeb57e2

## Supported behavioral claims
A 14-instruction body over 44 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:1, call:1, test:1, je:1, movzx:1, and:1, shl:1, or:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd57b8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb57b8 push ebp
00eb57b9 mov ebp esp
00eb57bb mov ecx dword ptr [ebp + 8]
00eb57be call 0xf36c88
00eb57c3 test eax eax
00eb57c5 je 0xeb57e2
00eb57c7 mov ecx dword ptr [eax + 0x46c]
00eb57cd movzx edx byte ptr [ebp + 0xc]
00eb57d1 and ecx 0xffffbfff
00eb57d7 shl edx 0xe
00eb57da or edx ecx
00eb57dc mov dword ptr [eax + 0x46c] edx
00eb57e2 pop ebp
00eb57e3 ret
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
