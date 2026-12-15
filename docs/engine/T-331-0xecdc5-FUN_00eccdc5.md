# FUN_00eccdc5 (0xecdc5)

- Ticket: T-331
- RVA: `0xecdc5` / VA: `0xeccdc5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 540 bytes, decoded 540 bytes, 138 instructions
- Body SHA256: `c5f71ce6c56b0d8bdbb07bfe3f74ca61388aa5b63444df0ee3f548fef92dfd40`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xecdc5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xecdc5.txt`

<!-- procedure-contracts: 0xecdc5 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x155399 (FUN_00f35399), 0x11749 (FUN_00df1749), 0xabb1 (FUN_00deabb1), 0xa61c3 (FUN_00e861c3), 0xca48 (FUN_00deca48), 0xabb1 (FUN_00deabb1), 0x155399 (FUN_00f35399)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 11, "calls_indirect": 1, "jumps_conditional": 14, "returns": 1}`
- Mnemonic profile: mov:44, call:12, push:10, movss:9, test:7, cmp:6, je:5, jne:5, pop:5, mulss:4, xor:3, subss:3
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 23
- Image immediates referenced: 0x123c034, 0xf36c88, 0xecce1f, 0xf35399, 0xeccfa5, 0xeccfa5, 0xdf1749, 0xeccfa5

## Supported behavioral claims
This body a 138-instruction body over 540 retained bytes with 0 observed direct callers. Mnemonic profile: mov:44, call:12, push:10, movss:9, test:7, cmp:6, je:5, jne:5. Branch census: {"calls_direct": 11, "calls_indirect": 1, "jumps_conditional": 14, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x155399 (FUN_00f35399), 0x11749 (FUN_00df1749), 0xabb1 (FUN_00deabb1), 0xa61c3 (FUN_00e861c3), 0xca48 (FUN_00deca48). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xecdc5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 138 instructions)
```asm
00eccdc5 push ebp
00eccdc6 mov ebp esp
00eccdc8 sub esp 0x820
00eccdce mov eax dword ptr [0x123c034]
00eccdd3 xor eax ebp
00eccdd5 mov dword ptr [ebp - 4] eax
00eccdd8 push ebx
00eccdd9 push esi
00eccdda push edi
00eccddb mov edi ecx
00eccddd mov eax dword ptr [edi + 0x14]
00eccde0 mov ecx dword ptr [edi + 0x7c]
00eccde3 mov eax dword ptr [eax + 0x2e8]
00eccde9 and eax 0xf
00eccdec mov dword ptr [ebp - 0x814] eax
00eccdf2 call 0xf36c88
00eccdf7 mov esi eax
00eccdf9 xor ebx ebx
00eccdfb mov dword ptr [ebp - 0x810] ebx
00ecce01 test esi esi
00ecce03 je 0xecce1f
00ecce05 movzx ecx word ptr [esi + 0x4a8]
00ecce0c mov eax dword ptr [ebp - 0x814]
00ecce12 btr ecx eax
00ecce15 push ecx
00ecce16 mov ecx esi
00ecce18 call 0xf35399
00ecce1d mov esi ebx
00ecce1f mov edx dword ptr [edi + 0x14]
00ecce22 mov ecx dword ptr [edx + 0x494]
00ecce28 test ecx ecx
00ecce2a js 0xeccfa5
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
