# FUN_00f7bcb6 (0x19bcb6)

- Ticket: T-338
- RVA: `0x19bcb6` / VA: `0xf7bcb6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 31 instructions
- Body SHA256: `78229578bfb904e4f2f584415a5e9ffba29f1698d3276b1e748c1c5e1571c0e2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x19bcb6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19bcb6.txt`

<!-- procedure-contracts: 0x19bcb6 -->

## Observed static contract
- Direct callees observed: 0x1d32b (FUN_00dfd32b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: mov:6, je:5, push:4, test:4, pop:4, cmp:3, jne:2, call:1, shr:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf7bd04, 0xf7bd04, 0xdfd32b, 0xf7bd04, 0x123d72c, 0xf7bd04, 0xf7bd07, 0xf7bd07

## Supported behavioral claims
This body a 31-instruction body over 84 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, je:5, push:4, test:4, pop:4, cmp:3, jne:2, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x1d32b (FUN_00dfd32b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19bcb6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00f7bcb6 push ebp
00f7bcb7 mov ebp esp
00f7bcb9 push esi
00f7bcba mov esi dword ptr [ebp + 8]
00f7bcbd test esi esi
00f7bcbf je 0xf7bd04
00f7bcc1 test dword ptr [esi + 0x2e8] 0x2000
00f7bccb jne 0xf7bd04
00f7bccd mov ecx esi
00f7bccf call 0xdfd32b
00f7bcd4 test al al
00f7bcd6 jne 0xf7bd04
00f7bcd8 mov ax word ptr [esi + 0x4a0]
00f7bcdf mov cx word ptr [0x123d72c]
00f7bce6 shr ax cl
00f7bce9 test al 1
00f7bceb je 0xf7bd04
00f7bced mov ecx dword ptr [esi + 0x2ec]
00f7bcf3 push 2
00f7bcf5 pop eax
00f7bcf6 cmp ecx 1
00f7bcf9 je 0xf7bd07
00f7bcfb cmp ecx eax
00f7bcfd je 0xf7bd07
00f7bcff cmp ecx 8
00f7bd02 je 0xf7bd07
00f7bd04 push 4
00f7bd06 pop eax
00f7bd07 pop esi
00f7bd08 pop ebp
00f7bd09 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
