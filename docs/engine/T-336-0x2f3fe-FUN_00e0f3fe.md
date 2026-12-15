# FUN_00e0f3fe (0x2f3fe)

- Ticket: T-336
- RVA: `0x2f3fe` / VA: `0xe0f3fe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 43 instructions
- Body SHA256: `608c67d614bbc47cccc631eb1c99836a11c4df30178f915a22c545c89375ba0b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2f3fe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2f3fe.txt`

<!-- procedure-contracts: 0x2f3fe -->

## Observed static contract
- Direct callees observed: 0x2f2e3 (FUN_00e0f2e3), 0x2f2e3 (FUN_00e0f2e3)
- Direct callers observed (4 total): 0x2eee0 (FUN_00e0ee92), 0x2eef2 (FUN_00e0ee92), 0x2ef09 (FUN_00e0ee92), 0x2ef21 (FUN_00e0ee92)
- Branch census: `{"calls_direct": 2, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: pop:12, push:9, mov:9, call:5, test:3, je:3, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe0f41b, 0xe0f2e3, 0xe0f449, 0xe0f2e3, 0xe0f449, 0xe0f2e3

## Supported behavioral claims
This body a 43-instruction body over 79 retained bytes with 4 observed direct callers. Mnemonic profile: pop:12, push:9, mov:9, call:5, test:3, je:3, jmp:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2f2e3 (FUN_00e0f2e3), 0x2f2e3 (FUN_00e0f2e3). Direct callers (sample): 0x2eee0 (FUN_00e0ee92), 0x2eef2 (FUN_00e0ee92), 0x2ef09 (FUN_00e0ee92), 0x2ef21 (FUN_00e0ee92). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2f3fe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00e0f3fe push ebp
00e0f3ff mov ebp esp
00e0f401 push esi
00e0f402 push edi
00e0f403 mov edi ecx
00e0f405 mov esi edx
00e0f407 push edi
00e0f408 push esi
00e0f409 call dword ptr [ebp + 0xc]
00e0f40c pop ecx
00e0f40d pop ecx
00e0f40e test al al
00e0f410 je 0xe0f41b
00e0f412 mov edx edi
00e0f414 mov ecx esi
00e0f416 call 0xe0f2e3
00e0f41b push esi
00e0f41c push dword ptr [ebp + 8]
00e0f41f call dword ptr [ebp + 0xc]
00e0f422 pop ecx
00e0f423 pop ecx
00e0f424 test al al
00e0f426 je 0xe0f449
00e0f428 mov ecx dword ptr [ebp + 8]
00e0f42b mov edx esi
00e0f42d call 0xe0f2e3
00e0f432 push edi
00e0f433 push esi
00e0f434 call dword ptr [ebp + 0xc]
00e0f437 pop ecx
00e0f438 pop ecx
00e0f439 test al al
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
