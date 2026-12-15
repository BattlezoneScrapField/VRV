# FUN_00eb17fb (0xd17fb)

- Ticket: T-333
- RVA: `0xd17fb` / VA: `0xeb17fb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 131 bytes, decoded 131 bytes, 37 instructions
- Body SHA256: `84da0c2b7b56903867a428a33243ca12df0bfd2ac5e65914e037912d17af31cf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd17fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd17fb.txt`

<!-- procedure-contracts: 0xd17fb -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:3, pop:3, call:3, movss:3, jne:2, subss:2, mulss:2, cmp:1, je:1, test:1, jmp:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xeb187b, 0xf36c88, 0xeb1829, 0xeb187b, 0xeb187b, 0xdeabb1, 0xdeabb1, 0x11fd6ec

## Supported behavioral claims
This body a 37-instruction body over 131 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:3, pop:3, call:3, movss:3, jne:2, subss:2, mulss:2. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd17fb; no runtime behavior is claimed.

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
00eb17fb push esi
00eb17fc push edi
00eb17fd mov edi ecx
00eb17ff push 0x13
00eb1801 pop esi
00eb1802 cmp dword ptr [edi + 0x11c] esi
00eb1808 je 0xeb187b
00eb180a mov ecx dword ptr [edi + 0x124]
00eb1810 call 0xf36c88
00eb1815 mov ecx eax
00eb1817 mov dword ptr [edi + 0xb4] ecx
00eb181d test ecx ecx
00eb181f jne 0xeb1829
00eb1821 mov dword ptr [edi + 0x12c] esi
00eb1827 jmp 0xeb187b
00eb1829 mov eax dword ptr [edi + 0x11c]
00eb182f dec eax
00eb1830 sub eax 1
00eb1833 jne 0xeb187b
00eb1835 call 0xdeabb1
00eb183a mov ecx dword ptr [edi + 0x14]
00eb183d lea esi [eax + 0x30]
00eb1840 call 0xdeabb1
00eb1845 movss xmm0 dword ptr [eax + 0x30]
00eb184a movss xmm1 dword ptr [eax + 0x38]
00eb184f subss xmm0 dword ptr [esi]
00eb1853 subss xmm1 dword ptr [esi + 8]
00eb1858 mulss xmm0 xmm0
00eb185c mulss xmm1 xmm1
00eb1860 addss xmm1 xmm0
00eb1864 movss xmm0 dword ptr [0x11fd6ec]
00eb186c comiss xmm0 xmm1
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
