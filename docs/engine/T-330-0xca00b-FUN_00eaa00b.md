# FUN_00eaa00b (0xca00b)

- Ticket: T-330
- RVA: `0xca00b` / VA: `0xeaa00b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 113 bytes, decoded 113 bytes, 37 instructions
- Body SHA256: `49d3168194f7659794d6fb1de25d96eb13fd3abe6c5a1d8ef8dd812d2836d205`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xca00b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca00b.txt`

<!-- procedure-contracts: 0xca00b -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:3, cmp:3, jne:3, pop:3, call:3, movss:3, subss:2, mulss:2, xor:1, ret:1, test:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 2
- Image immediates referenced: 0xeaa02a, 0xeaa030, 0xeaa023, 0xdeb37d, 0xeaa023, 0xdeabb1, 0xdeabb1, 0xeaa025

## Supported behavioral claims
This body a 37-instruction body over 113 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:3, cmp:3, jne:3, pop:3, call:3, movss:3, subss:2. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xca00b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00eaa00b push ebp
00eaa00c mov ebp esp
00eaa00e push edi
00eaa00f mov edi ecx
00eaa011 mov eax dword ptr [edi + 0x34]
00eaa014 cmp dword ptr [eax + 0x590] 2
00eaa01b jne 0xeaa02a
00eaa01d cmp dword ptr [ebp + 8] 7
00eaa021 jne 0xeaa030
00eaa023 xor al al
00eaa025 pop edi
00eaa026 pop ebp
00eaa027 ret 4
00eaa02a cmp dword ptr [ebp + 8] 3
00eaa02e jne 0xeaa023
00eaa030 mov ecx dword ptr [edi + 0x74]
00eaa033 call 0xdeb37d
00eaa038 test eax eax
00eaa03a je 0xeaa023
00eaa03c push esi
00eaa03d mov ecx eax
00eaa03f call 0xdeabb1
00eaa044 mov ecx dword ptr [edi + 0x34]
00eaa047 lea esi [eax + 0x30]
00eaa04a call 0xdeabb1
00eaa04f movss xmm0 dword ptr [eax + 0x30]
00eaa054 movss xmm1 dword ptr [eax + 0x38]
00eaa059 subss xmm0 dword ptr [esi]
00eaa05d subss xmm1 dword ptr [esi + 8]
00eaa062 pop esi
00eaa063 mulss xmm0 xmm0
00eaa067 mulss xmm1 xmm1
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
