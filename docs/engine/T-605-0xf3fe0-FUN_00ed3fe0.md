# FUN_00ed3fe0 (0xf3fe0)

- Ticket: T-605
- RVA: `0xf3fe0` / VA: `0xed3fe0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 266 bytes, decoded 266 bytes, 73 instructions
- Body SHA256: `b4aad57b992c18e36fdaa55e69c860f0509714374a054aff576214c344e36a75`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xf3fe0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf3fe0.txt`

<!-- procedure-contracts: 0xf3fe0 -->

## Observed static contract
- Direct callees observed: 0xf4100 (FUN_00ed4100), 0x32d6a8 (FUN_0110d6a8), 0xf4ece (FUN_00ed4ece), 0x32d6a8 (FUN_0110d6a8), 0xf4174 (FUN_00ed4174), 0xf3fa9 (FUN_00ed3fa9)
- Direct callers observed (1 total): 0xf59ee (FUN_00ed5931)
- Branch census: `{"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:23, push:20, call:7, jmp:4, test:3, pop:3, cmp:2, jne:2, add:2, jns:2, xor:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xed3ffd, 0xed40e3, 0xed4100, 0xed4056, 0x119156c, 0x1191a80, 0x1191544, 0x110d6a8

## Supported behavioral claims
A 73-instruction body over 266 retained bytes with 1 observed direct caller. Mnemonic profile: mov:23, push:20, call:7, jmp:4, test:3, pop:3, cmp:2, jne:2, add:2, jns:2, xor:1, lea:1. Branch census: {"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xf4100 (FUN_00ed4100), 0x32d6a8 (FUN_0110d6a8), 0xf4ece (FUN_00ed4ece), 0x32d6a8 (FUN_0110d6a8), 0xf4174 (FUN_00ed4174), 0xf3fa9 (FUN_00ed3fa9). Direct callers (sample): 0xf59ee (FUN_00ed5931). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf3fe0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 73 instructions)
```asm
00ed3fe0 push ebp
00ed3fe1 mov ebp esp
00ed3fe3 push ecx
00ed3fe4 push ebx
00ed3fe5 push esi
00ed3fe6 push edi
00ed3fe7 mov edi ecx
00ed3fe9 xor ebx ebx
00ed3feb mov byte ptr [ebp - 1] bl
00ed3fee cmp dword ptr [edi + 4] ebx
00ed3ff1 jne 0xed3ffd
00ed3ff3 mov eax 0x800401f0
00ed3ff8 jmp 0xed40e3
00ed3ffd call 0xed4100
00ed4002 mov esi eax
00ed4004 test esi esi
00ed4006 jne 0xed4056
00ed4008 mov esi 0x80004005
00ed400d mov dword ptr [0xb642060] 0x119156c
00ed4017 push esi
00ed4018 push 0x1191a80
00ed401d push 0xb642054
00ed4022 mov dword ptr [0xb642058] 0x1191544
00ed402c mov dword ptr [0xb64205c] 0x3c6
00ed4036 mov dword ptr [0xb642064] 1
00ed4040 mov byte ptr [0xb642069] 1
00ed4047 call 0x110d6a8
00ed404c add esp 0xc
00ed404f mov eax esi
00ed4051 jmp 0xed40e3
00ed4056 lea eax [ebp - 1]
00ed4059 mov ecx esi
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
