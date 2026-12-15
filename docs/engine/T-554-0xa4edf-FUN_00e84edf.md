# FUN_00e84edf (0xa4edf)

- Ticket: T-554
- RVA: `0xa4edf` / VA: `0xe84edf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 31 instructions
- Body SHA256: `4365b87acaded9e331c81cc7f1670e50d65e9a4127dfdd94eb51d915551ace72`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-554-0xa4edf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xa4edf.txt`

<!-- procedure-contracts: 0xa4edf -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0xa4710 (FUN_00e845c5), 0xa4bd4 (FUN_00e84a0e), 0xc1bec (FUN_00ea1a7f)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, je:7, cmp:5, test:3, push:2, pop:2, call:1, jne:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe84f33, 0xe84f07, 0xe84f33, 0xe84f35, 0xe84ef7, 0xe84ef7, 0xe84ef7, 0xe84ef7

## Supported behavioral claims
A 31-instruction body over 89 retained bytes with 3 observed direct callers. Mnemonic profile: mov:7, je:7, cmp:5, test:3, push:2, pop:2, call:1, jne:1, jmp:1, xor:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xa4710 (FUN_00e845c5), 0xa4bd4 (FUN_00e84a0e), 0xc1bec (FUN_00ea1a7f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xa4edf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00e84edf push ebx
00e84ee0 push esi
00e84ee1 mov esi edx
00e84ee3 mov bl cl
00e84ee5 mov ecx esi
00e84ee7 mov eax dword ptr [esi]
00e84ee9 call dword ptr [eax + 0xcc]
00e84eef test al al
00e84ef1 je 0xe84f33
00e84ef3 test bl bl
00e84ef5 jne 0xe84f07
00e84ef7 test dword ptr [esi + 0x2e8] 0x20000
00e84f01 je 0xe84f33
00e84f03 mov al 1
00e84f05 jmp 0xe84f35
00e84f07 mov eax dword ptr [esi + 0x478]
00e84f0d mov eax dword ptr [eax + 0x20]
00e84f10 cmp eax 0x41495243
00e84f15 je 0xe84ef7
00e84f17 cmp eax 0x41504300
00e84f1c je 0xe84ef7
00e84f1e cmp eax 0x4152544c
00e84f23 je 0xe84ef7
00e84f25 cmp eax 0x424d4200
00e84f2a je 0xe84ef7
00e84f2c cmp eax 0x53415600
00e84f31 je 0xe84ef7
00e84f33 xor al al
00e84f35 pop esi
00e84f36 pop ebx
00e84f37 ret
```

## Acceptance
The per-RVA result in [acceptance-t554.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t554.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-554` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
