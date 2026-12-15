# FUN_00ea4c4e (0xc4c4e)

- Ticket: T-294
- RVA: `0xc4c4e` / VA: `0xea4c4e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 267 bytes, decoded 267 bytes, 70 instructions
- Body SHA256: `8cd8dfae6355a61a70cbf10df4eaed6540b56daaed59ec04ecedc8b567cb2594`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-294-0xc4c4e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc4c4e.txt`

<!-- procedure-contracts: 0xc4c4e -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xa10e6 (FUN_00e810e6), 0xc4d59 (FUN_00ea4d59), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xa126f (FUN_00e8126f), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0xc527b (FUN_00ea5235), 0xed1ab (FUN_00ecd189)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:21, call:7, push:6, movss:6, lea:4, movsd:4, je:4, test:3, and:3, cmp:2, inc:2, xor:2
- SSE/FPU mnemonics: movsd, movss
- Stack memory operands: 7
- Image immediates referenced: 0x111e05e, 0xe539f5, 0xea4c7e, 0xea4c9c, 0xea4cbb, 0xea4cbb, 0xe810e6, 0xea4d59

## Supported behavioral claims
This body a 70-instruction body over 267 retained bytes with 2 observed direct callers. Mnemonic profile: mov:21, call:7, push:6, movss:6, lea:4, movsd:4, je:4, test:3. Branch census: {"calls_direct": 7, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xa10e6 (FUN_00e810e6), 0xc4d59 (FUN_00ea4d59), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xa126f (FUN_00e8126f). Direct callers (sample): 0xc527b (FUN_00ea5235), 0xed1ab (FUN_00ecd189). SSE/FPU mnemonics: movsd, movss. These are static observations from the retained linear decode of 0xc4c4e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 70 instructions)
```asm
00ea4c4e push 0x10
00ea4c50 mov eax 0x111e05e
00ea4c55 call 0xe539f5
00ea4c5a mov ebx ecx
00ea4c5c mov ecx dword ptr [ebx + 0x170]
00ea4c62 cmp ecx 5
00ea4c65 jge 0xea4c7e
00ea4c67 mov eax dword ptr [0x12a8e18]
00ea4c6c mov eax dword ptr [eax + 0x60]
00ea4c6f mov dword ptr [ebx + ecx*4 + 0x178] eax
00ea4c76 inc dword ptr [ebx + 0x170]
00ea4c7c jmp 0xea4c9c
00ea4c7e lea edi [ebx + 0x178]
00ea4c84 lea esi [ebx + 0x17c]
00ea4c8a movsd dword ptr es:[edi] dword ptr [esi]
00ea4c8b movsd dword ptr es:[edi] dword ptr [esi]
00ea4c8c movsd dword ptr es:[edi] dword ptr [esi]
00ea4c8d movsd dword ptr es:[edi] dword ptr [esi]
00ea4c8e mov eax dword ptr [0x12a8e18]
00ea4c93 mov eax dword ptr [eax + 0x60]
00ea4c96 mov dword ptr [ebx + 0x188] eax
00ea4c9c cmp byte ptr [ebx + 0x160] 0
00ea4ca3 je 0xea4cbb
00ea4ca5 mov ecx dword ptr [ebx + 0x158]
00ea4cab test ecx ecx
00ea4cad je 0xea4cbb
00ea4caf call 0xe810e6
00ea4cb4 and dword ptr [ebx + 0x158] 0
00ea4cbb lea eax [ebp - 0x1c]
00ea4cbe mov ecx ebx
00ea4cc0 push eax
00ea4cc1 call 0xea4d59
```

## Acceptance
The per-RVA result in [acceptance-t294.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t294.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-294` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
