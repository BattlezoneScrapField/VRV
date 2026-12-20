# Network_SetString (0xd470d)

- Ticket: T-604
- RVA: `0xd470d` / VA: `0xeb470d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 33 instructions
- Body SHA256: `b949a2c74fb39461b21f467bdae446ee4f71b620e3d5c8a5f9b0f86c0607bbde`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd470d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd470d.txt`

<!-- procedure-contracts: 0xd470d -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6), 0x3341a8 (FUN_011141a8), 0x32dd81 (FUN_0110dd81), 0x1d843e (FUN_00fb843e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "returns": 2}`
- Mnemonic profile: mov:7, push:6, call:4, pop:4, cmp:3, je:3, add:2, ret:2, test:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xeb4764, 0x11135b6, 0xeb4764, 0x11141a8, 0x110dd81, 0xeb4751, 0xeb4740, 0xfb843e

## Supported behavioral claims
A 33-instruction body over 89 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:6, call:4, pop:4, cmp:3, je:3, add:2, ret:2, test:1, jl:1. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "returns": 2}. Resolved callees (sample): 0x3335b6 (FUN_011135b6), 0x3341a8 (FUN_011141a8), 0x32dd81 (FUN_0110dd81), 0x1d843e (FUN_00fb843e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd470d; no runtime behavior is claimed.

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
00eb470d push ebp
00eb470e mov ebp esp
00eb4710 cmp byte ptr [0x129aa0d] 0
00eb4717 je 0xeb4764
00eb4719 mov ecx dword ptr [ebp + 8]
00eb471c call 0x11135b6
00eb4721 test eax eax
00eb4723 je 0xeb4764
00eb4725 mov edx dword ptr [ebp + 0xc]
00eb4728 mov ecx eax
00eb472a call 0x11141a8
00eb472f push 0
00eb4731 push dword ptr [ebp + 8]
00eb4734 call 0x110dd81
00eb4739 pop ecx
00eb473a pop ecx
00eb473b mov ecx 0x129b090
00eb4740 cmp eax dword ptr [ecx]
00eb4742 je 0xeb4751
00eb4744 add ecx 4
00eb4747 cmp ecx 0x129b690
00eb474d jl 0xeb4740
00eb474f pop ebp
00eb4750 ret
00eb4751 mov edx dword ptr [ebp + 0xc]
00eb4754 mov ecx eax
00eb4756 push 1
00eb4758 push 1
00eb475a push 1
00eb475c call 0xfb843e
00eb4761 add esp 0xc
00eb4764 pop ebp
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
