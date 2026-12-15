# FUN_00df8ebf (0x18ebf)

- Ticket: T-426
- RVA: `0x18ebf` / VA: `0xdf8ebf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 26 instructions
- Body SHA256: `ef8f4475317182cb846532fb3e6caec4bcd84686fa31b7496c54a47bb32a4955`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-426-0x18ebf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18ebf.txt`

<!-- procedure-contracts: 0x18ebf -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (23 total): 0x1280c8 (FUN_00f07915), 0x1280e7 (FUN_00f07915), 0x128105 (FUN_00f07915), 0x12815f (FUN_00f07915), 0x12817e (FUN_00f07915), 0x12819c (FUN_00f07915), 0x132889 (FUN_00f12814), 0x141e32 (FUN_00f21e04)
- Branch census: `{"jumps_conditional": 6, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:8, test:3, je:3, jmp:3, cmp:2, jne:2, push:1, jbe:1, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdf8ef1, 0xdf8ede, 0xdf8ed5, 0xdf8ed8, 0xdf8ee4, 0xdf8ece, 0xdf8ef1, 0xdf8ef1

## Supported behavioral claims
This body a 26-instruction body over 56 retained bytes with 23 observed direct callers. Mnemonic profile: mov:8, test:3, je:3, jmp:3, cmp:2, jne:2, push:1, jbe:1, xor:1, pop:1, ret:1. Branch census: {"jumps_conditional": 6, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1280c8 (FUN_00f07915), 0x1280e7 (FUN_00f07915), 0x128105 (FUN_00f07915), 0x12815f (FUN_00f07915), 0x12817e (FUN_00f07915), 0x12819c (FUN_00f07915). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18ebf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00df8ebf push ebp
00df8ec0 mov ebp esp
00df8ec2 mov eax dword ptr [ecx + 8]
00df8ec5 test eax eax
00df8ec7 je 0xdf8ef1
00df8ec9 mov edx dword ptr [ebp + 8]
00df8ecc jmp 0xdf8ede
00df8ece jbe 0xdf8ed5
00df8ed0 mov ecx dword ptr [eax + 0xc]
00df8ed3 jmp 0xdf8ed8
00df8ed5 mov ecx dword ptr [eax + 8]
00df8ed8 test ecx ecx
00df8eda je 0xdf8ee4
00df8edc mov eax ecx
00df8ede mov ecx dword ptr [eax]
00df8ee0 cmp edx ecx
00df8ee2 jne 0xdf8ece
00df8ee4 test eax eax
00df8ee6 je 0xdf8ef1
00df8ee8 cmp dword ptr [eax] edx
00df8eea jne 0xdf8ef1
00df8eec mov eax dword ptr [eax + 4]
00df8eef jmp 0xdf8ef3
00df8ef1 xor eax eax
00df8ef3 pop ebp
00df8ef4 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t426.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t426.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-426` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
