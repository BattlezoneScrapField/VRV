# FUN_00dec9b0 (0xc9b0)

- Ticket: T-336
- RVA: `0xc9b0` / VA: `0xdec9b0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 18 instructions
- Body SHA256: `fb2356504c25dcb854737c0e3dbd8f484842ed472215150c7f5ea56c763f646f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xc9b0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc9b0.txt`

<!-- procedure-contracts: 0xc9b0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (6 total): 0xc9ea (FUN_00dec9d6), 0xc1bbe (FUN_00ea1a7f), 0xca4af (FUN_00eaa489), 0xcae0b (FUN_00eaab6a), 0x155fce (FUN_00f35e90), 0x16256b (FUN_00f4245c)
- Branch census: `{"jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:5, push:2, test:2, je:2, xor:2, pop:2, inc:1, shl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdec9cd, 0xdec9cf

## Supported behavioral claims
This body a 18-instruction body over 38 retained bytes with 6 observed direct callers. Mnemonic profile: mov:5, push:2, test:2, je:2, xor:2, pop:2, inc:1, shl:1. Branch census: {"jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xc9ea (FUN_00dec9d6), 0xc1bbe (FUN_00ea1a7f), 0xca4af (FUN_00eaa489), 0xcae0b (FUN_00eaab6a), 0x155fce (FUN_00f35e90), 0x16256b (FUN_00f4245c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc9b0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00dec9b0 push ebp
00dec9b1 mov ebp esp
00dec9b3 push esi
00dec9b4 mov esi dword ptr [ecx + 0x49c]
00dec9ba test esi esi
00dec9bc je 0xdec9cd
00dec9be mov ecx dword ptr [ebp + 8]
00dec9c1 xor edx edx
00dec9c3 inc edx
00dec9c4 mov eax edx
00dec9c6 shl eax cl
00dec9c8 test dword ptr [esi + 0x14] eax
00dec9cb je 0xdec9cf
00dec9cd xor dl dl
00dec9cf mov al dl
00dec9d1 pop esi
00dec9d2 pop ebp
00dec9d3 ret 4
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
