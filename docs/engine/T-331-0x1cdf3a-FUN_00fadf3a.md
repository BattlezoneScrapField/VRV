# FUN_00fadf3a (0x1cdf3a)

- Ticket: T-331
- RVA: `0x1cdf3a` / VA: `0xfadf3a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 312 bytes, decoded 312 bytes, 83 instructions
- Body SHA256: `00b98e50a64d04cd4c7a0ee1bc22802f44eaa4068fb8570cb246ebb3ae59ee37`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x1cdf3a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cdf3a.txt`

<!-- procedure-contracts: 0x1cdf3a -->

## Observed static contract
- Direct callees observed: 0x1c6297 (FUN_00fa6297), 0x1d7f79 (FUN_00fb7f79), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8), 0x1d27a9 (FUN_00fb27a9), 0x1df00c (FUN_00fbf00c), 0x1ea3f3 (FUN_00fca3f3), 0x1cec70 (FUN_00faec70)
- Direct callers observed (2 total): 0x1c7cf6 (unnamed), 0x1c7ea3 (unnamed)
- Branch census: `{"calls_direct": 21, "calls_indirect": 3, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:29, call:24, push:13, pop:5, xor:3, test:2, je:2, inc:1, add:1, cmp:1, jl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x125703c, 0xfa6297, 0xfb7f79, 0x111344a, 0x1185e00, 0x11141a8, 0xfb27a9, 0xfbf00c

## Supported behavioral claims
This body a 83-instruction body over 312 retained bytes with 2 observed direct callers. Mnemonic profile: mov:29, call:24, push:13, pop:5, xor:3, test:2, je:2, inc:1. Branch census: {"calls_direct": 21, "calls_indirect": 3, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x1c6297 (FUN_00fa6297), 0x1d7f79 (FUN_00fb7f79), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8), 0x1d27a9 (FUN_00fb27a9), 0x1df00c (FUN_00fbf00c). Direct callers (sample): 0x1c7cf6 (unnamed), 0x1c7ea3 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cdf3a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 83 instructions)
```asm
00fadf3a push ebx
00fadf3b push esi
00fadf3c push edi
00fadf3d mov byte ptr [0x125703c] 1
00fadf44 call 0xfa6297
00fadf49 push 4
00fadf4b pop ecx
00fadf4c call 0xfb7f79
00fadf51 push 0xa67172f8
00fadf56 call 0x111344a
00fadf5b pop ecx
00fadf5c mov edx 0x1185e00
00fadf61 mov ecx eax
00fadf63 call 0x11141a8
00fadf68 mov cl 1
00fadf6a call 0xfb27a9
00fadf6f call 0xfbf00c
00fadf74 call 0xfca3f3
00fadf79 xor cl cl
00fadf7b call 0xfaec70
00fadf80 call 0xfb2949
00fadf85 mov ecx dword ptr [0x12a21a0]
00fadf8b call 0xfc56f2
00fadf90 mov eax dword ptr [0x12a8e18]
00fadf95 xor ebx ebx
00fadf97 mov byte ptr [0x129aa0e] bl
00fadf9d push -1
00fadf9f mov byte ptr [eax + 0xc0] bl
00fadfa5 mov ecx dword ptr [0x12a8e18]
00fadfab mov eax dword ptr [0x124737c]
00fadfb0 mov dword ptr [ecx + 0xbc] eax
00fadfb6 mov ecx dword ptr [0x12a8e18]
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
