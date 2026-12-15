# FUN_00eaab6a (0xcab6a)

- Ticket: T-330
- RVA: `0xcab6a` / VA: `0xeaab6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1101 bytes, decoded 1101 bytes, 317 instructions
- Body SHA256: `c48f659339e0be94771e34c0b36fdd20dfaddb0c39095368baad89c96db58721`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xcab6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcab6a.txt`

<!-- procedure-contracts: 0xcab6a -->

## Observed static contract
- Direct callees observed: 0x156ad3 (FUN_00f36ad3), 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xe868 (FUN_00dee868), 0xca1e (FUN_00deca1e), 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 21, "calls_indirect": 3, "jumps_conditional": 42, "jumps_direct": 18, "returns": 1}`
- Mnemonic profile: mov:106, je:26, call:24, test:23, cmp:18, jmp:18, movss:16, xor:15, jne:10, push:9, and:7, mulss:5
- SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss
- Stack memory operands: 27
- Image immediates referenced: 0x123c034, 0xeaad82, 0xeaabe8, 0xeaabe8, 0x11fd478, 0x11fd1d4, 0xeaabe8, 0xf36ad3

## Supported behavioral claims
This body a 317-instruction body over 1101 retained bytes with 0 observed direct callers. Mnemonic profile: mov:106, je:26, call:24, test:23, cmp:18, jmp:18, movss:16, xor:15. Branch census: {"calls_direct": 21, "calls_indirect": 3, "jumps_conditional": 42, "jumps_direct": 18, "returns": 1}. Resolved callees (sample): 0x156ad3 (FUN_00f36ad3), 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xe868 (FUN_00dee868). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss. These are static observations from the retained linear decode of 0xcab6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 317 instructions)
```asm
00eaab6a push ebp
00eaab6b mov ebp esp
00eaab6d sub esp 0x1c
00eaab70 mov eax dword ptr [0x123c034]
00eaab75 xor eax ebp
00eaab77 mov dword ptr [ebp - 4] eax
00eaab7a push ebx
00eaab7b push esi
00eaab7c push edi
00eaab7d mov edi ecx
00eaab7f xor eax eax
00eaab81 cmp dword ptr [edi + 0x1c] eax
00eaab84 je 0xeaad82
00eaab8a mov ecx dword ptr [edi + 0x34]
00eaab8d mov esi eax
00eaab8f mov dword ptr [ebp - 0x1c] esi
00eaab92 mov eax dword ptr [ecx]
00eaab94 call dword ptr [eax + 0x1a0]
00eaab9a test eax eax
00eaab9c je 0xeaabe8
00eaab9e cmp dword ptr [eax + 0x20] 0x534e4950
00eaaba5 jne 0xeaabe8
00eaaba7 mov edx dword ptr [0x12a8e18]
00eaabad mov ecx dword ptr [edi + 0x34]
00eaabb0 movss xmm0 dword ptr [edx + 0xc8]
00eaabb8 mulss xmm0 dword ptr [0x11fd478]
00eaabc0 addss xmm0 dword ptr [0x11fd1d4]
00eaabc8 cvttss2si eax xmm0
00eaabcc add eax dword ptr [ecx + 0x53c]
00eaabd2 cmp eax dword ptr [edx + 0x60]
00eaabd5 jle 0xeaabe8
00eaabd7 call 0xf36ad3
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
