# FUN_00fabb2e (0x1cbb2e)

- Ticket: T-329
- RVA: `0x1cbb2e` / VA: `0xfabb2e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 246 bytes, decoded 246 bytes, 80 instructions
- Body SHA256: `a135911aa151d6c4c38c1180e9acea304e200020b6029ff60815b8a95c7b1a1f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1cbb2e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cbb2e.txt`

<!-- procedure-contracts: 0x1cbb2e -->

## Observed static contract
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x33344a (FUN_0111344a), 0x33344a (FUN_0111344a), 0x217b9b (FUN_00ff7b9b), 0x3341ea (FUN_011141ea)
- Direct callers observed (1 total): 0x1df63e (FUN_00fbf4dd)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 8, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:18, mov:17, call:9, pop:7, cmp:5, test:3, jge:3, lea:3, shl:2, add:2, jl:2, jne:2
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xfabc21, 0xfabc21, 0xfabba4, 0x111344a, 0x111426b, 0x111344a, 0x1114225, 0xfabb66

## Supported behavioral claims
This body a 80-instruction body over 246 retained bytes with 1 observed direct callers. Mnemonic profile: push:18, mov:17, call:9, pop:7, cmp:5, test:3, jge:3, lea:3. Branch census: {"calls_direct": 9, "jumps_conditional": 8, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x33344a (FUN_0111344a), 0x33344a (FUN_0111344a). Direct callers (sample): 0x1df63e (FUN_00fbf4dd). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cbb2e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 80 instructions)
```asm
00fabb2e push ebp
00fabb2f mov ebp esp
00fabb31 push ecx
00fabb32 push ecx
00fabb33 push esi
00fabb34 mov esi ecx
00fabb36 test esi esi
00fabb38 js 0xfabc21
00fabb3e mov eax dword ptr [0x129aa58]
00fabb43 dec eax
00fabb44 cmp esi eax
00fabb46 jge 0xfabc21
00fabb4c lea eax [esi + 8]
00fabb4f mov byte ptr [0x129a612] 1
00fabb56 shl eax 4
00fabb59 push edi
00fabb5a cmp eax 0x170
00fabb5f jge 0xfabba4
00fabb61 mov edi eax
00fabb63 shl edi 2
00fabb66 push dword ptr [edi + 0x129b950]
00fabb6c call 0x111344a
00fabb71 pop ecx
00fabb72 mov ecx eax
00fabb74 call 0x111426b
00fabb79 push eax
00fabb7a push dword ptr [edi + 0x129b910]
00fabb80 call 0x111344a
00fabb85 pop ecx
00fabb86 mov ecx eax
00fabb88 call 0x1114225
00fabb8d mov eax dword ptr [edi + 0x129b350]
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
