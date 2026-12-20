# GetKills (0xd5f26)

- Ticket: T-605
- RVA: `0xd5f26` / VA: `0xeb5f26`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 11 instructions
- Body SHA256: `93dc859dcd33c8a01c5a00210ba32edd59466fd3f1a8b8455ddf78f8af773154`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5f26.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5f26.txt`

<!-- procedure-contracts: 0xd5f26 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, pop:2, push:1, call:1, test:1, jne:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb5f37, 0xfb5ec1

## Supported behavioral claims
A 11-instruction body over 29 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, push:1, call:1, test:1, jne:1, ret:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5f26; no runtime behavior is claimed.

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
00eb5f26 push ebp
00eb5f27 mov ebp esp
00eb5f29 mov ecx dword ptr [ebp + 8]
00eb5f2c call 0xf36c88
00eb5f31 test eax eax
00eb5f33 jne 0xeb5f37
00eb5f35 pop ebp
00eb5f36 ret
00eb5f37 mov ecx dword ptr [eax + 0x420]
00eb5f3d pop ebp
00eb5f3e jmp 0xfb5ec1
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
