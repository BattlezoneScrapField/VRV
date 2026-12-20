# FUN_00fa6d3b (0x1c6d3b)

- Ticket: T-606
- RVA: `0x1c6d3b` / VA: `0xfa6d3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 165 bytes, decoded 165 bytes, 43 instructions
- Body SHA256: `1979fb322f53f5bcc2bca6e7f12d1597088d6d419b9871c5b0976cbf38770f56`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c6d3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c6d3b.txt`

<!-- procedure-contracts: 0x1c6d3b -->

## Observed static contract
- Direct callees observed: 0x20b477 (FUN_00feb477), 0x20a38e (FUN_00fea38e), 0x1ea3f3 (FUN_00fca3f3), 0x3169a7 (FUN_010f69a7), 0x3169a7 (FUN_010f69a7), 0x1d323d (FUN_00fb323d), 0x3333aa (FUN_011133aa), 0x3169a7 (FUN_010f69a7)
- Direct callers observed (3 total): 0x123d4e (FUN_00f0368d), 0x1d4281 (unnamed), 0x20aa0e (FUN_00fea53b)
- Branch census: `{"calls_direct": 12, "jumps_conditional": 5, "jumps_direct": 1, "returns": 3}`
- Mnemonic profile: call:12, mov:8, je:4, cmp:4, pop:4, push:3, ret:3, test:1, jmp:1, xor:1, inc:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfeb477, 0xfea38e, 0xfa6d64, 0xfa6d58, 0xfca3f3, 0x1198f08, 0x10f69a7, 0xfa6d94

## Supported behavioral claims
A 43-instruction body over 165 retained bytes with 3 observed direct callers. Mnemonic profile: call:12, mov:8, je:4, cmp:4, pop:4, push:3, ret:3, test:1, jmp:1, xor:1, inc:1, jne:1. Branch census: {"calls_direct": 12, "jumps_conditional": 5, "jumps_direct": 1, "returns": 3}. Resolved callees (sample): 0x20b477 (FUN_00feb477), 0x20a38e (FUN_00fea38e), 0x1ea3f3 (FUN_00fca3f3), 0x3169a7 (FUN_010f69a7), 0x3169a7 (FUN_010f69a7), 0x1d323d (FUN_00fb323d). Direct callers (sample): 0x123d4e (FUN_00f0368d), 0x1d4281 (unnamed), 0x20aa0e (FUN_00fea53b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c6d3b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00fa6d3b push ecx
00fa6d3c call 0xfeb477
00fa6d41 call 0xfea38e
00fa6d46 test al al
00fa6d48 je 0xfa6d64
00fa6d4a cmp byte ptr [0x12a229a] 0
00fa6d51 je 0xfa6d58
00fa6d53 call 0xfca3f3
00fa6d58 mov ecx 0x1198f08
00fa6d5d call 0x10f69a7
00fa6d62 pop ecx
00fa6d63 ret
00fa6d64 cmp byte ptr [0x12a21e1] 0
00fa6d6b je 0xfa6d94
00fa6d6d mov ecx 0x11b118c
00fa6d72 call 0x10f69a7
00fa6d77 call 0xfb323d
00fa6d7c mov ecx 0x11b119c
00fa6d81 call 0x11133aa
00fa6d86 mov byte ptr [0x129a615] 1
00fa6d8d push 0x1df7
00fa6d92 jmp 0xfa6db6
00fa6d94 cmp byte ptr [0x12a229a] 0
00fa6d9b je 0xfa6dc6
00fa6d9d mov ecx 0x11b11bc
00fa6da2 call 0x10f69a7
00fa6da7 mov ecx 0x11b11d0
00fa6dac call 0x10f69a7
00fa6db1 push 0x1dff
00fa6db6 xor ecx ecx
00fa6db8 mov edx 0x11af764
00fa6dbd inc ecx
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
