# IsTeamAllied (0xd2ee7)

- Ticket: T-604
- RVA: `0xd2ee7` / VA: `0xeb2ee7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 21 instructions
- Body SHA256: `bef30535f87e6ff8b890ac17f7d074dcd74294a696231c7d48cdbe506f2500e3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2ee7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2ee7.txt`

<!-- procedure-contracts: 0xd2ee7 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1bcf81 (FUN_00f9cc5f), 0x1c3ced (FUN_00fa3b51), 0x1c40a0 (FUN_00fa3d3f)
- Branch census: `{"jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:4, cmp:2, ja:2, test:2, xor:2, pop:2, ret:2, push:1, je:1, inc:1, shl:1, setne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb2f12, 0xeb2f12, 0xeb2f12

## Supported behavioral claims
A 21-instruction body over 47 retained bytes with 3 observed direct callers. Mnemonic profile: mov:4, cmp:2, ja:2, test:2, xor:2, pop:2, ret:2, push:1, je:1, inc:1, shl:1, setne:1. Branch census: {"jumps_conditional": 3, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x1bcf81 (FUN_00f9cc5f), 0x1c3ced (FUN_00fa3b51), 0x1c40a0 (FUN_00fa3d3f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2ee7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eb2ee7 push ebp
00eb2ee8 mov ebp esp
00eb2eea mov eax dword ptr [ebp + 8]
00eb2eed mov ecx dword ptr [ebp + 0xc]
00eb2ef0 cmp eax 0xf
00eb2ef3 ja 0xeb2f12
00eb2ef5 cmp ecx 0xf
00eb2ef8 ja 0xeb2f12
00eb2efa mov edx dword ptr [eax*4 + 0x126d940]
00eb2f01 test edx edx
00eb2f03 je 0xeb2f12
00eb2f05 xor eax eax
00eb2f07 inc eax
00eb2f08 shl eax cl
00eb2f0a test dword ptr [edx + 0x14] eax
00eb2f0d setne al
00eb2f10 pop ebp
00eb2f11 ret
00eb2f12 xor al al
00eb2f14 pop ebp
00eb2f15 ret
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
