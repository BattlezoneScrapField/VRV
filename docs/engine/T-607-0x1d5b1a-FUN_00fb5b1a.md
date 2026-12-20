# FUN_00fb5b1a (0x1d5b1a)

- Ticket: T-607
- RVA: `0x1d5b1a` / VA: `0xfb5b1a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 105 bytes, decoded 105 bytes, 23 instructions
- Body SHA256: `86fe01f18b197dff10c44a85393c0b47f5b30f1bea8147fd5eaa412eb162e502`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d5b1a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d5b1a.txt`

<!-- procedure-contracts: 0x1d5b1a -->

## Observed static contract
- Direct callees observed: 0x1df166 (FUN_00fbf166), 0x1ea3f3 (FUN_00fca3f3), 0x1e56f2 (FUN_00fc56f2), 0x1edabc (FUN_00fcdabc), 0x1c757b (FUN_00fa757b), 0x1bd0e2 (FUN_00f9d0e2)
- Direct callers observed (1 total): 0xfc0cc (FUN_00edc06f)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:7, call:6, push:3, pop:3, cmp:1, je:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb5b52, 0x123da00, 0x11b1410, 0xfbf166, 0xfca3f3, 0xfc56f2, 0xfcdabc, 0xfa757b

## Supported behavioral claims
A 23-instruction body over 105 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, call:6, push:3, pop:3, cmp:1, je:1, and:1, ret:1. Branch census: {"calls_direct": 6, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1df166 (FUN_00fbf166), 0x1ea3f3 (FUN_00fca3f3), 0x1e56f2 (FUN_00fc56f2), 0x1edabc (FUN_00fcdabc), 0x1c757b (FUN_00fa757b), 0x1bd0e2 (FUN_00f9d0e2). Direct callers (sample): 0xfc0cc (FUN_00edc06f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d5b1a; no runtime behavior is claimed.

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
00fb5b1a cmp byte ptr [0x129aa0d] 0
00fb5b21 push ebx
00fb5b22 mov bl byte ptr [0x129aa1d]
00fb5b28 mov byte ptr [0x129aa1d] 1
00fb5b2f je 0xfb5b52
00fb5b31 and dword ptr [0x123da00] 0
00fb5b38 mov edx 0x11b1410
00fb5b3d push 0x29f
00fb5b42 push 6
00fb5b44 pop ecx
00fb5b45 call 0xfbf166
00fb5b4a pop ecx
00fb5b4b mov byte ptr [0x129aa0d] 0
00fb5b52 call 0xfca3f3
00fb5b57 mov ecx dword ptr [0x12a21a0]
00fb5b5d call 0xfc56f2
00fb5b62 call 0xfcdabc
00fb5b67 call 0xfa757b
00fb5b6c call 0xf9d0e2
00fb5b71 mov byte ptr [0x129aa1d] bl
00fb5b77 mov dword ptr [0x123d734] 1
00fb5b81 pop ebx
00fb5b82 ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
