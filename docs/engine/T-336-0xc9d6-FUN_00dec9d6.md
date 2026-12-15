# FUN_00dec9d6 (0xc9d6)

- Ticket: T-336
- RVA: `0xc9d6` / VA: `0xdec9d6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 16 instructions
- Body SHA256: `fcf12354e6e6231e72ed476a6ee51418a787721a4fc8bd4b1f4e238711a22ad3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xc9d6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc9d6.txt`

<!-- procedure-contracts: 0xc9d6 -->

## Observed static contract
- Direct callees observed: 0xc9b0 (FUN_00dec9b0)
- Direct callers observed (36 total): 0xa35ee (FUN_00e8344a), 0xa891f (FUN_00e887f7), 0xa9110 (FUN_00e88e22), 0xa9891 (FUN_00e8975d), 0xaa235 (FUN_00e8a1d5), 0xab17a (FUN_00e8affe), 0xab805 (unnamed), 0xb9e26 (FUN_00e99ddd)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, test:2, je:2, and:1, call:1, jmp:1, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdec9f7, 0xdec9b0, 0xdec9f7, 0xdec9f9

## Supported behavioral claims
This body a 16-instruction body over 39 retained bytes with 36 observed direct callers. Mnemonic profile: mov:4, push:2, test:2, je:2, and:1, call:1, jmp:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc9b0 (FUN_00dec9b0). Direct callers (sample): 0xa35ee (FUN_00e8344a), 0xa891f (FUN_00e887f7), 0xa9110 (FUN_00e88e22), 0xa9891 (FUN_00e8975d), 0xaa235 (FUN_00e8a1d5), 0xab17a (FUN_00e8affe). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc9d6; no runtime behavior is claimed.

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
00dec9d6 push ebp
00dec9d7 mov ebp esp
00dec9d9 mov eax dword ptr [ebp + 8]
00dec9dc test eax eax
00dec9de je 0xdec9f7
00dec9e0 mov eax dword ptr [eax + 0x2e8]
00dec9e6 and eax 0xf
00dec9e9 push eax
00dec9ea call 0xdec9b0
00dec9ef test al al
00dec9f1 je 0xdec9f7
00dec9f3 mov al 1
00dec9f5 jmp 0xdec9f9
00dec9f7 xor al al
00dec9f9 pop ebp
00dec9fa ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
