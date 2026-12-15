# FUN_00e6dbb0 (0x8dbb0)

- Ticket: T-335
- RVA: `0x8dbb0` / VA: `0xe6dbb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 260 bytes, decoded 260 bytes, 100 instructions
- Body SHA256: `1a5da61a74465a7cb90a9793c168705fdf4965c6c1c812cc1723c5f8e184db5a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x8dbb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x8dbb0.txt`

<!-- procedure-contracts: 0x8dbb0 -->

## Observed static contract
- Direct callees observed: 0x749c0 (FUN_00e549c0), 0x74670 (FUN_00e54670), 0x75df0 (FUN_00e55df0), 0x74df0 (FUN_00e54df0)
- Direct callers observed (5 total): 0x8d483 (FUN_00e6d000), 0x8d522 (FUN_00e6d000), 0x8d59b (FUN_00e6d000), 0x8d618 (FUN_00e6d000), 0x8d6c4 (FUN_00e6d000)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 9, "returns": 3}`
- Mnemonic profile: mov:31, push:16, pop:11, add:8, test:6, je:5, call:4, cmp:4, ret:3, xor:2, nop:2, inc:2
- SSE/FPU mnemonics: none
- Stack memory operands: 22
- Image immediates referenced: 0xe6dca9, 0xe6dca9, 0xe549c0, 0xe6dc8b, 0xe6dc89, 0xe54670, 0xe6dc92, 0xe6dc92

## Supported behavioral claims
This body a 100-instruction body over 260 retained bytes with 5 observed direct callers. Mnemonic profile: mov:31, push:16, pop:11, add:8, test:6, je:5, call:4, cmp:4. Branch census: {"calls_direct": 4, "jumps_conditional": 9, "returns": 3}. Resolved callees (sample): 0x749c0 (FUN_00e549c0), 0x74670 (FUN_00e54670), 0x75df0 (FUN_00e55df0), 0x74df0 (FUN_00e54df0). Direct callers (sample): 0x8d483 (FUN_00e6d000), 0x8d522 (FUN_00e6d000), 0x8d59b (FUN_00e6d000), 0x8d618 (FUN_00e6d000), 0x8d6c4 (FUN_00e6d000). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x8dbb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 100 instructions)
```asm
00e6dbb0 push ebp
00e6dbb1 mov ebp esp
00e6dbb3 sub esp 0xc
00e6dbb6 push ebx
00e6dbb7 mov ebx dword ptr [ebp + 8]
00e6dbba push esi
00e6dbbb test ebx ebx
00e6dbbd je 0xe6dca9
00e6dbc3 mov esi dword ptr [ebp + 0xc]
00e6dbc6 test esi esi
00e6dbc8 je 0xe6dca9
00e6dbce push edi
00e6dbcf mov edi dword ptr [ebp + 0x14]
00e6dbd2 push 0
00e6dbd4 push dword ptr [ebp + 0x10]
00e6dbd7 push edi
00e6dbd8 call 0xe549c0
00e6dbdd add esp 0xc
00e6dbe0 test eax eax
00e6dbe2 js 0xe6dc8b
00e6dbe8 xor eax eax
00e6dbea mov dword ptr [ebp - 0xc] eax
00e6dbed test esi esi
00e6dbef je 0xe6dc89
00e6dbf5 add ebx 0xc
00e6dbf8 mov dword ptr [ebp + 8] ebx
00e6dbfb nop dword ptr [eax + eax]
00e6dc00 push 0
00e6dc02 push eax
00e6dc03 push 0
00e6dc05 push edi
00e6dc06 call 0xe54670
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
