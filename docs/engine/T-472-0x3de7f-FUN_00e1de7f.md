# FUN_00e1de7f (0x3de7f)

- Ticket: T-472
- RVA: `0x3de7f` / VA: `0xe1de7f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 9 instructions
- Body SHA256: `c371e8a64c01b0108f598fc97681b9ce7c47599856d1012aa4a5341c870428f2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-472-0x3de7f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3de7f.txt`

<!-- procedure-contracts: 0x3de7f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x252ddf (FUN_01032890), 0x26f4a7 (FUN_0104f340), 0x27081d (FUN_0105079b)
- Branch census: `{"jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: movss:2, ret:2, shl:1, movzx:1, test:1, je:1, imul:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 0
- Image immediates referenced: 0xe1de9a, 0x11c5010

## Supported behavioral claims
A 9-instruction body over 36 retained bytes with 3 observed direct callers. Mnemonic profile: movss:2, ret:2, shl:1, movzx:1, test:1, je:1, imul:1. Branch census: {"jumps_conditional": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x252ddf (FUN_01032890), 0x26f4a7 (FUN_0104f340), 0x27081d (FUN_0105079b). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x3de7f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00e1de7f shl edx 8
00e1de82 movzx eax byte ptr [edx + ecx + 0x13bb580]
00e1de8a test eax eax
00e1de8c je 0xe1de9a
00e1de8e imul eax eax 0x70
00e1de91 movss xmm0 dword ptr [eax + 0x65edb80]
00e1de99 ret
00e1de9a movss xmm0 dword ptr [0x11c5010]
00e1dea2 ret
```

## Acceptance
The per-RVA result in [acceptance-t472.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t472.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-472` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
