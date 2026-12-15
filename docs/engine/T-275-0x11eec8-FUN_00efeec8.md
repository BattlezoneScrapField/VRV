# FUN_00efeec8 (0x11eec8)

- Ticket: T-275
- RVA: `0x11eec8` / VA: `0xefeec8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 368 bytes, decoded 368 bytes, 103 instructions
- Body SHA256: `fd9b557e99d9634a64799afa39de69b22f29d9ce2f8597ffe0d4af83e6f5632f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-275-0x11eec8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11eec8.txt`

<!-- procedure-contracts: 0x11eec8 -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x318e2d (FUN_010f8e2d), 0x16fb9 (FUN_00df6fb9), 0x16fb9 (FUN_00df6fb9), 0x3339b4 (FUN_011139b4), 0x318e53 (FUN_010f8e53), 0x21db72 (FUN_00ffdb72), 0x1880e (FUN_00df880e)
- Direct callers observed (3 total): 0x11f07a (FUN_00eff038), 0x11f8ea (FUN_00eff89b), 0x1237e9 (FUN_00f0368d)
- Branch census: `{"calls_direct": 17, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:28, call:17, push:16, lea:7, xor:6, test:6, and:4, cmove:4, pop:4, je:2, add:2, or:2
- SSE/FPU mnemonics: none
- Stack memory operands: 12
- Image immediates referenced: 0xe54530, 0x123c034, 0x1198f4c, 0x10f8e2d, 0xeff023, 0x1248444, 0xdf6fb9, 0x124844c

## Supported behavioral claims
This body a 103-instruction body over 368 retained bytes with 3 observed direct callers. Mnemonic profile: mov:28, call:17, push:16, lea:7, xor:6, test:6, and:4, cmove:4. Branch census: {"calls_direct": 17, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x318e2d (FUN_010f8e2d), 0x16fb9 (FUN_00df6fb9), 0x16fb9 (FUN_00df6fb9), 0x3339b4 (FUN_011139b4), 0x318e53 (FUN_010f8e53). Direct callers (sample): 0x11f07a (FUN_00eff038), 0x11f8ea (FUN_00eff89b), 0x1237e9 (FUN_00f0368d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11eec8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 103 instructions)
```asm
00efeec8 push ebp
00efeec9 mov ebp esp
00efeecb and esp 0xfffffff8
00efeece mov eax 0x20f4
00efeed3 call 0xe54530
00efeed8 mov eax dword ptr [0x123c034]
00efeedd xor eax esp
00efeedf mov dword ptr [esp + 0x20f0] eax
00efeee6 push ebx
00efeee7 push esi
00efeee8 push edi
00efeee9 mov ecx 0x1198f4c
00efeeee call 0x10f8e2d
00efeef3 mov edi eax
00efeef5 test edi edi
00efeef7 je 0xeff023
00efeefd mov ecx 0x1248444
00efef02 call 0xdf6fb9
00efef07 mov ecx dword ptr [0x124844c]
00efef0d xor edx edx
00efef0f test al al
00efef11 cmove ecx edx
00efef14 and dword ptr [ecx + 0x18] 0xfffffffe
00efef18 mov ecx 0x1248454
00efef1d call 0xdf6fb9
00efef22 mov ecx dword ptr [0x124845c]
00efef28 test al al
00efef2a cmove ecx edx
00efef2d and dword ptr [ecx + 0x18] 0xfffffffe
00efef31 mov ecx 0x1248440
00efef36 call 0x11139b4
00efef3b mov ecx edi
```

## Acceptance
The per-RVA result in [acceptance-t275.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t275.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-275` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
