# FUN_00e2a2de (0x4a2de)

- Ticket: T-337
- RVA: `0x4a2de` / VA: `0xe2a2de`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 228 bytes, decoded 228 bytes, 84 instructions
- Body SHA256: `4565bb014823ac14b95d6a619dbd74f50298644218fc94dc5e21edba4236507c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x4a2de.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4a2de.txt`

<!-- procedure-contracts: 0x4a2de -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x49bfa (FUN_00e29be1), 0x49c54 (FUN_00e29c0b)
- Branch census: `{"calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:41, push:12, jne:5, cmp:5, pop:3, call:3, test:2, inc:2, dec:2, jmp:2, jle:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xe2a355, 0xe2a31f, 0xe2a31f, 0xe2a339, 0xe2a3bd, 0xe2a3bd, 0xe2a3bd, 0xe2a3bd

## Supported behavioral claims
This body a 84-instruction body over 228 retained bytes with 2 observed direct callers. Mnemonic profile: mov:41, push:12, jne:5, cmp:5, pop:3, call:3, test:2, inc:2. Branch census: {"calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x49bfa (FUN_00e29be1), 0x49c54 (FUN_00e29c0b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4a2de; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 84 instructions)
```asm
00e2a2de mov eax dword ptr [esp + 4]
00e2a2e2 push esi
00e2a2e3 push edi
00e2a2e4 mov edi ecx
00e2a2e6 mov esi dword ptr [eax + 0x70]
00e2a2e9 mov ecx dword ptr [esi + 4]
00e2a2ec mov edx dword ptr [esi]
00e2a2ee test ecx ecx
00e2a2f0 jne 0xe2a355
00e2a2f2 mov dword ptr [edx] eax
00e2a2f4 inc dword ptr [esi + 4]
00e2a2f7 dec dword ptr [edi + 0xc]
00e2a2fa mov ecx dword ptr [esi + 0xc]
00e2a2fd mov eax dword ptr [esi + 0x10]
00e2a300 mov dword ptr [ecx + 0x10] eax
00e2a303 mov ecx dword ptr [esi + 0x10]
00e2a306 mov eax dword ptr [esi + 0xc]
00e2a309 mov dword ptr [ecx + 0xc] eax
00e2a30c cmp dword ptr [edi + 0xc] 0
00e2a310 jle 0xe2a31f
00e2a312 mov eax dword ptr [edi + 4]
00e2a315 cmp esi eax
00e2a317 jne 0xe2a31f
00e2a319 mov eax dword ptr [eax + 0xc]
00e2a31c mov dword ptr [edi + 4] eax
00e2a31f mov ecx dword ptr [edi + 8]
00e2a322 lea eax [ecx + 1]
00e2a325 mov dword ptr [edi + 8] eax
00e2a328 test ecx ecx
00e2a32a jne 0xe2a339
00e2a32c mov dword ptr [edi] esi
00e2a32e mov dword ptr [esi + 0xc] esi
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
