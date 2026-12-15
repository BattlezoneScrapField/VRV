# FUN_00f3cce7 (0x15cce7)

- Ticket: T-465
- RVA: `0x15cce7` / VA: `0xf3cce7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 154 bytes, decoded 154 bytes, 52 instructions
- Body SHA256: `5139fe0bdcd8b40b6096f361b804742c93ce5a871f49ed6f85a5f8a48186e0b1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-465-0x15cce7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x15cce7.txt`

<!-- procedure-contracts: 0x15cce7 -->

## Observed static contract
- Direct callees observed: 0x155596 (FUN_00f35596), 0x219b75 (FUN_00ff9b75)
- Direct callers observed (50 total): 0xa31a9 (FUN_00e83170), 0xb8a32 (FUN_00e988fe), 0xb8a9a (FUN_00e988fe), 0xbec00 (FUN_00e9eadb), 0xe9c87 (FUN_00ec9971), 0x107cc6 (unnamed), 0x10bdc7 (FUN_00eebba2), 0x111086 (FUN_00ef1063)
- Branch census: `{"calls_direct": 2, "calls_indirect": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:19, push:8, movups:8, call:5, pop:3, or:2, je:2, and:1, add:1, cmp:1, test:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf3cd46, 0xf35596, 0xf3cd6b, 0xff9b75

## Supported behavioral claims
This body a 52-instruction body over 154 retained bytes with 50 observed direct callers. Mnemonic profile: mov:19, push:8, movups:8, call:5, pop:3, or:2, je:2, and:1, add:1, cmp:1, test:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x155596 (FUN_00f35596), 0x219b75 (FUN_00ff9b75). Direct callers (sample): 0xa31a9 (FUN_00e83170), 0xb8a32 (FUN_00e988fe), 0xb8a9a (FUN_00e988fe), 0xbec00 (FUN_00e9eadb), 0xe9c87 (FUN_00ec9971), 0x107cc6 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x15cce7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00f3cce7 push ebx
00f3cce8 mov ebx esp
00f3ccea push ecx
00f3cceb push ecx
00f3ccec and esp 0xfffffff8
00f3ccef add esp 4
00f3ccf2 push ebp
00f3ccf3 mov ebp dword ptr [ebx + 4]
00f3ccf6 mov dword ptr [esp + 4] ebp
00f3ccfa mov ebp esp
00f3ccfc push ecx
00f3ccfd mov eax dword ptr [ebx + 0x14]
00f3cd00 mov dword ptr [0xb690d3c] eax
00f3cd05 mov eax dword ptr [ecx]
00f3cd07 push esi
00f3cd08 call dword ptr [eax + 4]
00f3cd0b mov ecx dword ptr [ebx + 8]
00f3cd0e mov esi eax
00f3cd10 or dword ptr [esi + 0xfc] 5
00f3cd17 cmp dword ptr [ebx + 0x10] 0
00f3cd1b movups xmm0 xmmword ptr [ecx]
00f3cd1e movups xmmword ptr [esi + 0x50] xmm0
00f3cd22 movups xmm0 xmmword ptr [ecx + 0x10]
00f3cd26 movups xmmword ptr [esi + 0x60] xmm0
00f3cd2a movups xmm0 xmmword ptr [ecx + 0x20]
00f3cd2e movups xmmword ptr [esi + 0x70] xmm0
00f3cd32 movups xmm0 xmmword ptr [ecx + 0x30]
00f3cd36 movups xmmword ptr [esi + 0x80] xmm0
00f3cd3d je 0xf3cd46
00f3cd3f or dword ptr [esi + 0x2e8] 0x40
00f3cd46 mov eax dword ptr [esi]
00f3cd48 mov ecx esi
```

## Acceptance
The per-RVA result in [acceptance-t465.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t465.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-465` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
