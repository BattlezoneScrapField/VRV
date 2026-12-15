# FUN_00e6dcc0 (0x8dcc0)

- Ticket: T-335
- RVA: `0x8dcc0` / VA: `0xe6dcc0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 228 bytes, decoded 228 bytes, 99 instructions
- Body SHA256: `a2485f1bef59586c448d985dd0e191ee20c39abacbfcded99e125213e79b3857`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x8dcc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x8dcc0.txt`

<!-- procedure-contracts: 0x8dcc0 -->

## Observed static contract
- Direct callees observed: 0x74860 (FUN_00e54860), 0x74670 (FUN_00e54670), 0x75df0 (FUN_00e55df0), 0x74df0 (FUN_00e54df0)
- Direct callers observed (5 total): 0x8ce9d (FUN_00e6ccf0), 0x8cf1f (FUN_00e6ccf0), 0x8cf49 (FUN_00e6ccf0), 0x8cf77 (FUN_00e6ccf0), 0x8cfc1 (FUN_00e6ccf0)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 9, "returns": 3}`
- Mnemonic profile: mov:28, push:20, pop:11, add:8, test:7, je:6, call:4, ret:3, sub:2, xor:2, cmp:2, js:1
- SSE/FPU mnemonics: none
- Stack memory operands: 18
- Image immediates referenced: 0xe6dd99, 0xe6dd99, 0xe54860, 0xe6dd7d, 0xe6dd7b, 0xe54670, 0xe6dd84, 0xe6dd84

## Supported behavioral claims
This body a 99-instruction body over 228 retained bytes with 5 observed direct callers. Mnemonic profile: mov:28, push:20, pop:11, add:8, test:7, je:6, call:4, ret:3. Branch census: {"calls_direct": 4, "jumps_conditional": 9, "returns": 3}. Resolved callees (sample): 0x74860 (FUN_00e54860), 0x74670 (FUN_00e54670), 0x75df0 (FUN_00e55df0), 0x74df0 (FUN_00e54df0). Direct callers (sample): 0x8ce9d (FUN_00e6ccf0), 0x8cf1f (FUN_00e6ccf0), 0x8cf49 (FUN_00e6ccf0), 0x8cf77 (FUN_00e6ccf0), 0x8cfc1 (FUN_00e6ccf0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x8dcc0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 99 instructions)
```asm
00e6dcc0 push ebp
00e6dcc1 mov ebp esp
00e6dcc3 sub esp 0x10
00e6dcc6 push ebx
00e6dcc7 mov ebx dword ptr [ebp + 8]
00e6dcca push esi
00e6dccb test ebx ebx
00e6dccd je 0xe6dd99
00e6dcd3 mov esi dword ptr [ebp + 0xc]
00e6dcd6 test esi esi
00e6dcd8 je 0xe6dd99
00e6dcde mov eax dword ptr [ebx + 4]
00e6dce1 push edi
00e6dce2 mov edi dword ptr [ebp + 0x14]
00e6dce5 push 0
00e6dce7 push dword ptr [ebp + 0x10]
00e6dcea mov dword ptr [ebp - 0xc] eax
00e6dced push esi
00e6dcee push eax
00e6dcef push dword ptr [ebx]
00e6dcf1 push dword ptr [ebx + 8]
00e6dcf4 push edi
00e6dcf5 call 0xe54860
00e6dcfa add esp 0x1c
00e6dcfd test eax eax
00e6dcff js 0xe6dd7d
00e6dd01 xor eax eax
00e6dd03 mov dword ptr [ebp - 4] eax
00e6dd06 test esi esi
00e6dd08 je 0xe6dd7b
00e6dd0a add ebx 0xc
00e6dd0d mov dword ptr [ebp - 8] ebx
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
