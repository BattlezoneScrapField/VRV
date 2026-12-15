# FUN_00f2acb1 (0x14acb1)

- Ticket: T-338
- RVA: `0x14acb1` / VA: `0xf2acb1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 98 bytes, decoded 98 bytes, 42 instructions
- Body SHA256: `d42e7a2c4829648bfb5025665cd1dc11f5dccd2009b4140ebdbedd21b1547891`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x14acb1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14acb1.txt`

<!-- procedure-contracts: 0x14acb1 -->

## Observed static contract
- Direct callees observed: 0x14ac93 (FUN_00f2ac93), 0xae50 (FUN_00deae50)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: mov:8, push:6, test:4, call:3, je:3, cmp:3, pop:3, xor:2, lea:2, jne:1, jle:1, jg:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf2ac93, 0xf2acfa, 0xf2acfa, 0xf2acde, 0xf2acce, 0xf2acfa, 0xdeae50, 0xf2acea

## Supported behavioral claims
This body a 42-instruction body over 98 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:6, test:4, call:3, je:3, cmp:3, pop:3, xor:2. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x14ac93 (FUN_00f2ac93), 0xae50 (FUN_00deae50). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14acb1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00f2acb1 push ebx
00f2acb2 mov ebx ecx
00f2acb4 push esi
00f2acb5 push edi
00f2acb6 xor edi edi
00f2acb8 lea esi [ebx + 8]
00f2acbb push edi
00f2acbc mov ecx ebx
00f2acbe call 0xf2ac93
00f2acc3 test esi esi
00f2acc5 je 0xf2acfa
00f2acc7 mov eax dword ptr [esi + 0x10]
00f2acca test eax eax
00f2accc je 0xf2acfa
00f2acce mov eax dword ptr [esi + 4]
00f2acd1 mov ecx dword ptr [eax + 0xc]
00f2acd4 test ecx ecx
00f2acd6 je 0xf2acde
00f2acd8 mov eax dword ptr [ecx]
00f2acda push 1
00f2acdc call dword ptr [eax]
00f2acde cmp dword ptr [esi + 0x10] 0
00f2ace2 jne 0xf2acce
00f2ace4 xor eax eax
00f2ace6 test eax eax
00f2ace8 jle 0xf2acfa
00f2acea push dword ptr [esi + 4]
00f2aced mov ecx esi
00f2acef call 0xdeae50
00f2acf4 cmp dword ptr [esi + 0x10] 0
00f2acf8 jg 0xf2acea
00f2acfa inc edi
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
