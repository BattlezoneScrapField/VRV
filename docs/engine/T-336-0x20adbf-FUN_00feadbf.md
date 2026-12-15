# FUN_00feadbf (0x20adbf)

- Ticket: T-336
- RVA: `0x20adbf` / VA: `0xfeadbf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 27 instructions
- Body SHA256: `3602f98dbbf85c3520e2f8d716114b0fc12bf008dce22dbc3f712e7a9f75646d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x20adbf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20adbf.txt`

<!-- procedure-contracts: 0x20adbf -->

## Observed static contract
- Direct callees observed: 0x22ac8 (FUN_00e02ac8), 0x178c0 (operator=), 0x209a82 (FUN_00fe9a82), 0x33816b (FUN_0111816b)
- Direct callers observed (2 total): 0x11f7f9 (unnamed), 0x20b5be (FUN_00feb58d)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:5, mov:4, call:4, pop:4, lea:3, jne:2, test:1, cmp:1, inc:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe02ac8, 0xfeae03, 0xfeaddd, 0xdf78c0, 0xfe9a82, 0x11af01c, 0x111816b

## Supported behavioral claims
This body a 27-instruction body over 72 retained bytes with 2 observed direct callers. Mnemonic profile: push:5, mov:4, call:4, pop:4, lea:3, jne:2, test:1, cmp:1. Branch census: {"calls_direct": 4, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x22ac8 (FUN_00e02ac8), 0x178c0 (operator=), 0x209a82 (FUN_00fe9a82), 0x33816b (FUN_0111816b). Direct callers (sample): 0x11f7f9 (unnamed), 0x20b5be (FUN_00feb58d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x20adbf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00feadbf push ebx
00feadc0 push esi
00feadc1 mov esi ecx
00feadc3 push edi
00feadc4 lea edi [esi + 4]
00feadc7 mov edx edi
00feadc9 lea ecx [esi + 0x1c]
00feadcc call 0xe02ac8
00feadd1 test al al
00feadd3 jne 0xfeae03
00feadd5 cmp byte ptr [esi + 0x78] al
00feadd8 jne 0xfeaddd
00feadda inc dword ptr [esi + 0x68]
00feaddd push edi
00feadde lea ecx [esi + 0x1c]
00feade1 mov byte ptr [esi + 0x78] 1
00feade5 call 0xdf78c0
00feadea and dword ptr [0x12a240c] 0
00feadf1 mov ecx esi
00feadf3 call 0xfe9a82
00feadf8 push 0x11af01c
00feadfd call 0x111816b
00feae02 pop ecx
00feae03 pop edi
00feae04 pop esi
00feae05 pop ebx
00feae06 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
