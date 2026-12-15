# FUN_00fbfc91 (0x1dfc91)

- Ticket: T-568
- RVA: `0x1dfc91` / VA: `0xfbfc91`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 14 instructions
- Body SHA256: `302f49ce3b9438e1abb94a18424111f8652dfa2ea0f60ae353a7174599fc9b60`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-568-0x1dfc91.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dfc91.txt`

<!-- procedure-contracts: 0x1dfc91 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1c2d3e (FUN_00fa2cd0), 0x1e1f22 (FUN_00fc1e27), 0x1e4bc3 (FUN_00fc445d)
- Branch census: `{"jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:4, cmp:2, ret:2, je:1, test:1, js:1, imul:1, jne:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123dc48, 0xfbfcc3, 0x123da00, 0xfbfcc3, 0xfbfcc3

## Supported behavioral claims
A 14-instruction body over 53 retained bytes with 3 observed direct callers. Mnemonic profile: mov:4, cmp:2, ret:2, je:1, test:1, js:1, imul:1, jne:1, xor:1. Branch census: {"jumps_conditional": 3, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x1c2d3e (FUN_00fa2cd0), 0x1e1f22 (FUN_00fc1e27), 0x1e4bc3 (FUN_00fc445d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dfc91; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00fbfc91 cmp dword ptr [0x123dc48] 0xfffffc22
00fbfc9b je 0xfbfcc3
00fbfc9d mov eax dword ptr [0x123da00]
00fbfca2 test eax eax
00fbfca4 js 0xfbfcc3
00fbfca6 mov cl byte ptr [0x12a1a56]
00fbfcac imul edx eax 0xf70
00fbfcb2 mov eax dword ptr [0x129aa54]
00fbfcb7 cmp cl byte ptr [edx + eax + 0x11]
00fbfcbb jne 0xfbfcc3
00fbfcbd mov al byte ptr [0x12a1a57]
00fbfcc2 ret
00fbfcc3 xor al al
00fbfcc5 ret
```

## Acceptance
The per-RVA result in [acceptance-t568.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t568.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-568` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
