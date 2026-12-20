# FUN_00ed8dfc (0xf8dfc)

- Ticket: T-628
- RVA: `0xf8dfc` / VA: `0xed8dfc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 23 instructions
- Body SHA256: `eb02479763115de9099905cddbd6498eaed9ac964a9e437ee6e6d98f6abdd73a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-628-0xf8dfc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf8dfc.txt`

<!-- procedure-contracts: 0xf8dfc -->

## Observed static contract
- Direct callees observed: 0xfc76a (FUN_00edc76a)
- Direct callers observed (1 total): 0x7392b (unnamed)
- Branch census: `{"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:6, call:5, pop:2, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x113316c, 0x1185e00, 0x11331cc, 0x113318c, 0xedc76a, 0xed8e4b, 0x1133a40

## Supported behavioral claims
A 23-instruction body over 86 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, push:6, call:5, pop:2, cmp:1, je:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xfc76a (FUN_00edc76a). Direct callers (sample): 0x7392b (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf8dfc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00ed8dfc push ebp
00ed8dfd mov ebp esp
00ed8dff push esi
00ed8e00 call dword ptr [0x113316c]
00ed8e06 push 0x1185e00
00ed8e0b mov dword ptr [0x65ee3a4] eax
00ed8e10 mov byte ptr [0x126aece] 0
00ed8e17 call dword ptr [0x11331cc]
00ed8e1d call dword ptr [0x113318c]
00ed8e23 push ecx
00ed8e24 push dword ptr [ebp + 0x10]
00ed8e27 mov ecx dword ptr [ebp + 8]
00ed8e2a mov dword ptr [0x13dc26c] eax
00ed8e2f call 0xedc76a
00ed8e34 cmp byte ptr [0x126aece] 0
00ed8e3b mov esi eax
00ed8e3d je 0xed8e4b
00ed8e3f push dword ptr [0x65ee3a4]
00ed8e45 call dword ptr [0x1133a40]
00ed8e4b mov eax esi
00ed8e4d pop esi
00ed8e4e pop ebp
00ed8e4f ret 0x10
```

## Acceptance
The per-RVA result in [acceptance-t628.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t628.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-628` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
