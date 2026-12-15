# SetMaxPower (0xd2fee)

- Ticket: T-338
- RVA: `0xd2fee` / VA: `0xeb2fee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 14 instructions
- Body SHA256: `8995727cd0e80e17007fe6a976d0e28dc2312b5096da75d00aa1943196b5b130`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd2fee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2fee.txt`

<!-- procedure-contracts: 0xd2fee -->

## Observed static contract
- Direct callees observed: 0x18275c (FUN_00f6275c)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, cmp:1, ja:1, jmp:1, xor:1, test:1, je:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb3002, 0xeb3004, 0xeb3010, 0xf6275c

## Supported behavioral claims
This body a 14-instruction body over 36 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, cmp:1, ja:1, jmp:1, xor:1, test:1, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x18275c (FUN_00f6275c). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2fee; no runtime behavior is claimed.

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
00eb2fee push ebp
00eb2fef mov ebp esp
00eb2ff1 mov ecx dword ptr [ebp + 8]
00eb2ff4 cmp ecx 0xf
00eb2ff7 ja 0xeb3002
00eb2ff9 mov ecx dword ptr [ecx*4 + 0x126d940]
00eb3000 jmp 0xeb3004
00eb3002 xor ecx ecx
00eb3004 test ecx ecx
00eb3006 je 0xeb3010
00eb3008 push dword ptr [ebp + 0xc]
00eb300b call 0xf6275c
00eb3010 pop ebp
00eb3011 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
