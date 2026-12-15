# FUN_00ecdfc6 (0xedfc6)

- Ticket: T-336
- RVA: `0xedfc6` / VA: `0xecdfc6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 106 bytes, decoded 106 bytes, 45 instructions
- Body SHA256: `bf296f9c71c042a8ec14a78924f58d48ec4580e8eba6680d01d493f41416a22a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xedfc6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xedfc6.txt`

<!-- procedure-contracts: 0xedfc6 -->

## Observed static contract
- Direct callees observed: 0x72ea4 (free), 0xee030 (FUN_00ece030)
- Direct callers observed (5 total): 0xedd2e (FUN_00ecdce3), 0xeddea (FUN_00ecdce3), 0xee300 (FUN_00ece085), 0xee368 (FUN_00ece085), 0xee6ca (FUN_00ece6c6)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: push:8, mov:6, pop:6, cmp:3, je:3, call:3, add:3, stosd:3, xor:2, jne:2, sub:2, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xece02d, 0xece02d, 0xecdff5, 0xe52ea4, 0xece030, 0xece019, 0xece00a

## Supported behavioral claims
This body a 45-instruction body over 106 retained bytes with 5 observed direct callers. Mnemonic profile: push:8, mov:6, pop:6, cmp:3, je:3, call:3, add:3, stosd:3. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x72ea4 (free), 0xee030 (FUN_00ece030). Direct callers (sample): 0xedd2e (FUN_00ecdce3), 0xeddea (FUN_00ecdce3), 0xee300 (FUN_00ece085), 0xee368 (FUN_00ece085), 0xee6ca (FUN_00ece6c6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xedfc6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00ecdfc6 push ebx
00ecdfc7 push edi
00ecdfc8 mov edi ecx
00ecdfca xor ebx ebx
00ecdfcc cmp dword ptr [edi] ebx
00ecdfce jne 0xece02d
00ecdfd0 cmp dword ptr [edi + 0xb0] ebx
00ecdfd6 je 0xece02d
00ecdfd8 cmp dword ptr [edi + 4] ebx
00ecdfdb je 0xecdff5
00ecdfdd push dword ptr [edi + 4]
00ecdfe0 call 0xe52ea4
00ecdfe5 pop ecx
00ecdfe6 push -0x10
00ecdfe8 pop eax
00ecdfe9 sub eax dword ptr [edi + 8]
00ecdfec add dword ptr [0x126ac10] eax
00ecdff2 mov dword ptr [edi + 4] ebx
00ecdff5 push esi
00ecdff6 push ebx
00ecdff7 mov ecx edi
00ecdff9 mov dword ptr [edi + 8] ebx
00ecdffc call 0xece030
00ece001 push 3
00ece003 lea esi [edi + 0xb4]
00ece009 pop ebx
00ece00a mov ecx dword ptr [esi]
00ece00c test ecx ecx
00ece00e je 0xece019
00ece010 mov eax dword ptr [ecx]
00ece012 push 1
00ece014 call dword ptr [eax]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
