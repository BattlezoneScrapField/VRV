# FUN_00f2f2da (0x14f2da)

- Ticket: T-327
- RVA: `0x14f2da` / VA: `0xf2f2da`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 375 bytes, decoded 375 bytes, 122 instructions
- Body SHA256: `5b884ba1834280f2b3c093709ba59f7cbf31c47bfd1572ad9ca9460378ed3fc9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x14f2da.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14f2da.txt`

<!-- procedure-contracts: 0x14f2da -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1c862 (FUN_00dfc862), 0x72e8d (FUN_00e52e8d), 0x1c8cb (FUN_00dfc8cb), 0x1c862 (FUN_00dfc862), 0x72e8d (FUN_00e52e8d), 0x1c862 (FUN_00dfc862), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0xfc09a (FUN_00edc06f)
- Branch census: `{"calls_direct": 21, "jumps_conditional": 12, "returns": 1}`
- Mnemonic profile: mov:32, push:25, call:21, pop:15, test:12, je:12, xor:1, lea:1, imul:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11218b1, 0xe539f5, 0xf2f303, 0xdfc862, 0xe52e8d, 0xf2f31b, 0xdfc8cb, 0xf2f33b

## Supported behavioral claims
This body a 122-instruction body over 375 retained bytes with 1 observed direct callers. Mnemonic profile: mov:32, push:25, call:21, pop:15, test:12, je:12, xor:1, lea:1. Branch census: {"calls_direct": 21, "jumps_conditional": 12, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1c862 (FUN_00dfc862), 0x72e8d (FUN_00e52e8d), 0x1c8cb (FUN_00dfc8cb), 0x1c862 (FUN_00dfc862), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0xfc09a (FUN_00edc06f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14f2da; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 122 instructions)
```asm
00f2f2da push 0
00f2f2dc mov eax 0x11218b1
00f2f2e1 call 0xe539f5
00f2f2e6 mov esi dword ptr [0x126d8b8]
00f2f2ec push 0x28
00f2f2ee pop ebx
00f2f2ef test esi esi
00f2f2f1 je 0xf2f303
00f2f2f3 mov ecx esi
00f2f2f5 call 0xdfc862
00f2f2fa push ebx
00f2f2fb push esi
00f2f2fc call 0xe52e8d
00f2f301 pop ecx
00f2f302 pop ecx
00f2f303 mov ecx dword ptr [0x126d8bc]
00f2f309 xor edi edi
00f2f30b mov dword ptr [0x126d8b8] edi
00f2f311 test ecx ecx
00f2f313 je 0xf2f31b
00f2f315 push ecx
00f2f316 call 0xdfc8cb
00f2f31b mov esi dword ptr [0x126d8b0]
00f2f321 mov dword ptr [0x126d8bc] edi
00f2f327 test esi esi
00f2f329 je 0xf2f33b
00f2f32b mov ecx esi
00f2f32d call 0xdfc862
00f2f332 push ebx
00f2f333 push esi
00f2f334 call 0xe52e8d
00f2f339 pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
