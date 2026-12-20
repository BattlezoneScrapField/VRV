# SetSkill (0xd5a35)

- Ticket: T-605
- RVA: `0xd5a35` / VA: `0xeb5a35`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 11 instructions
- Body SHA256: `ff445f688622ff3788f8a54e241429da76ec4a3f5325123494172eac6143790d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5a35.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5a35.txt`

<!-- procedure-contracts: 0xd5a35 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x10a78 (FUN_00df0a78)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, call:2, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf36c88, 0xeb5a4e, 0xdf0a78

## Supported behavioral claims
A 11-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, call:2, test:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x10a78 (FUN_00df0a78). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5a35; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00eb5a35 push ebp
00eb5a36 mov ebp esp
00eb5a38 mov ecx dword ptr [ebp + 8]
00eb5a3b call 0xf36c88
00eb5a40 test eax eax
00eb5a42 je 0xeb5a4e
00eb5a44 push dword ptr [ebp + 0xc]
00eb5a47 mov ecx eax
00eb5a49 call 0xdf0a78
00eb5a4e pop ebp
00eb5a4f ret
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
