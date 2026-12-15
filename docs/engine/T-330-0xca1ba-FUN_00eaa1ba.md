# FUN_00eaa1ba (0xca1ba)

- Ticket: T-330
- RVA: `0xca1ba` / VA: `0xeaa1ba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 141 bytes, decoded 141 bytes, 42 instructions
- Body SHA256: `581e9f776fa13ab9a42ca2f9024dcaaed90c24b761090be5a4b651881b7c670c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xca1ba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca1ba.txt`

<!-- procedure-contracts: 0xca1ba -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0xca693 (FUN_00eaa625)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, call:4, movss:3, mulss:3, push:2, je:2, cmp:2, add:2, subss:2, addss:2, pop:2, test:1
- SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xdeb37d, 0xeaa242, 0xeaa242, 0xdeabb1, 0xdeabb1, 0xeaa242, 0x11fd1d4

## Supported behavioral claims
This body a 42-instruction body over 141 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, call:4, movss:3, mulss:3, push:2, je:2, cmp:2, add:2. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xca693 (FUN_00eaa625). SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss. These are static observations from the retained linear decode of 0xca1ba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00eaa1ba push esi
00eaa1bb push edi
00eaa1bc mov edi ecx
00eaa1be mov ecx dword ptr [edi + 0x70]
00eaa1c1 call 0xdeb37d
00eaa1c6 mov ecx dword ptr [edi + 0x74]
00eaa1c9 mov esi eax
00eaa1cb call 0xdeb37d
00eaa1d0 test esi esi
00eaa1d2 je 0xeaa242
00eaa1d4 cmp eax esi
00eaa1d6 je 0xeaa242
00eaa1d8 mov ecx esi
00eaa1da call 0xdeabb1
00eaa1df mov ecx dword ptr [edi + 0x34]
00eaa1e2 lea esi [eax + 0x30]
00eaa1e5 call 0xdeabb1
00eaa1ea movss xmm0 dword ptr [eax + 0x38]
00eaa1ef add eax 0x30
00eaa1f2 subss xmm0 dword ptr [esi + 8]
00eaa1f7 movss xmm1 dword ptr [eax]
00eaa1fb subss xmm1 dword ptr [esi]
00eaa1ff mulss xmm0 xmm0
00eaa203 mulss xmm1 xmm1
00eaa207 addss xmm0 xmm1
00eaa20b comiss xmm0 dword ptr [edi + 0x68]
00eaa20f jbe 0xeaa242
00eaa211 mov edx dword ptr [0x12a8e18]
00eaa217 mov eax dword ptr [edi + 0x34]
00eaa21a movss xmm0 dword ptr [edx + 0xc8]
00eaa222 mulss xmm0 dword ptr [edi + 0x6c]
00eaa227 addss xmm0 dword ptr [0x11fd1d4]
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
