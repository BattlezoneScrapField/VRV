# FUN_00edbc34 (0xfbc34)

- Ticket: T-605
- RVA: `0xfbc34` / VA: `0xedbc34`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1040 bytes, decoded 1040 bytes, 252 instructions
- Body SHA256: `6a6354b444c4786fe89cc084c114f114e1fee4a5364b35e6a08f4ab6833e45ec`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xfbc34.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfbc34.txt`

<!-- procedure-contracts: 0xfbc34 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x20b477 (FUN_00feb477), 0x15eed (FUN_00df5eed), 0x120ed (FUN_00df20ed), 0x20b4f5 (FUN_00feb4f5), 0x120ed (FUN_00df20ed), 0x643d2 (FUN_00e443d2), 0x20b477 (FUN_00feb477)
- Direct callers observed (1 total): 0x72b8d (FUN_00e529fb)
- Branch census: `{"calls_direct": 39, "calls_indirect": 14, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:53, call:53, lea:48, push:47, pop:14, cmp:11, cmovae:6, add:5, jne:3, xor:2, jb:2, je:2
- SSE/FPU mnemonics: none
- Stack memory operands: 78
- Image immediates referenced: 0x111f985, 0xe53a29, 0xfeb477, 0xdf5eed, 0xdf20ed, 0x11339ec, 0xfeb4f5, 0xdf20ed

## Supported behavioral claims
A 252-instruction body over 1040 retained bytes with 1 observed direct caller. Mnemonic profile: mov:53, call:53, lea:48, push:47, pop:14, cmp:11, cmovae:6, add:5, jne:3, xor:2, jb:2, je:2. Branch census: {"calls_direct": 39, "calls_indirect": 14, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x20b477 (FUN_00feb477), 0x15eed (FUN_00df5eed), 0x120ed (FUN_00df20ed), 0x20b4f5 (FUN_00feb4f5), 0x120ed (FUN_00df20ed). Direct callers (sample): 0x72b8d (FUN_00e529fb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfbc34; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 252 instructions)
```asm
00edbc34 push 0x118
00edbc39 mov eax 0x111f985
00edbc3e call 0xe53a29
00edbc43 call 0xfeb477
00edbc48 lea ecx [ebp - 0x2c]
00edbc4b push ecx
00edbc4c mov ecx eax
00edbc4e mov edx dword ptr [eax]
00edbc50 call dword ptr [edx + 8]
00edbc53 push ecx
00edbc54 xor esi esi
00edbc56 lea ecx [ebp - 0x5c]
00edbc59 push eax
00edbc5a mov dword ptr [ebp - 4] esi
00edbc5d call 0xdf5eed
00edbc62 lea ecx [ebp - 0x2c]
00edbc65 call 0xdf20ed
00edbc6a xor eax eax
00edbc6c mov dword ptr [ebp - 0x34] esi
00edbc6f mov dword ptr [ebp - 0x30] 7
00edbc76 mov word ptr [ebp - 0x44] ax
00edbc7a lea eax [ebp - 0x124]
00edbc80 mov byte ptr [ebp - 4] 3
00edbc84 push eax
00edbc85 lea ecx [ebp - 0x5c]
00edbc88 call dword ptr [0x11339ec]
00edbc8e push eax
00edbc8f lea eax [ebp - 0x44]
00edbc92 mov byte ptr [ebp - 4] 4
00edbc96 push eax
00edbc97 call 0xfeb4f5
00edbc9c pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
