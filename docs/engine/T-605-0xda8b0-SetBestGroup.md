# SetBestGroup (0xda8b0)

- Ticket: T-605
- RVA: `0xda8b0` / VA: `0xeba8b0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 129 bytes, decoded 129 bytes, 42 instructions
- Body SHA256: `7803e0962bb2b65b8d4045073ed89604faab7e26e3ff5af0832ec203bef7ec62`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda8b0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda8b0.txt`

<!-- procedure-contracts: 0xda8b0 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x1a4dac (FUN_00f84dac), 0xabd3 (FUN_00deabd3), 0xabdd (FUN_00deabdd), 0x1a4e03 (FUN_00f84e03), 0x1a4dd6 (FUN_00f84dd6), 0x156c0e (FUN_00f36c0e), 0x1a4dac (FUN_00f84dac)
- Direct callers observed (6 total): 0xa052a (FUN_00e8018c), 0xd9a95 (BuildObject), 0xd9cb8 (BuildObject), 0xd9d18 (BuildObject), 0xd9f30 (BuildObject), 0xd9f8f (BuildObject)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, call:8, push:4, cmp:3, xorps:2, movss:2, pop:2, sub:1, jne:1, or:1, jmp:1, jge:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 17
- Image immediates referenced: 0xf36c88, 0xeba8cc, 0xeba92f, 0xf84dac, 0xdeabd3, 0xdeabdd, 0xf84e03, 0xeba90c

## Supported behavioral claims
A 42-instruction body over 129 retained bytes with 6 observed direct callers. Mnemonic profile: mov:13, call:8, push:4, cmp:3, xorps:2, movss:2, pop:2, sub:1, jne:1, or:1, jmp:1, jge:1. Branch census: {"calls_direct": 8, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x1a4dac (FUN_00f84dac), 0xabd3 (FUN_00deabd3), 0xabdd (FUN_00deabdd), 0x1a4e03 (FUN_00f84e03), 0x1a4dd6 (FUN_00f84dd6). Direct callers (sample): 0xa052a (FUN_00e8018c), 0xd9a95 (BuildObject), 0xd9cb8 (BuildObject), 0xd9d18 (BuildObject), 0xd9f30 (BuildObject), 0xd9f8f (BuildObject). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xda8b0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00eba8b0 push ebp
00eba8b1 mov ebp esp
00eba8b3 sub esp 0xc
00eba8b6 mov ecx dword ptr [ebp + 8]
00eba8b9 call 0xf36c88
00eba8be mov dword ptr [ebp - 8] eax
00eba8c1 cmp dword ptr [ebp - 8] 0
00eba8c5 jne 0xeba8cc
00eba8c7 or eax 0xffffffff
00eba8ca jmp 0xeba92f
00eba8cc push ecx
00eba8cd xorps xmm0 xmm0
00eba8d0 movss dword ptr [esp] xmm0
00eba8d5 call 0xf84dac
00eba8da pop ecx
00eba8db mov ecx dword ptr [ebp - 8]
00eba8de call 0xdeabd3
00eba8e3 mov dword ptr [ebp - 0xc] eax
00eba8e6 mov ecx dword ptr [ebp - 8]
00eba8e9 call 0xdeabdd
00eba8ee mov edx eax
00eba8f0 mov ecx dword ptr [ebp - 0xc]
00eba8f3 call 0xf84e03
00eba8f8 mov dword ptr [ebp - 4] eax
00eba8fb cmp dword ptr [ebp - 4] 0
00eba8ff jge 0xeba90c
00eba901 mov ecx dword ptr [ebp - 0xc]
00eba904 call 0xf84dd6
00eba909 mov dword ptr [ebp - 4] eax
00eba90c cmp dword ptr [ebp - 4] 0
00eba910 jl 0xeba92c
00eba912 push dword ptr [ebp - 4]
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
