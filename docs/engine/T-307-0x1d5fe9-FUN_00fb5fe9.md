# FUN_00fb5fe9 (0x1d5fe9)

- Ticket: T-307
- RVA: `0x1d5fe9` / VA: `0xfb5fe9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 96 bytes, decoded 96 bytes, 28 instructions
- Body SHA256: `b1556f43909a96381b515c001fda9aff0f0028f92fbbededb517420df9b3e13b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x1d5fe9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d5fe9.txt`

<!-- procedure-contracts: 0x1d5fe9 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x182705 (FUN_00f62705), 0x1de736 (FUN_00fbe736), 0x1df39d (FUN_00fbf39d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:8, call:4, cmp:2, push:2, test:2, je:2, pop:2, jne:1, and:1, js:1, imul:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xfb6047, 0xf36c88, 0xfb6047, 0xfb6025, 0xf62705, 0xfbe736, 0xfbf39d

## Supported behavioral claims
This body a 28-instruction body over 96 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, call:4, cmp:2, push:2, test:2, je:2, pop:2, jne:1. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x182705 (FUN_00f62705), 0x1de736 (FUN_00fbe736), 0x1df39d (FUN_00fbf39d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d5fe9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00fb5fe9 cmp dword ptr [0x123d730] 0
00fb5ff0 push esi
00fb5ff1 mov esi edx
00fb5ff3 jne 0xfb6047
00fb5ff5 call 0xf36c88
00fb5ffa test eax eax
00fb5ffc je 0xfb6047
00fb5ffe cmp byte ptr [0x129aa29] 0
00fb6005 push edi
00fb6006 mov edi dword ptr [eax + 0x420]
00fb600c je 0xfb6025
00fb600e mov ecx dword ptr [eax + 0x2e8]
00fb6014 and ecx 0xf
00fb6017 call 0xf62705
00fb601c mov edx esi
00fb601e mov ecx eax
00fb6020 call 0xfbe736
00fb6025 mov ecx edi
00fb6027 call 0xfbf39d
00fb602c pop edi
00fb602d test eax eax
00fb602f js 0xfb6047
00fb6031 imul ecx eax 0xf70
00fb6037 mov eax dword ptr [0x129aa54]
00fb603c mov byte ptr [0x129a9fc] 1
00fb6043 add dword ptr [ecx + eax + 0x54] esi
00fb6047 pop esi
00fb6048 ret
```

## Acceptance
The per-RVA result in [acceptance-t307.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t307.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-307` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
