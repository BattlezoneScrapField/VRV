# FUN_00deae50 (0xae50)

- Ticket: T-379
- RVA: `0xae50` / VA: `0xdeae50`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 64 bytes, decoded 64 bytes, 27 instructions
- Body SHA256: `1c2dd8d4da116b9321a48fce7ebb9add0d93ffd6e784f8d342c59342ef19c902`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0xae50.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xae50.txt`

<!-- procedure-contracts: 0xae50 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (38 total): 0x19e17 (unnamed), 0x3cc12 (FUN_00e1cbce), 0xa072f (FUN_00e806dd), 0xa158b (FUN_00e8155d), 0xa1691 (FUN_00e8163f), 0xa1777 (FUN_00e81739), 0xa18fc (FUN_00e818e9), 0x135377 (FUN_00f1535a)
- Branch census: `{"jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:12, cmp:4, je:3, push:2, pop:2, jne:1, xor:1, dec:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeae8c, 0xdeae8b, 0xdeae8b, 0xdeae8b

## Supported behavioral claims
This body a 27-instruction body over 64 retained bytes with 38 observed direct callers. Mnemonic profile: mov:12, cmp:4, je:3, push:2, pop:2, jne:1, xor:1, dec:1, ret:1. Branch census: {"jumps_conditional": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x19e17 (unnamed), 0x3cc12 (FUN_00e1cbce), 0xa072f (FUN_00e806dd), 0xa158b (FUN_00e8155d), 0xa1691 (FUN_00e8163f), 0xa1777 (FUN_00e81739). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xae50; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00deae50 push ebp
00deae51 mov ebp esp
00deae53 mov edx dword ptr [ebp + 8]
00deae56 cmp dword ptr [edx] ecx
00deae58 jne 0xdeae8c
00deae5a push esi
00deae5b xor esi esi
00deae5d cmp dword ptr [edx + 8] esi
00deae60 je 0xdeae8b
00deae62 cmp dword ptr [edx + 4] esi
00deae65 je 0xdeae8b
00deae67 cmp edx ecx
00deae69 je 0xdeae8b
00deae6b dec dword ptr [ecx + 0x10]
00deae6e mov ecx dword ptr [edx + 4]
00deae71 mov eax dword ptr [edx + 8]
00deae74 mov dword ptr [edx] esi
00deae76 mov dword ptr [edx + 0xc] esi
00deae79 mov dword ptr [ecx + 8] eax
00deae7c mov ecx dword ptr [edx + 8]
00deae7f mov eax dword ptr [edx + 4]
00deae82 mov dword ptr [ecx + 4] eax
00deae85 mov dword ptr [edx + 8] esi
00deae88 mov dword ptr [edx + 4] esi
00deae8b pop esi
00deae8c pop ebp
00deae8d ret 4
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
