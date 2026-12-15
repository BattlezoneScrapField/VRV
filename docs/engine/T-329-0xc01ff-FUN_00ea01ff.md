# FUN_00ea01ff (0xc01ff)

- Ticket: T-329
- RVA: `0xc01ff` / VA: `0xea01ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 177 bytes, decoded 177 bytes, 62 instructions
- Body SHA256: `1265726628ccd66cbb92f9a79ea5452aa86e705fda4a52b8148e2fca84c1eec6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0xc01ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc01ff.txt`

<!-- procedure-contracts: 0xc01ff -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0xc02f6 (FUN_00ea02f6), 0x32c613 (FUN_0110c613), 0xed64 (FUN_00deed64), 0xc02d2 (FUN_00ea02d2), 0xc0031 (FUN_00ea0031), 0xf00a (FUN_00def00a), 0x739d3 (FUN_00e539d3)
- Direct callers observed (1 total): 0xbfee1 (FUN_00e9fed5)
- Branch census: `{"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:19, push:11, call:10, lea:3, xor:3, cmp:3, je:2, and:2, jle:1, test:1, pop:1, rep stosd:1
- SSE/FPU mnemonics: none
- Stack memory operands: 14
- Image immediates referenced: 0x111dbb1, 0xe53a29, 0xea02f6, 0x1185e00, 0xea02aa, 0x1185e00, 0xea02a1, 0x110c613

## Supported behavioral claims
This body a 62-instruction body over 177 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, push:11, call:10, lea:3, xor:3, cmp:3, je:2, and:2. Branch census: {"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0xc02f6 (FUN_00ea02f6), 0x32c613 (FUN_0110c613), 0xed64 (FUN_00deed64), 0xc02d2 (FUN_00ea02d2), 0xc0031 (FUN_00ea0031). Direct callers (sample): 0xbfee1 (FUN_00e9fed5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc01ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 62 instructions)
```asm
00ea01ff push 0x14
00ea0201 mov eax 0x111dbb1
00ea0206 call 0xe53a29
00ea020b mov ebx ecx
00ea020d call 0xea02f6
00ea0212 mov eax dword ptr [ebx]
00ea0214 lea ecx [ebp - 0x14]
00ea0217 push 0x1185e00
00ea021c push 4
00ea021e push ecx
00ea021f mov ecx ebx
00ea0221 call dword ptr [eax + 0x94]
00ea0227 xor edi edi
00ea0229 mov dword ptr [ebp - 0x1c] edi
00ea022c cmp dword ptr [ebp - 0x14] edi
00ea022f jle 0xea02aa
00ea0231 mov eax dword ptr [ebx]
00ea0233 lea ecx [ebp - 0x18]
00ea0236 push 0x1185e00
00ea023b push 4
00ea023d push ecx
00ea023e mov ecx ebx
00ea0240 call dword ptr [eax + 0x60]
00ea0243 cmp dword ptr [ebp - 0x18] 0
00ea0247 je 0xea02a1
00ea0249 push 0x24
00ea024b mov ecx 0x14ad310
00ea0250 call 0x110c613
00ea0255 mov edx eax
00ea0257 mov dword ptr [ebp - 0x20] edx
00ea025a and dword ptr [ebp - 4] 0
00ea025e test edx edx
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
