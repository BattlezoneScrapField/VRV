# FUN_00eaefaf (0xcefaf)

- Ticket: T-391
- RVA: `0xcefaf` / VA: `0xeaefaf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 179 bytes, decoded 179 bytes, 47 instructions
- Body SHA256: `aeadf22df11dfe24aeac3d6a6b30c37f4e1971526e13615d1f59cd13f48ec77b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-391-0xcefaf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcefaf.txt`

<!-- procedure-contracts: 0xcefaf -->

## Observed static contract
- Direct callees observed: 0x271b54 (FUN_01051b54), 0xe6069 (FUN_00ec6069)
- Direct callers observed (2 total): 0xcf0f3 (FUN_00eaf062), 0xcf673 (FUN_00eaf457)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:11, movss:11, push:6, pop:4, call:3, addss:2, subss:2, sub:1, or:1, test:1, je:1, lea:1
- SSE/FPU mnemonics: addss, movss, subss
- Stack memory operands: 6
- Image immediates referenced: 0xeaf05b, 0x1051b54, 0xec6069

## Supported behavioral claims
This body a 47-instruction body over 179 retained bytes with 2 observed direct callers. Mnemonic profile: mov:11, movss:11, push:6, pop:4, call:3, addss:2, subss:2, sub:1, or:1, test:1, je:1, lea:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x271b54 (FUN_01051b54), 0xe6069 (FUN_00ec6069). Direct callers (sample): 0xcf0f3 (FUN_00eaf062), 0xcf673 (FUN_00eaf457). SSE/FPU mnemonics: addss, movss, subss. These are static observations from the retained linear decode of 0xcefaf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00eaefaf push ebp
00eaefb0 mov ebp esp
00eaefb2 sub esp 0xc
00eaefb5 push ebx
00eaefb6 push esi
00eaefb7 push edi
00eaefb8 mov edi ecx
00eaefba mov bl 1
00eaefbc mov esi dword ptr [edi + 0x14]
00eaefbf or dword ptr [esi + 0xfc] 5
00eaefc6 mov ecx dword ptr [edi + 0x14]
00eaefc9 mov eax dword ptr [ecx]
00eaefcb call dword ptr [eax + 0x108]
00eaefd1 test al al
00eaefd3 je 0xeaf05b
00eaefd9 mov eax dword ptr [edi + 0x14]
00eaefdc lea ecx [ebp - 4]
00eaefdf movss xmm2 dword ptr [esi + 0x88]
00eaefe7 xor edx edx
00eaefe9 movss xmm1 dword ptr [esi + 0x84]
00eaeff1 push 0
00eaeff3 mov eax dword ptr [eax + 0x478]
00eaeff9 movss xmm0 dword ptr [eax + 0x3714]
00eaf001 movss dword ptr [ebp - 8] xmm0
00eaf006 movss xmm0 dword ptr [esi + 0x80]
00eaf00e call 0x1051b54
00eaf013 movss xmm1 dword ptr [ebp - 4]
00eaf018 addss xmm1 dword ptr [ebp - 8]
00eaf01d movss xmm0 dword ptr [esi + 0x84]
00eaf025 pop ecx
00eaf026 push 0
00eaf028 mov ecx edi
```

## Acceptance
The per-RVA result in [acceptance-t391.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t391.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-391` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
