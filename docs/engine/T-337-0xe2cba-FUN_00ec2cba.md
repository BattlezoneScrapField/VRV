# FUN_00ec2cba (0xe2cba)

- Ticket: T-337
- RVA: `0xe2cba` / VA: `0xec2cba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 15 instructions
- Body SHA256: `2032531f26ad1a29ff25549918546296bb540dc812863fbf14eb3eacb8de80b8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xe2cba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe2cba.txt`

<!-- procedure-contracts: 0xe2cba -->

## Observed static contract
- Direct callees observed: 0xe6bc0 (FUN_00ec6bc0)
- Direct callers observed (1 total): 0xe4d14 (FUN_00ec4cd4)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xec6bc0, 0x118f49c

## Supported behavioral claims
This body a 15-instruction body over 44 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:5, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6bc0 (FUN_00ec6bc0). Direct callers (sample): 0xe4d14 (FUN_00ec4cd4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe2cba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00ec2cba push ebp
00ec2cbb mov ebp esp
00ec2cbd push ecx
00ec2cbe push esi
00ec2cbf push dword ptr [ebp + 0xc]
00ec2cc2 mov esi ecx
00ec2cc4 push dword ptr [ebp + 8]
00ec2cc7 mov dword ptr [ebp - 4] esi
00ec2cca call 0xec6bc0
00ec2ccf mov dword ptr [esi] 0x118f49c
00ec2cd5 mov eax esi
00ec2cd7 mov dword ptr [esi + 0x11c] 6
00ec2ce1 pop esi
00ec2ce2 leave
00ec2ce3 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
