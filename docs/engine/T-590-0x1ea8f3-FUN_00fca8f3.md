# FUN_00fca8f3 (0x1ea8f3)

- Ticket: T-590
- RVA: `0x1ea8f3` / VA: `0xfca8f3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 10 instructions
- Body SHA256: `88c96475d06e0e18e7b1191965af760304a65276a1787204c0bcde02987bbb8b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-590-0x1ea8f3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea8f3.txt`

<!-- procedure-contracts: 0x1ea8f3 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1c7c8b (unnamed), 0x1e9a27 (FUN_00fc9a00), 0x1e9b5b (FUN_00fc9a00)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:3, cmp:1, jne:1, test:1, je:1, push:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfca914, 0xfca914

## Supported behavioral claims
A 10-instruction body over 34 retained bytes with 3 observed direct callers. Mnemonic profile: mov:3, cmp:1, jne:1, test:1, je:1, push:1, call:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1c7c8b (unnamed), 0x1e9a27 (FUN_00fc9a00), 0x1e9b5b (FUN_00fc9a00). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea8f3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00fca8f3 cmp byte ptr [0x12a1a7f] 0
00fca8fa jne 0xfca914
00fca8fc mov ecx dword ptr [0x129a974]
00fca902 mov byte ptr [0x12a1a7f] 0
00fca909 test ecx ecx
00fca90b je 0xfca914
00fca90d mov eax dword ptr [ecx]
00fca90f push 1
00fca911 call dword ptr [eax + 0x38]
00fca914 ret
```

## Acceptance
The per-RVA result in [acceptance-t590.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t590.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-590` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
