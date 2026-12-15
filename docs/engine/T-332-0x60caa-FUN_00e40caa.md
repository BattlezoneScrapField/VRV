# FUN_00e40caa (0x60caa)

- Ticket: T-332
- RVA: `0x60caa` / VA: `0xe40caa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 135 bytes, decoded 135 bytes, 52 instructions
- Body SHA256: `2b4646aa063da8ccd2dc83c725d500145f0d469dcd6c2a40d892b417012aeee8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x60caa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x60caa.txt`

<!-- procedure-contracts: 0x60caa -->

## Observed static contract
- Direct callees observed: 0x5dd64 (FUN_00e3dd64), 0x5de5e (FUN_00e3de5e), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:20, push:9, call:4, pop:4, xor:3, lea:3, sub:1, cmp:1, jne:1, inc:1, add:1, test:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x123c034, 0xe40d24, 0x11335dc, 0xe3dd64, 0xe40d23, 0xe3de5e, 0xe52e4c

## Supported behavioral claims
This body a 52-instruction body over 135 retained bytes with 0 observed direct callers. Mnemonic profile: mov:20, push:9, call:4, pop:4, xor:3, lea:3, sub:1, cmp:1. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x5dd64 (FUN_00e3dd64), 0x5de5e (FUN_00e3de5e), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x60caa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00e40caa push ebp
00e40cab mov ebp esp
00e40cad sub esp 0x20
00e40cb0 mov eax dword ptr [0x123c034]
00e40cb5 xor eax ebp
00e40cb7 mov dword ptr [ebp - 4] eax
00e40cba mov eax dword ptr [ebp + 0xc]
00e40cbd push edi
00e40cbe mov edi dword ptr [ebp + 8]
00e40cc1 cmp dword ptr [eax + 0x24] 3
00e40cc5 jne 0xe40d24
00e40cc7 mov eax dword ptr [eax + 0x20]
00e40cca push ebx
00e40ccb push 0xc
00e40ccd push 0
00e40ccf mov ebx dword ptr [eax + 4]
00e40cd2 lea eax [ebp - 0x10]
00e40cd5 push eax
00e40cd6 call dword ptr [0x11335dc]
00e40cdc lea eax [ebp - 0x10]
00e40cdf mov dword ptr [ebp - 0x10] 8
00e40ce6 xor edx edx
00e40ce8 mov dword ptr [ebp - 0xc] ebx
00e40ceb push eax
00e40cec inc edx
00e40ced mov ecx edi
00e40cef call 0xe3dd64
00e40cf4 add esp 0x10
00e40cf7 test eax eax
00e40cf9 je 0xe40d23
00e40cfb push esi
00e40cfc mov esi dword ptr [eax + 0x1c]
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
