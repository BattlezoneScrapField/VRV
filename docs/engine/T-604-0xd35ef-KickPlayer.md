# KickPlayer (0xd35ef)

- Ticket: T-604
- RVA: `0xd35ef` / VA: `0xeb35ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 30 instructions
- Body SHA256: `4d221806766cbcad191b931ebcfeb1610880cd65a88fefa307580e79db559abc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd35ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd35ef.txt`

<!-- procedure-contracts: 0xd35ef -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xe868 (FUN_00dee868), 0x1d610e (FUN_00fb610e), 0x1df39d (FUN_00fbf39d), 0x1cfb15 (FUN_00fafb15)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:7, call:5, push:3, cmp:3, je:3, pop:3, test:2, and:1, jne:1, js:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xeb3645, 0xeb3645, 0xdeb37d, 0xeb3645, 0xdee868, 0xeb3645, 0xfb610e, 0xfbf39d

## Supported behavioral claims
A 30-instruction body over 88 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, call:5, push:3, cmp:3, je:3, pop:3, test:2, and:1, jne:1, js:1, ret:1. Branch census: {"calls_direct": 5, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xe868 (FUN_00dee868), 0x1d610e (FUN_00fb610e), 0x1df39d (FUN_00fbf39d), 0x1cfb15 (FUN_00fafb15). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd35ef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00eb35ef push ebp
00eb35f0 mov ebp esp
00eb35f2 cmp byte ptr [0x129aa0e] 0
00eb35f9 je 0xeb3645
00eb35fb cmp byte ptr [0x129aa0d] 0
00eb3602 je 0xeb3645
00eb3604 mov ecx dword ptr [ebp + 8]
00eb3607 call 0xdeb37d
00eb360c mov edx eax
00eb360e test edx edx
00eb3610 je 0xeb3645
00eb3612 mov ecx dword ptr [edx + 0x2e8]
00eb3618 and ecx 0xf
00eb361b call 0xdee868
00eb3620 cmp edx eax
00eb3622 jne 0xeb3645
00eb3624 call 0xfb610e
00eb3629 mov ecx eax
00eb362b call 0xfbf39d
00eb3630 test eax eax
00eb3632 js 0xeb3645
00eb3634 push dword ptr [ebp + 0x10]
00eb3637 mov edx dword ptr [ebp + 0xc]
00eb363a mov ecx eax
00eb363c push 0
00eb363e call 0xfafb15
00eb3643 pop ecx
00eb3644 pop ecx
00eb3645 pop ebp
00eb3646 ret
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
