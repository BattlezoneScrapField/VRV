# FUN_00fb4ed9 (0x1d4ed9)

- Ticket: T-269
- RVA: `0x1d4ed9` / VA: `0xfb4ed9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 179 bytes, decoded 179 bytes, 41 instructions
- Body SHA256: `4c6041a5055c29c241ad6d3e08b3f1040aa47fcc9db5ff757d356d280e9b1831`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-269-0x1d4ed9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d4ed9.txt`

<!-- procedure-contracts: 0x1d4ed9 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x126f9 (FUN_00df26f9), 0x1d0d17 (FUN_00fb0d17), 0x1de95e (FUN_00fbe95e), 0x1beaa3 (FUN_00f9eaa3), 0x1dbf50 (FUN_00fbbf50), 0x126df (FUN_00df26df), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x11a2dd (unnamed)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:19, call:8, cmp:4, push:3, je:2, jne:1, jl:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1124834, 0xe539f5, 0xfb4f79, 0xfb4f79, 0xfb4f79, 0x123da00, 0xfb4f79, 0xdf26f9

## Supported behavioral claims
This body a 41-instruction body over 179 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, call:8, cmp:4, push:3, je:2, jne:1, jl:1, and:1. Branch census: {"calls_direct": 8, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x126f9 (FUN_00df26f9), 0x1d0d17 (FUN_00fb0d17), 0x1de95e (FUN_00fbe95e), 0x1beaa3 (FUN_00f9eaa3), 0x1dbf50 (FUN_00fbbf50). Direct callers (sample): 0x11a2dd (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d4ed9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00fb4ed9 push 8
00fb4edb mov eax 0x1124834
00fb4ee0 call 0xe539f5
00fb4ee5 cmp byte ptr [0x129aa0e] 0
00fb4eec mov byte ptr [0x126c8c2] 0
00fb4ef3 je 0xfb4f79
00fb4ef9 cmp byte ptr [0x129aa10] 0
00fb4f00 jne 0xfb4f79
00fb4f02 cmp byte ptr [0x12a229a] 0
00fb4f09 je 0xfb4f79
00fb4f0b cmp dword ptr [0x123da00] 0
00fb4f12 jl 0xfb4f79
00fb4f14 mov edi 0x160daa0
00fb4f19 mov ecx edi
00fb4f1b mov dword ptr [ebp - 0x10] edi
00fb4f1e call 0xdf26f9
00fb4f23 mov byte ptr [ebp - 0x14] 1
00fb4f27 and dword ptr [ebp - 4] 0
00fb4f2b mov eax dword ptr [0x12a8e18]
00fb4f30 mov byte ptr [eax + 0xd2] 1
00fb4f37 mov eax dword ptr [0x12a8e18]
00fb4f3c mov esi dword ptr [eax + 0x78]
00fb4f3f mov ecx esi
00fb4f41 mov dword ptr [0x129aa20] esi
00fb4f47 call 0xfb0d17
00fb4f4c call 0xfbe95e
00fb4f51 call 0xf9eaa3
00fb4f56 mov eax dword ptr [0x12a8e18]
00fb4f5b mov ecx dword ptr [0x12a1a50]
00fb4f61 push 0
00fb4f63 push esi
00fb4f64 mov byte ptr [eax + 0xd2] 1
```

## Acceptance
The per-RVA result in [acceptance-t269.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t269.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-269` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
