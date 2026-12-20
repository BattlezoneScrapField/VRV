# GetTarget (0xd47b9)

- Ticket: T-604
- RVA: `0xd47b9` / VA: `0xeb47b9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 16 instructions
- Body SHA256: `f3aae517acba4fe5960c3fa1b5b3dddff695f10889125bc3f1b4723337479cb6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd47b9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd47b9.txt`

<!-- procedure-contracts: 0xd47b9 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:4, call:2, test:2, je:2, pop:2, ret:2, push:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb47df, 0xf36c88, 0xeb47df

## Supported behavioral claims
A 16-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, call:2, test:2, je:2, pop:2, ret:2, push:1, xor:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd47b9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00eb47b9 push ebp
00eb47ba mov ebp esp
00eb47bc mov ecx dword ptr [ebp + 8]
00eb47bf call 0xf36c88
00eb47c4 test eax eax
00eb47c6 je 0xeb47df
00eb47c8 mov ecx dword ptr [eax + 0x570]
00eb47ce call 0xf36c88
00eb47d3 test eax eax
00eb47d5 je 0xeb47df
00eb47d7 mov eax dword ptr [eax + 0x2e0]
00eb47dd pop ebp
00eb47de ret
00eb47df xor eax eax
00eb47e1 pop ebp
00eb47e2 ret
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
