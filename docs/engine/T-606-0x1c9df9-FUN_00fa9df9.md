# FUN_00fa9df9 (0x1c9df9)

- Ticket: T-606
- RVA: `0x1c9df9` / VA: `0xfa9df9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 196 bytes, decoded 196 bytes, 47 instructions
- Body SHA256: `b74ba1ac079a8d3aa88177ed54e14fde044409155ab487e4b829498153149bfd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c9df9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c9df9.txt`

<!-- procedure-contracts: 0x1c9df9 -->

## Observed static contract
- Direct callees observed: 0x3169a7 (FUN_010f69a7), 0x1df166 (FUN_00fbf166), 0x20b477 (FUN_00feb477), 0x20a1ce (FUN_00fea1ce), 0x1cdac6 (FUN_00fadac6), 0x1cdd80 (FUN_00fadd80), 0x1cc29f (FUN_00fac29f), 0x1ce88a (FUN_00fae88a)
- Direct callers observed (1 total): 0x1c7967 (unnamed)
- Branch census: `{"calls_direct": 14, "jumps_conditional": 7, "jumps_direct": 2, "returns": 2}`
- Mnemonic profile: call:14, cmp:6, mov:6, push:5, je:4, ret:2, jmp:2, jne:1, xor:1, pop:1, test:1, js:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfa9e32, 0x1198f08, 0x10f69a7, 0x11af764, 0xfbf166, 0xfeb477, 0xfea1ce, 0xfa9e42

## Supported behavioral claims
A 47-instruction body over 196 retained bytes with 1 observed direct caller. Mnemonic profile: call:14, cmp:6, mov:6, push:5, je:4, ret:2, jmp:2, jne:1, xor:1, pop:1, test:1, js:1. Branch census: {"calls_direct": 14, "jumps_conditional": 7, "jumps_direct": 2, "returns": 2}. Resolved callees (sample): 0x3169a7 (FUN_010f69a7), 0x1df166 (FUN_00fbf166), 0x20b477 (FUN_00feb477), 0x20a1ce (FUN_00fea1ce), 0x1cdac6 (FUN_00fadac6), 0x1cdd80 (FUN_00fadd80). Direct callers (sample): 0x1c7967 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c9df9; no runtime behavior is claimed.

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
00fa9df9 cmp byte ptr [0x12a229a] 0
00fa9e00 mov byte ptr [0x129a615] 0
00fa9e07 jne 0xfa9e32
00fa9e09 mov ecx 0x1198f08
00fa9e0e call 0x10f69a7
00fa9e13 push 0x1383
00fa9e18 mov edx 0x11af764
00fa9e1d xor ecx ecx
00fa9e1f call 0xfbf166
00fa9e24 pop ecx
00fa9e25 call 0xfeb477
00fa9e2a push 0
00fa9e2c call 0xfea1ce
00fa9e31 ret
00fa9e32 cmp byte ptr [0x129aa0d] 0
00fa9e39 je 0xfa9e42
00fa9e3b call 0xfadac6
00fa9e40 jmp 0xfa9e47
00fa9e42 call 0xfadd80
00fa9e47 call 0xfac29f
00fa9e4c mov ecx dword ptr [0x129b31c]
00fa9e52 call 0xfae88a
00fa9e57 call 0xfaca41
00fa9e5c cmp byte ptr [0x129aa0d] 0
00fa9e63 je 0xfa9e6c
00fa9e65 call 0xfabc24
00fa9e6a jmp 0xfa9e8a
00fa9e6c cmp dword ptr [0x129a9b4] 0
00fa9e73 je 0xfa9e8a
00fa9e75 push -1
00fa9e77 push ecx
00fa9e78 call 0xfa65ca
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
