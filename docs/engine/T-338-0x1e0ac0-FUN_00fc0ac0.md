# FUN_00fc0ac0 (0x1e0ac0)

- Ticket: T-338
- RVA: `0x1e0ac0` / VA: `0xfc0ac0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 28 instructions
- Body SHA256: `afe1026fbf5489de1c652e88674de6bbbf4b01f57117faee68d02bc46f23e327`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1e0ac0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e0ac0.txt`

<!-- procedure-contracts: 0x1e0ac0 -->

## Observed static contract
- Direct callees observed: 0x27ea7 (FUN_00e07ea7)
- Direct callers observed (1 total): 0x1dcb4f (FUN_00fbcb1d)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, cmp:4, push:3, lea:2, je:2, xor:2, pop:2, shl:1, jbe:1, inc:1, add:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfc0aee, 0xfc0aee, 0xfc0af5, 0xfc0ae1, 0xe07ea7, 0xfc0af0

## Supported behavioral claims
This body a 28-instruction body over 66 retained bytes with 1 observed direct callers. Mnemonic profile: mov:5, cmp:4, push:3, lea:2, je:2, xor:2, pop:2, shl:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x27ea7 (FUN_00e07ea7). Direct callers (sample): 0x1dcb4f (FUN_00fbcb1d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e0ac0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00fc0ac0 push ebp
00fc0ac1 mov ebp esp
00fc0ac3 mov edx dword ptr [ebp + 8]
00fc0ac6 shl edx 5
00fc0ac9 push esi
00fc0aca lea esi [edx + ecx]
00fc0acd cmp dword ptr [esi + 0x34] 0
00fc0ad1 je 0xfc0aee
00fc0ad3 xor eax eax
00fc0ad5 cmp dword ptr [esi + 0x34] eax
00fc0ad8 jbe 0xfc0aee
00fc0ada mov ecx dword ptr [edx + ecx + 0x3c]
00fc0ade mov edx dword ptr [ebp + 0xc]
00fc0ae1 cmp dword ptr [ecx] edx
00fc0ae3 je 0xfc0af5
00fc0ae5 inc eax
00fc0ae6 add ecx 8
00fc0ae9 cmp eax dword ptr [esi + 0x34]
00fc0aec jb 0xfc0ae1
00fc0aee xor al al
00fc0af0 pop esi
00fc0af1 pop ebp
00fc0af2 ret 8
00fc0af5 push eax
00fc0af6 lea ecx [esi + 0x34]
00fc0af9 call 0xe07ea7
00fc0afe mov al 1
00fc0b00 jmp 0xfc0af0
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
