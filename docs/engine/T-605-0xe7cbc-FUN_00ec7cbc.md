# FUN_00ec7cbc (0xe7cbc)

- Ticket: T-605
- RVA: `0xe7cbc` / VA: `0xec7cbc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 2032 bytes, decoded 2032 bytes, 489 instructions
- Body SHA256: `a7b8885c029b4df509d3d1c7003fa666960b58c8fd42ed44918401f43ef59b51`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xe7cbc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe7cbc.txt`

<!-- procedure-contracts: 0xe7cbc -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xe7a4c (FUN_00ec7a4c), 0xfedf (FUN_00defedf), 0x11319 (FUN_00df1319), 0xe7be5 (FUN_00ec7be5), 0xf1d8 (FUN_00def1d8), 0xf1d8 (FUN_00def1d8)
- Direct callers observed (12 total): 0xa75de (FUN_00e86fd1), 0xaad23 (FUN_00e8abb0), 0xc0b94 (FUN_00ea0915), 0xc232b (FUN_00ea2294), 0xc41a5 (unnamed), 0xc6206 (FUN_00ea5f86), 0xc650a (unnamed), 0xcb3f4 (FUN_00eab253)
- Branch census: `{"calls_direct": 30, "calls_indirect": 1, "jumps_conditional": 24, "jumps_direct": 8, "returns": 1}`
- Mnemonic profile: mov:120, movss:91, mulss:34, call:31, lea:25, subss:23, movaps:22, push:21, addss:16, jne:13, and:11, test:11
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, maxss, minss, movsd, movss, mulss, subss
- Stack memory operands: 130
- Image immediates referenced: 0xf36c88, 0xec7de9, 0xdeabb1, 0xec7a4c, 0xec7d78, 0xdefedf, 0xdf1319, 0xec7d3b

## Supported behavioral claims
A 489-instruction body over 2032 retained bytes with 12 observed direct callers. Mnemonic profile: mov:120, movss:91, mulss:34, call:31, lea:25, subss:23, movaps:22, push:21, addss:16, jne:13, and:11, test:11. Branch census: {"calls_direct": 30, "calls_indirect": 1, "jumps_conditional": 24, "jumps_direct": 8, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xe7a4c (FUN_00ec7a4c), 0xfedf (FUN_00defedf), 0x11319 (FUN_00df1319), 0xe7be5 (FUN_00ec7be5). Direct callers (sample): 0xa75de (FUN_00e86fd1), 0xaad23 (FUN_00e8abb0), 0xc0b94 (FUN_00ea0915), 0xc232b (FUN_00ea2294), 0xc41a5 (unnamed), 0xc6206 (FUN_00ea5f86). SSE/FPU mnemonics: addss, comiss, cvtps2pd, maxss, minss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xe7cbc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 489 instructions)
```asm
00ec7cbc push ebp
00ec7cbd mov ebp esp
00ec7cbf and esp 0xfffffff8
00ec7cc2 sub esp 0x50
00ec7cc5 push esi
00ec7cc6 mov esi ecx
00ec7cc8 push edi
00ec7cc9 mov dword ptr [esp + 0x3c] esi
00ec7ccd mov ecx dword ptr [esi + 0x120]
00ec7cd3 call 0xf36c88
00ec7cd8 cmp byte ptr [esi + 0x14d] 0
00ec7cdf mov dword ptr [esp + 0x54] eax
00ec7ce3 je 0xec7de9
00ec7ce9 mov ecx eax
00ec7ceb mov byte ptr [esi + 0x14d] 0
00ec7cf2 call 0xdeabb1
00ec7cf7 mov ecx dword ptr [eax + 0x30]
00ec7cfa mov dword ptr [esi + 0x1c] ecx
00ec7cfd mov ecx dword ptr [eax + 0x34]
00ec7d00 mov dword ptr [esi + 0x20] ecx
00ec7d03 mov ecx esi
00ec7d05 mov eax dword ptr [eax + 0x38]
00ec7d08 mov dword ptr [esi + 0x24] eax
00ec7d0b call 0xec7a4c
00ec7d10 mov eax dword ptr [esi + 0x14]
00ec7d13 xor edi edi
00ec7d15 mov eax dword ptr [eax + 0x738]
00ec7d1b mov ecx dword ptr [eax + 0x14]
00ec7d1e mov dword ptr [esp + 0x50] ecx
00ec7d22 test ecx ecx
00ec7d24 jle 0xec7d78
00ec7d26 lea ecx [esi + 0xa0]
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
