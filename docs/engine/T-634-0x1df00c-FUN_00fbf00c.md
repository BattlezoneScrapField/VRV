# FUN_00fbf00c (0x1df00c)

- Ticket: T-634
- RVA: `0x1df00c` / VA: `0xfbf00c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 27 instructions
- Body SHA256: `9c0691abcd321376caec6c87a1300c709b1722a1e31f1e973fc4ee52eb06c92d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-634-0x1df00c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1df00c.txt`

<!-- procedure-contracts: 0x1df00c -->

## Observed static contract
- Direct callees observed: 0x1df4dd (FUN_00fbf4dd)
- Direct callers observed (1 total): 0x1cdf6f (FUN_00fadf3a)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:6, push:4, pop:3, xor:2, test:2, cmp:2, and:1, jle:1, je:1, call:1, inc:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbf042, 0x123da00, 0xfbf039, 0xfbf4dd, 0xfbf021, 0xfbf019

## Supported behavioral claims
A 27-instruction body over 59 retained bytes with 1 observed direct caller. Mnemonic profile: mov:6, push:4, pop:3, xor:2, test:2, cmp:2, and:1, jle:1, je:1, call:1, inc:1, jl:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x1df4dd (FUN_00fbf4dd). Direct callers (sample): 0x1cdf6f (FUN_00fadf3a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1df00c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00fbf00c push ebp
00fbf00d mov ebp esp
00fbf00f and esp 0xfffffff8
00fbf012 push ecx
00fbf013 mov eax dword ptr [0x129aa58]
00fbf018 push esi
00fbf019 xor cl cl
00fbf01b xor esi esi
00fbf01d test eax eax
00fbf01f jle 0xfbf042
00fbf021 cmp esi dword ptr [0x123da00]
00fbf027 je 0xfbf039
00fbf029 push ecx
00fbf02a mov ecx esi
00fbf02c call 0xfbf4dd
00fbf031 mov eax dword ptr [0x129aa58]
00fbf036 pop ecx
00fbf037 mov cl 1
00fbf039 inc esi
00fbf03a cmp esi eax
00fbf03c jl 0xfbf021
00fbf03e test cl cl
00fbf040 jne 0xfbf019
00fbf042 pop esi
00fbf043 mov esp ebp
00fbf045 pop ebp
00fbf046 ret
```

## Acceptance
The per-RVA result in [acceptance-t634.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t634.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-634` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
