# FUN_00fbe63c (0x1de63c)

- Ticket: T-336
- RVA: `0x1de63c` / VA: `0xfbe63c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 112 bytes, decoded 112 bytes, 33 instructions
- Body SHA256: `125e09bb97c3eb4ba1a279a31148e1d468ad120a27d829987584eddcc19deb24`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1de63c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1de63c.txt`

<!-- procedure-contracts: 0x1de63c -->

## Observed static contract
- Direct callees observed: 0x22273e (FUN_0100273e), 0x1de434 (FUN_00fbe434), 0x1df3f8 (FUN_00fbf3f8), 0x1dd891 (FUN_00fbd891), 0x1dd4fa (FUN_00fbd4fa)
- Direct callers observed (5 total): 0x1d2714 (FUN_00fb2697), 0x1d295a (FUN_00fb2949), 0x1d29cc (FUN_00fb2949), 0x1e9519 (FUN_00fc9494), 0x1ea468 (FUN_00fca3f3)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:13, call:5, push:4, pop:3, and:1, xorps:1, xor:1, inc:1, cmp:1, jl:1, or:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x100273e, 0xfbe434, 0xfbe66c, 0x123db2e, 0xfbf3f8, 0xfbd891, 0x123dc40, 0xfbd4fa

## Supported behavioral claims
This body a 33-instruction body over 112 retained bytes with 5 observed direct callers. Mnemonic profile: mov:13, call:5, push:4, pop:3, and:1, xorps:1, xor:1, inc:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x22273e (FUN_0100273e), 0x1de434 (FUN_00fbe434), 0x1df3f8 (FUN_00fbf3f8), 0x1dd891 (FUN_00fbd891), 0x1dd4fa (FUN_00fbd4fa). Direct callers (sample): 0x1d2714 (FUN_00fb2697), 0x1d295a (FUN_00fb2949), 0x1d29cc (FUN_00fb2949), 0x1e9519 (FUN_00fc9494), 0x1ea468 (FUN_00fca3f3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1de63c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00fbe63c push ebp
00fbe63d mov ebp esp
00fbe63f and esp 0xfffffff8
00fbe642 mov ecx dword ptr [0x12a8e18]
00fbe648 xorps xmm2 xmm2
00fbe64b push esi
00fbe64c push edi
00fbe64d xor edi edi
00fbe64f push edi
00fbe650 mov dword ptr [0x129aa58] edi
00fbe656 call 0x100273e
00fbe65b mov eax dword ptr [0x12a8e18]
00fbe660 mov esi edi
00fbe662 mov byte ptr [0x129a9fc] 1
00fbe669 mov dword ptr [eax + 0x68] edi
00fbe66c mov ecx esi
00fbe66e call 0xfbe434
00fbe673 inc esi
00fbe674 cmp esi 0x10
00fbe677 jl 0xfbe66c
00fbe679 mov byte ptr [0x123db2e] 0xfd
00fbe680 call 0xfbf3f8
00fbe685 call 0xfbd891
00fbe68a mov eax dword ptr [0x16adc90]
00fbe68f or dword ptr [0x123dc40] 0xffffffff
00fbe696 mov dword ptr [0x12a1a5c] edi
00fbe69c mov dword ptr [0x16adc94] eax
00fbe6a1 call 0xfbd4fa
00fbe6a6 pop edi
00fbe6a7 pop esi
00fbe6a8 mov esp ebp
00fbe6aa pop ebp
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
