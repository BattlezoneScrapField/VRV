# FUN_00e27faf (0x47faf)

- Ticket: T-329
- RVA: `0x47faf` / VA: `0xe27faf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 109 bytes, decoded 109 bytes, 47 instructions
- Body SHA256: `28aaa291fcb5febe7c9564b93b0222a52ca2100b2c579d16d620b5bbebfb68e9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x47faf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x47faf.txt`

<!-- procedure-contracts: 0x47faf -->

## Observed static contract
- Direct callees observed: 0x2c537 (OP_NEW_ARRAY<unsigned_int>), 0x72ea4 (free)
- Direct callers observed (5 total): 0x298d04 (FUN_01078c30), 0x2994ab (FUN_01079487), 0x2a8d2e (FUN_01088cc5), 0x2ad553 (FUN_0108d523), 0x2ad58c (FUN_0108d523)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, push:7, pop:4, cmp:3, jne:2, test:2, jmp:2, add:2, call:2, inc:2, je:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe28009, 0xe27fc6, 0xe27fc8, 0xe0c537, 0xe28002, 0xe27ffb, 0xe27feb, 0xe52ea4

## Supported behavioral claims
This body a 47-instruction body over 109 retained bytes with 5 observed direct callers. Mnemonic profile: mov:16, push:7, pop:4, cmp:3, jne:2, test:2, jmp:2, add:2. Branch census: {"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x2c537 (OP_NEW_ARRAY<unsigned_int>), 0x72ea4 (free). Direct callers (sample): 0x298d04 (FUN_01078c30), 0x2994ab (FUN_01079487), 0x2a8d2e (FUN_01088cc5), 0x2ad553 (FUN_0108d523), 0x2ad58c (FUN_0108d523). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x47faf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00e27faf push esi
00e27fb0 mov esi ecx
00e27fb2 push edi
00e27fb3 mov ecx dword ptr [esi + 4]
00e27fb6 mov eax dword ptr [esi + 8]
00e27fb9 cmp ecx eax
00e27fbb jne 0xe28009
00e27fbd test eax eax
00e27fbf jne 0xe27fc6
00e27fc1 push 0x10
00e27fc3 pop eax
00e27fc4 jmp 0xe27fc8
00e27fc6 add eax eax
00e27fc8 push dword ptr [esp + 0x14]
00e27fcc mov dword ptr [esi + 8] eax
00e27fcf push dword ptr [esp + 0x14]
00e27fd3 push eax
00e27fd4 call 0xe0c537
00e27fd9 mov edi eax
00e27fdb add esp 0xc
00e27fde mov eax dword ptr [esi]
00e27fe0 test eax eax
00e27fe2 je 0xe28002
00e27fe4 xor ecx ecx
00e27fe6 cmp dword ptr [esi + 4] ecx
00e27fe9 jbe 0xe27ffb
00e27feb mov eax dword ptr [esi]
00e27fed mov eax dword ptr [eax + ecx*4]
00e27ff0 mov dword ptr [edi + ecx*4] eax
00e27ff3 inc ecx
00e27ff4 cmp ecx dword ptr [esi + 4]
00e27ff7 jb 0xe27feb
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
