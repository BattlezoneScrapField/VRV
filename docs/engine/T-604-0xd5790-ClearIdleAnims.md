# ClearIdleAnims (0xd5790)

- Ticket: T-604
- RVA: `0xd5790` / VA: `0xeb5790`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 14 instructions
- Body SHA256: `9c8c03d950b2bcfd22c66114523b19edd158f83835e411deb3d51048def8d133`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd5790.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5790.txt`

<!-- procedure-contracts: 0xd5790 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, je:1, cmp:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb57b6, 0xeb57b6, 0xf4407a

## Supported behavioral claims
A 14-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, je:1, cmp:1, jne:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5790; no runtime behavior is claimed.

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
00eb5790 push ebp
00eb5791 mov ebp esp
00eb5793 mov ecx dword ptr [ebp + 8]
00eb5796 call 0xf36c88
00eb579b test eax eax
00eb579d je 0xeb57b6
00eb579f mov ecx dword ptr [eax + 0x478]
00eb57a5 cmp dword ptr [ecx + 0x20] 0x414e4d4c
00eb57ac jne 0xeb57b6
00eb57ae mov ecx eax
00eb57b0 pop ebp
00eb57b1 jmp 0xf4407a
00eb57b6 pop ebp
00eb57b7 ret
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
