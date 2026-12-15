# FUN_00e27cbd (0x47cbd)

- Ticket: T-329
- RVA: `0x47cbd` / VA: `0xe27cbd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 130 bytes, decoded 130 bytes, 55 instructions
- Body SHA256: `3a5003e6db77dae9f62c7b913013ccca119cad820a9eddab04c6d5216919706d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x47cbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x47cbd.txt`

<!-- procedure-contracts: 0x47cbd -->

## Observed static contract
- Direct callees observed: 0x2c537 (OP_NEW_ARRAY<unsigned_int>), 0x72ea4 (free)
- Direct callers observed (1 total): 0x297334 (FUN_01077296)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:19, push:8, cmp:5, pop:5, jne:3, jmp:2, add:2, call:2, inc:2, test:1, xor:1, jbe:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe27d13, 0xe27cd5, 0xe27cd7, 0x11cb3d8, 0xe0c537, 0xe27d04, 0xe27cf6, 0xe52ea4

## Supported behavioral claims
This body a 55-instruction body over 130 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, push:8, cmp:5, pop:5, jne:3, jmp:2, add:2, call:2. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x2c537 (OP_NEW_ARRAY<unsigned_int>), 0x72ea4 (free). Direct callers (sample): 0x297334 (FUN_01077296). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x47cbd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00e27cbd push ebx
00e27cbe push esi
00e27cbf mov esi ecx
00e27cc1 push edi
00e27cc2 mov edx dword ptr [esi + 4]
00e27cc5 mov eax dword ptr [esi + 8]
00e27cc8 cmp edx eax
00e27cca jne 0xe27d13
00e27ccc test eax eax
00e27cce jne 0xe27cd5
00e27cd0 push 0x10
00e27cd2 pop eax
00e27cd3 jmp 0xe27cd7
00e27cd5 add eax eax
00e27cd7 push 0x176
00e27cdc push 0x11cb3d8
00e27ce1 push eax
00e27ce2 mov dword ptr [esi + 8] eax
00e27ce5 call 0xe0c537
00e27cea xor edx edx
00e27cec add esp 0xc
00e27cef mov edi eax
00e27cf1 cmp dword ptr [esi + 4] edx
00e27cf4 jbe 0xe27d04
00e27cf6 mov ecx dword ptr [esi]
00e27cf8 mov eax dword ptr [ecx + edx*4]
00e27cfb mov dword ptr [edi + edx*4] eax
00e27cfe inc edx
00e27cff cmp edx dword ptr [esi + 4]
00e27d02 jb 0xe27cf6
00e27d04 push dword ptr [esi]
00e27d06 call 0xe52ea4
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
