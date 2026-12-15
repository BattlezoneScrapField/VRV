# FUN_00edd37e (0xfd37e)

- Ticket: T-332
- RVA: `0xfd37e` / VA: `0xedd37e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 232 bytes, decoded 232 bytes, 84 instructions
- Body SHA256: `fed86f15bac2c42a486c831499cb4a8896e29cd345210c0d43abc6df923b8f8c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xfd37e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfd37e.txt`

<!-- procedure-contracts: 0xfd37e -->

## Observed static contract
- Direct callees observed: 0x16436 (FUN_00df6436), 0x16436 (FUN_00df6436), 0x16436 (FUN_00df6436), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0xfd09a (FUN_00edd055), 0xfd365 (FUN_00edd329)
- Branch census: `{"calls_direct": 4, "calls_indirect": 4, "jumps_conditional": 8, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:27, mov:12, call:8, pop:6, cmp:4, test:4, je:4, add:4, xor:3, lea:3, jne:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xedd452, 0xedd3f6, 0x11335e0, 0xedd3c4, 0xedd3f3, 0xedd3ce, 0x1185ba4

## Supported behavioral claims
This body a 84-instruction body over 232 retained bytes with 2 observed direct callers. Mnemonic profile: push:27, mov:12, call:8, pop:6, cmp:4, test:4, je:4, add:4. Branch census: {"calls_direct": 4, "calls_indirect": 4, "jumps_conditional": 8, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x16436 (FUN_00df6436), 0x16436 (FUN_00df6436), 0x16436 (FUN_00df6436), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xfd09a (FUN_00edd055), 0xfd365 (FUN_00edd329). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfd37e; no runtime behavior is claimed.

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
00edd37e push ebp
00edd37f mov ebp esp
00edd381 and esp 0xfffffff8
00edd384 sub esp 0x44
00edd387 mov eax dword ptr [0x123c034]
00edd38c xor eax esp
00edd38e mov dword ptr [esp + 0x40] eax
00edd392 cmp byte ptr [0x126b32c] 0
00edd399 push ebx
00edd39a mov ebx dword ptr [ebp + 8]
00edd39d push esi
00edd39e push edi
00edd39f mov edi ecx
00edd3a1 jne 0xedd452
00edd3a7 mov esi dword ptr [0x14b854c]
00edd3ad jmp 0xedd3f6
00edd3af push 0x5c
00edd3b1 push ebx
00edd3b2 call dword ptr [0x11335e0]
00edd3b8 pop ecx
00edd3b9 pop ecx
00edd3ba test eax eax
00edd3bc je 0xedd3c4
00edd3be cmp byte ptr [esi + 0x18] 0
00edd3c2 je 0xedd3f3
00edd3c4 cmp dword ptr [esi + 0x14] 8
00edd3c8 mov eax esi
00edd3ca jb 0xedd3ce
00edd3cc mov eax dword ptr [esi]
00edd3ce push ebx
00edd3cf push eax
00edd3d0 push 0x1185ba4
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
