# FUN_00e0cc0c (0x2cc0c)

- Ticket: T-310
- RVA: `0x2cc0c` / VA: `0xe0cc0c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 286 bytes, decoded 286 bytes, 100 instructions
- Body SHA256: `95e3c51f3e44b5dabfc77fc4cbcaae0f7bdc90df5fb3448f20bc6c08015fc700`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-310-0x2cc0c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cc0c.txt`

<!-- procedure-contracts: 0x2cc0c -->

## Observed static contract
- Direct callees observed: 0x2d473 (FUN_00e0d473), 0x2c845 (FUN_00e0c845), 0x2d426 (FUN_00e0d426), 0x2c96f (FUN_00e0c96f), 0x2c845 (FUN_00e0c845), 0x2c845 (FUN_00e0c845), 0x2c7e1 (FUN_00e0c7e1), 0x2c845 (FUN_00e0c845)
- Direct callers observed (1 total): 0x2c811 (FUN_00e0c7e1)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 14, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:29, push:12, jne:12, cmp:12, call:9, jmp:6, inc:5, pop:5, sub:4, test:2, je:2, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe0d473, 0xe0cc39, 0xe0cd1f, 0xe0c845, 0xe0cd22, 0xe0cc67, 0xe0d426, 0xe0cd22

## Supported behavioral claims
This body a 100-instruction body over 286 retained bytes with 1 observed direct callers. Mnemonic profile: mov:29, push:12, jne:12, cmp:12, call:9, jmp:6, inc:5, pop:5. Branch census: {"calls_direct": 9, "jumps_conditional": 14, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x2d473 (FUN_00e0d473), 0x2c845 (FUN_00e0c845), 0x2d426 (FUN_00e0d426), 0x2c96f (FUN_00e0c96f), 0x2c845 (FUN_00e0c845), 0x2c845 (FUN_00e0c845). Direct callers (sample): 0x2c811 (FUN_00e0c7e1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2cc0c; no runtime behavior is claimed.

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
00e0cc0c push ebp
00e0cc0d mov ebp esp
00e0cc0f push ecx
00e0cc10 push ebx
00e0cc11 mov ebx dword ptr [ebp + 0xc]
00e0cc14 push esi
00e0cc15 mov esi dword ptr [ebp + 8]
00e0cc18 push edi
00e0cc19 mov edi ecx
00e0cc1b mov ecx ebx
00e0cc1d inc dword ptr [esi]
00e0cc1f call 0xe0d473
00e0cc24 test al al
00e0cc26 jne 0xe0cc39
00e0cc28 mov eax dword ptr [esi]
00e0cc2a sub eax dword ptr [esi + 4]
00e0cc2d mov dword ptr [edi + 0x18] 0x10
00e0cc34 jmp 0xe0cd1f
00e0cc39 mov ecx esi
00e0cc3b call 0xe0c845
00e0cc40 xor ecx ecx
00e0cc42 cmp dword ptr [edi + 0x18] ecx
00e0cc45 jne 0xe0cd22
00e0cc4b mov eax dword ptr [esi]
00e0cc4d cmp byte ptr [eax] 0x7d
00e0cc50 jne 0xe0cc67
00e0cc52 push ecx
00e0cc53 inc eax
00e0cc54 mov ecx ebx
00e0cc56 mov dword ptr [esi] eax
00e0cc58 call 0xe0d426
00e0cc5d test al al
```

## Acceptance
The per-RVA result in [acceptance-t310.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t310.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-310` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
