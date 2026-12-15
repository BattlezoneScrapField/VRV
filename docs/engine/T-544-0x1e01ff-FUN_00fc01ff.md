# FUN_00fc01ff (0x1e01ff)

- Ticket: T-544
- RVA: `0x1e01ff` / VA: `0xfc01ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 21 instructions
- Body SHA256: `1d5431e7099ab82cc7f8e5f405c69355b9610ac8eb796781f1cc60ebbf1dfe01`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-544-0x1e01ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e01ff.txt`

<!-- procedure-contracts: 0x1e01ff -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x1bcd7f (FUN_00f9cc5f), 0x1bcd8c (FUN_00f9cc5f), 0x1c3df3 (FUN_00fa3d3f), 0x1c3e04 (FUN_00fa3d3f)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, cmp:2, pop:2, xor:1, test:1, jle:1, lea:1, je:1, inc:1, add:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc0225, 0xfc022b, 0xfc0216, 0xfc0228

## Supported behavioral claims
A 21-instruction body over 55 retained bytes with 4 observed direct callers. Mnemonic profile: mov:3, push:2, cmp:2, pop:2, xor:1, test:1, jle:1, lea:1, je:1, inc:1, add:1, jl:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1bcd7f (FUN_00f9cc5f), 0x1bcd8c (FUN_00f9cc5f), 0x1c3df3 (FUN_00fa3d3f), 0x1c3e04 (FUN_00fa3d3f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e01ff; no runtime behavior is claimed.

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
00fc01ff push esi
00fc0200 mov esi dword ptr [0x129aa58]
00fc0206 xor eax eax
00fc0208 push edi
00fc0209 test esi esi
00fc020b jle 0xfc0225
00fc020d mov edi dword ptr [0x129aa54]
00fc0213 lea edx [edi + 0x11]
00fc0216 cmp byte ptr [edx] cl
00fc0218 je 0xfc022b
00fc021a inc eax
00fc021b add edx 0xf70
00fc0221 cmp eax esi
00fc0223 jl 0xfc0216
00fc0225 or eax 0xffffffff
00fc0228 pop edi
00fc0229 pop esi
00fc022a ret
00fc022b imul eax eax 0xf70
00fc0231 mov eax dword ptr [eax + edi]
00fc0234 jmp 0xfc0228
```

## Acceptance
The per-RVA result in [acceptance-t544.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t544.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-544` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
