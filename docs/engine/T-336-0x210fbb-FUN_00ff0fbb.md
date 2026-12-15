# FUN_00ff0fbb (0x210fbb)

- Ticket: T-336
- RVA: `0x210fbb` / VA: `0xff0fbb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 131 bytes, decoded 131 bytes, 32 instructions
- Body SHA256: `a1e73f6e3c9595374281c0ec0eee2b8a14c0cde2aa75b594fca64c4fd94e809b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x210fbb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x210fbb.txt`

<!-- procedure-contracts: 0x210fbb -->

## Observed static contract
- Direct callees observed: 0x36836 (FUN_00e16836), 0x211a10 (FUN_00ff1a10)
- Direct callers observed (1 total): 0x211f85 (FUN_00ff1e75)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:16, push:3, call:2, and:2, xor:1, or:1, add:1, movss:1, comiss:1, jbe:1, jmp:1, pop:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 0
- Image immediates referenced: 0x11860c4, 0xe16836, 0xff1a10, 0x11fd1d4, 0xff102b, 0xff1035

## Supported behavioral claims
This body a 32-instruction body over 131 retained bytes with 1 observed direct callers. Mnemonic profile: mov:16, push:3, call:2, and:2, xor:1, or:1, add:1, movss:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x36836 (FUN_00e16836), 0x211a10 (FUN_00ff1a10). Direct callers (sample): 0x211f85 (FUN_00ff1e75). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0x210fbb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00ff0fbb push esi
00ff0fbc push 0x11860c4
00ff0fc1 mov esi ecx
00ff0fc3 call 0xe16836
00ff0fc8 mov eax dword ptr [esi + 0x10]
00ff0fcb xor ecx ecx
00ff0fcd or dword ptr [eax + 0x24c] 1
00ff0fd4 mov eax dword ptr [esi + 0x10]
00ff0fd7 mov dword ptr [eax + 0x258] ecx
00ff0fdd mov eax dword ptr [esi + 0x10]
00ff0fe0 and dword ptr [eax + 0x278] ecx
00ff0fe6 mov eax dword ptr [esi + 0x10]
00ff0fe9 mov dword ptr [eax + 0x27c] 0x3f800000
00ff0ff3 mov eax dword ptr [esi + 0x14]
00ff0ff6 mov byte ptr [eax + 0x174] cl
00ff0ffc mov eax dword ptr [esi + 0x18]
00ff0fff mov byte ptr [eax + 0x174] cl
00ff1005 mov ecx dword ptr [esi + 0x1c]
00ff1008 add ecx 0x610
00ff100e push dword ptr [ecx]
00ff1010 call 0xff1a10
00ff1015 movss xmm1 dword ptr [0x11fd1d4]
00ff101d comiss xmm1 xmm0
00ff1020 jbe 0xff102b
00ff1022 and dword ptr [esi + 0x2c] 0
00ff1026 mov eax dword ptr [esi + 0x18]
00ff1029 jmp 0xff1035
00ff102b mov eax dword ptr [esi + 0x14]
00ff102e mov dword ptr [esi + 0x2c] 1
00ff1035 mov byte ptr [eax + 0x174] 1
00ff103c pop esi
00ff103d ret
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
