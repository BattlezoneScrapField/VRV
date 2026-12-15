# FUN_00fbe2cf (0x1de2cf)

- Ticket: T-336
- RVA: `0x1de2cf` / VA: `0xfbe2cf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 21 instructions
- Body SHA256: `84b318a21a66f1a298703a5c4087d85c702b823162349ec01ee7aa17164874e5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1de2cf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1de2cf.txt`

<!-- procedure-contracts: 0x1de2cf -->

## Observed static contract
- Direct callees observed: 0x1dd4fa (FUN_00fbd4fa), 0x22273e (FUN_0100273e), 0x1de322 (FUN_00fbe322), 0x1df3f8 (FUN_00fbf3f8), 0x1dd891 (FUN_00fbd891)
- Direct callers observed (1 total): 0x1ead02 (FUN_00fcabf9)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "jumps_direct": 1}`
- Mnemonic profile: call:5, mov:4, push:2, and:2, xorps:1, xor:1, inc:1, cmp:1, jl:1, or:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbd4fa, 0x100273e, 0xfbe322, 0xfbe2f7, 0xfbf3f8, 0xfbd891, 0x123dc40, 0xfbd4fa

## Supported behavioral claims
This body a 21-instruction body over 83 retained bytes with 1 observed direct callers. Mnemonic profile: call:5, mov:4, push:2, and:2, xorps:1, xor:1, inc:1, cmp:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "jumps_direct": 1}. Resolved callees (sample): 0x1dd4fa (FUN_00fbd4fa), 0x22273e (FUN_0100273e), 0x1de322 (FUN_00fbe322), 0x1df3f8 (FUN_00fbf3f8), 0x1dd891 (FUN_00fbd891). Direct callers (sample): 0x1ead02 (FUN_00fcabf9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1de2cf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00fbe2cf push esi
00fbe2d0 call 0xfbd4fa
00fbe2d5 mov ecx dword ptr [0x12a8e18]
00fbe2db xorps xmm2 xmm2
00fbe2de push 0
00fbe2e0 call 0x100273e
00fbe2e5 mov eax dword ptr [0x12a8e18]
00fbe2ea mov byte ptr [0x129a9fc] 1
00fbe2f1 and dword ptr [eax + 0x68] 0
00fbe2f5 xor esi esi
00fbe2f7 mov ecx esi
00fbe2f9 call 0xfbe322
00fbe2fe inc esi
00fbe2ff cmp esi 0x10
00fbe302 jl 0xfbe2f7
00fbe304 call 0xfbf3f8
00fbe309 call 0xfbd891
00fbe30e or dword ptr [0x123dc40] 0xffffffff
00fbe315 and dword ptr [0x12a1a5c] 0
00fbe31c pop esi
00fbe31d jmp 0xfbd4fa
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
