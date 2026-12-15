# FUN_00f2ea0c (0x14ea0c)

- Ticket: T-332
- RVA: `0x14ea0c` / VA: `0xf2ea0c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 414 bytes, decoded 414 bytes, 90 instructions
- Body SHA256: `2f7c56ee492bbed64440bdf1f47172f7a9ef5e4e5741961e6acd63e03a550e1a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x14ea0c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14ea0c.txt`

<!-- procedure-contracts: 0x14ea0c -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x271b54 (FUN_01051b54), 0x21e35d (FUN_00ffe35d), 0x155757 (FUN_00f35757)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:23, movups:16, mov:12, call:6, push:5, lea:5, and:4, pop:4, je:3, test:2, xor:2, sub:1
- SSE/FPU mnemonics: movss, subss
- Stack memory operands: 16
- Image immediates referenced: 0xf2eb99, 0xf36c88, 0xf2ea6a, 0xf2ea6a, 0xf2eb7e, 0xdeabb1, 0x1051b54, 0xffe35d

## Supported behavioral claims
This body a 90-instruction body over 414 retained bytes with 0 observed direct callers. Mnemonic profile: movss:23, movups:16, mov:12, call:6, push:5, lea:5, and:4, pop:4. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x271b54 (FUN_01051b54), 0x21e35d (FUN_00ffe35d), 0x155757 (FUN_00f35757). Direct callers (sample): none observed. SSE/FPU mnemonics: movss, subss. These are static observations from the retained linear decode of 0x14ea0c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 90 instructions)
```asm
00f2ea0c push ebp
00f2ea0d mov ebp esp
00f2ea0f and esp 0xfffffff0
00f2ea12 sub esp 0x6c
00f2ea15 push esi
00f2ea16 mov esi ecx
00f2ea18 mov ecx dword ptr [esi + 0x780]
00f2ea1e test ecx ecx
00f2ea20 je 0xf2eb99
00f2ea26 call 0xf36c88
00f2ea2b or dword ptr [esi + 0xfc] 5
00f2ea32 test eax eax
00f2ea34 je 0xf2ea6a
00f2ea36 cmp dword ptr [eax + 0x47c] 0
00f2ea3d je 0xf2ea6a
00f2ea3f movups xmm0 xmmword ptr [eax + 0x50]
00f2ea43 movups xmmword ptr [esi + 0x50] xmm0
00f2ea47 movups xmm0 xmmword ptr [eax + 0x60]
00f2ea4b movups xmmword ptr [esi + 0x60] xmm0
00f2ea4f movups xmm0 xmmword ptr [eax + 0x70]
00f2ea53 movups xmmword ptr [esi + 0x70] xmm0
00f2ea57 movups xmm0 xmmword ptr [eax + 0x80]
00f2ea5e movups xmmword ptr [esi + 0x80] xmm0
00f2ea65 jmp 0xf2eb7e
00f2ea6a and dword ptr [esi + 0x780] 0
00f2ea71 mov ecx esi
00f2ea73 call 0xdeabb1
00f2ea78 push 1
00f2ea7a lea edx [esp + 0x28]
00f2ea7e lea ecx [esp + 0x18]
00f2ea82 movss xmm2 dword ptr [eax + 0x38]
00f2ea87 movss xmm1 dword ptr [eax + 0x34]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
