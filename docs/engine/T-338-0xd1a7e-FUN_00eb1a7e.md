# FUN_00eb1a7e (0xd1a7e)

- Ticket: T-338
- RVA: `0xd1a7e` / VA: `0xeb1a7e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 567 bytes, decoded 567 bytes, 156 instructions
- Body SHA256: `eb614975af68f667ad965ac7e0001b431cbc02b63c30cdbdc3c0568e664164ed`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd1a7e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1a7e.txt`

<!-- procedure-contracts: 0xd1a7e -->

## Observed static contract
- Direct callees observed: 0xd106b (FUN_00eb106b), 0xd10c6 (FUN_00eb10c6), 0xe0866 (FUN_00ec0866)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 21, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:56, cmp:18, push:7, je:7, pop:7, jne:7, movss:6, cvttss2si:6, test:5, jmp:5, addss:5, add:5
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 0
- Image immediates referenced: 0xeb1caf, 0xeb1abc, 0xeb1abc, 0xeb1abc, 0xeb1cb1, 0x11fd1d4, 0xeb1ba8, 0x11fd588

## Supported behavioral claims
This body a 156-instruction body over 567 retained bytes with 0 observed direct callers. Mnemonic profile: mov:56, cmp:18, push:7, je:7, pop:7, jne:7, movss:6, cvttss2si:6. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 21, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0xd106b (FUN_00eb106b), 0xd10c6 (FUN_00eb10c6), 0xe0866 (FUN_00ec0866). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xd1a7e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 156 instructions)
```asm
00eb1a7e push ebx
00eb1a7f push esi
00eb1a80 mov esi ecx
00eb1a82 xor ebx ebx
00eb1a84 push edi
00eb1a85 cmp dword ptr [esi + 0x1c] ebx
00eb1a88 je 0xeb1caf
00eb1a8e cmp dword ptr [esi + 0x28] ebx
00eb1a91 je 0xeb1abc
00eb1a93 mov ecx dword ptr [esi + 0x38]
00eb1a96 test ecx ecx
00eb1a98 je 0xeb1abc
00eb1a9a mov eax dword ptr [ecx]
00eb1a9c call dword ptr [eax + 0x18]
00eb1a9f test al al
00eb1aa1 je 0xeb1abc
00eb1aa3 mov eax dword ptr [esi + 0x28]
00eb1aa6 mov dword ptr [esi + 0x24] eax
00eb1aa9 mov eax dword ptr [esi + 0x2c]
00eb1aac mov dword ptr [esi + 0x28] ebx
00eb1aaf mov dword ptr [esi + 0x2c] ebx
00eb1ab2 mov dword ptr [esi + 0x3c] eax
00eb1ab5 mov al 1
00eb1ab7 jmp 0xeb1cb1
00eb1abc mov eax dword ptr [esi + 0x20]
00eb1abf movss xmm1 dword ptr [0x11fd1d4]
00eb1ac7 push 0x13
00eb1ac9 pop ebx
00eb1aca cmp eax 5
00eb1acd jne 0xeb1ba8
00eb1ad3 mov eax dword ptr [0x12a8e18]
00eb1ad8 mov edx dword ptr [esi + 0x34]
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
