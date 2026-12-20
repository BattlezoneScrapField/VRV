# MaskEmitter (0xd5993)

- Ticket: T-604
- RVA: `0xd5993` / VA: `0xeb5993`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 13 instructions
- Body SHA256: `cc95237935e342ad13f3171765b709b123a19307a04a50f7c67f5bd9af2e9e85`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd5993.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5993.txt`

<!-- procedure-contracts: 0xd5993 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x1554b3 (FUN_00f354b3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:2, call:2, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf36c88, 0xeb59b3, 0xf354b3

## Supported behavioral claims
A 13-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:2, call:2, test:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x1554b3 (FUN_00f354b3). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5993; no runtime behavior is claimed.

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
00eb5993 push ebp
00eb5994 mov ebp esp
00eb5996 mov ecx dword ptr [ebp + 8]
00eb5999 call 0xf36c88
00eb599e test eax eax
00eb59a0 je 0xeb59b3
00eb59a2 mov ecx dword ptr [ebp + 0xc]
00eb59a5 mov dword ptr [eax + 0x4b0] ecx
00eb59ab push ecx
00eb59ac mov ecx eax
00eb59ae call 0xf354b3
00eb59b3 pop ebp
00eb59b4 ret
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
