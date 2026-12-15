# FlagSteal (0xd5538)

- Ticket: T-331
- RVA: `0xd5538` / VA: `0xeb5538`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 223 bytes, decoded 223 bytes, 65 instructions
- Body SHA256: `3fe873f614c66bb91bb804ab319d6f34a08cb80e57cbe0396cbb88f25003af1c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd5538.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5538.txt`

<!-- procedure-contracts: 0xd5538 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x2256d5 (FUN_010056d5), 0x155399 (FUN_00f35399), 0x10a9e (FUN_00df0a9e), 0x182705 (FUN_00f62705), 0x1d5e2c (FUN_00fb5e2c), 0x10844 (FUN_00df0844)
- Direct callers observed (1 total): 0x14e952 (FUN_00f2e8e2)
- Branch census: `{"calls_direct": 10, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:16, push:11, call:10, pop:4, cmp:3, je:3, sub:2, xor:2, jne:2, test:2, movss:2, add:2
- SSE/FPU mnemonics: movss
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0x123d730, 0xeb5609, 0xf36c88, 0xf36c88, 0xeb5609, 0xeb5609, 0xeb55a9

## Supported behavioral claims
This body a 65-instruction body over 223 retained bytes with 1 observed direct callers. Mnemonic profile: mov:16, push:11, call:10, pop:4, cmp:3, je:3, sub:2, xor:2. Branch census: {"calls_direct": 10, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x2256d5 (FUN_010056d5), 0x155399 (FUN_00f35399), 0x10a9e (FUN_00df0a9e), 0x182705 (FUN_00f62705). Direct callers (sample): 0x14e952 (FUN_00f2e8e2). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd5538; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00eb5538 push ebp
00eb5539 mov ebp esp
00eb553b sub esp 0x404
00eb5541 mov eax dword ptr [0x123c034]
00eb5546 xor eax ebp
00eb5548 mov dword ptr [ebp - 4] eax
00eb554b cmp dword ptr [0x123d730] 0
00eb5552 mov ecx dword ptr [ebp + 8]
00eb5555 push esi
00eb5556 push edi
00eb5557 mov edi dword ptr [ebp + 0xc]
00eb555a jne 0xeb5609
00eb5560 call 0xf36c88
00eb5565 mov ecx edi
00eb5567 mov esi eax
00eb5569 call 0xf36c88
00eb556e mov edi eax
00eb5570 test esi esi
00eb5572 je 0xeb5609
00eb5578 test edi edi
00eb557a je 0xeb5609
00eb5580 cmp edi dword ptr [0x126d8c8]
00eb5586 jne 0xeb55a9
00eb5588 movss xmm1 dword ptr [0x11fd520]
00eb5590 movss xmm0 dword ptr [0x11fd27c]
00eb5598 push ecx
00eb5599 mov eax esp
00eb559b mov dword ptr [eax] 0xff00
00eb55a1 call 0x10056d5
00eb55a6 add esp 4
00eb55a9 push -1
00eb55ab mov ecx edi
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
