# FUN_00fb5ef9 (0x1d5ef9)

- Ticket: T-607
- RVA: `0x1d5ef9` / VA: `0xfb5ef9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 80 bytes, decoded 80 bytes, 22 instructions
- Body SHA256: `9390eb2f8074118faf4840375a806ef1fb1332f0ca2225394f4389babde3dd14`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d5ef9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d5ef9.txt`

<!-- procedure-contracts: 0x1d5ef9 -->

## Observed static contract
- Direct callees observed: 0x1df39d (FUN_00fbf39d), 0x182705 (FUN_00f62705), 0x1de736 (FUN_00fbe736)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:7, call:3, cmp:2, push:1, jne:1, test:1, js:1, imul:1, je:1, movzx:1, sub:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xfb5f47, 0xfbf39d, 0xfb5f47, 0xfb5f40, 0xf62705, 0xfbe736

## Supported behavioral claims
A 22-instruction body over 80 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, call:3, cmp:2, push:1, jne:1, test:1, js:1, imul:1, je:1, movzx:1, sub:1, pop:1. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x1df39d (FUN_00fbf39d), 0x182705 (FUN_00f62705), 0x1de736 (FUN_00fbe736). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d5ef9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00fb5ef9 cmp dword ptr [0x123d730] 0
00fb5f00 push esi
00fb5f01 mov esi edx
00fb5f03 jne 0xfb5f47
00fb5f05 call 0xfbf39d
00fb5f0a test eax eax
00fb5f0c js 0xfb5f47
00fb5f0e mov ecx dword ptr [0x129aa54]
00fb5f14 imul eax eax 0xf70
00fb5f1a cmp byte ptr [0x129aa29] 0
00fb5f21 mov edx dword ptr [eax + ecx + 0x54]
00fb5f25 mov dword ptr [eax + ecx + 0x54] esi
00fb5f29 je 0xfb5f40
00fb5f2b movzx ecx byte ptr [eax + ecx + 0x12]
00fb5f30 sub esi edx
00fb5f32 call 0xf62705
00fb5f37 mov edx esi
00fb5f39 mov ecx eax
00fb5f3b call 0xfbe736
00fb5f40 mov byte ptr [0x129a9fc] 1
00fb5f47 pop esi
00fb5f48 ret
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
