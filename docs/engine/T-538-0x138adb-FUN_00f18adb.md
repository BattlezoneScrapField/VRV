# FUN_00f18adb (0x138adb)

- Ticket: T-538
- RVA: `0x138adb` / VA: `0xf18adb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `4fcffd7a8097d3aa22f6187a9796ba3035ae2ccd4f21eab2dd035149c6d558b4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-538-0x138adb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x138adb.txt`

<!-- procedure-contracts: 0x138adb -->

## Observed static contract
- Direct callees observed: 0x271a71 (FUN_01051a71)
- Direct callers observed (3 total): 0x13881f (FUN_00f187f3), 0x139eb6 (FUN_00f19e8b), 0x13aa8f (FUN_00f1a9b9)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:7, je:4, test:3, call:3, push:2, and:2, cmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf18afe, 0xf18afe, 0x1051a71, 0xf18b0a, 0xf18b21

## Supported behavioral claims
A 24-instruction body over 79 retained bytes with 3 observed direct callers. Mnemonic profile: mov:7, je:4, test:3, call:3, push:2, and:2, cmp:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x271a71 (FUN_01051a71). Direct callers (sample): 0x13881f (FUN_00f187f3), 0x139eb6 (FUN_00f19e8b), 0x13aa8f (FUN_00f1a9b9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x138adb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00f18adb push esi
00f18adc mov esi ecx
00f18ade mov eax dword ptr [esi + 0x9a4]
00f18ae4 mov ecx eax
00f18ae6 test eax eax
00f18ae8 je 0xf18afe
00f18aea cmp dword ptr [eax + 0x160] 0
00f18af1 je 0xf18afe
00f18af3 call 0x1051a71
00f18af8 mov ecx dword ptr [esi + 0x9a4]
00f18afe test ecx ecx
00f18b00 je 0xf18b0a
00f18b02 mov eax dword ptr [ecx]
00f18b04 call dword ptr [eax + 0x8c]
00f18b0a and dword ptr [esi + 0x9a4] 0
00f18b11 mov ecx dword ptr [esi + 0x9a0]
00f18b17 test ecx ecx
00f18b19 je 0xf18b21
00f18b1b mov eax dword ptr [ecx]
00f18b1d push 1
00f18b1f call dword ptr [eax]
00f18b21 and dword ptr [esi + 0x9a0] 0
00f18b28 pop esi
00f18b29 ret
```

## Acceptance
The per-RVA result in [acceptance-t538.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t538.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-538` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
