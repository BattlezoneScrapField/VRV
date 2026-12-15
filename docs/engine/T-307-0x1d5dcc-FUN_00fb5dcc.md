# FUN_00fb5dcc (0x1d5dcc)

- Ticket: T-307
- RVA: `0x1d5dcc` / VA: `0xfb5dcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 96 bytes, decoded 96 bytes, 30 instructions
- Body SHA256: `8e9a6669c539b8dedafb74d2ca7dcec1a8ff0857322f424c7ec6e6a26adfd16f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x1d5dcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d5dcc.txt`

<!-- procedure-contracts: 0x1d5dcc -->

## Observed static contract
- Direct callees observed: 0x1de6ac (FUN_00fbe6ac), 0x182705 (FUN_00f62705), 0x1de6ac (FUN_00fbe6ac)
- Direct callers observed (2 total): 0xd49e6 (GetPlayerODF), 0x21b7cb (FUN_00ffb531)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 5, "jumps_direct": 1, "returns": 3}`
- Mnemonic profile: mov:7, call:3, ret:3, cmp:3, test:2, imul:2, pop:2, js:1, push:1, je:1, ja:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbe6ac, 0xfb5de5, 0xfb5e17, 0xf62705, 0xfb5e17, 0x117a060, 0x117a050, 0xfb5e13

## Supported behavioral claims
This body a 30-instruction body over 96 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, call:3, ret:3, cmp:3, test:2, imul:2, pop:2, js:1. Branch census: {"calls_direct": 3, "jumps_conditional": 5, "jumps_direct": 1, "returns": 3}. Resolved callees (sample): 0x1de6ac (FUN_00fbe6ac), 0x182705 (FUN_00f62705), 0x1de6ac (FUN_00fbe6ac). Direct callers (sample): 0xd49e6 (GetPlayerODF), 0x21b7cb (FUN_00ffb531). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d5dcc; no runtime behavior is claimed.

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
00fb5dcc call 0xfbe6ac
00fb5dd1 test eax eax
00fb5dd3 js 0xfb5de5
00fb5dd5 imul ecx eax 0xf70
00fb5ddb mov eax dword ptr [0x129aa54]
00fb5de0 mov al byte ptr [ecx + eax + 0x35]
00fb5de4 ret
00fb5de5 cmp byte ptr [0x129aa29] 0
00fb5dec push esi
00fb5ded je 0xfb5e17
00fb5def call 0xf62705
00fb5df4 cmp eax 1
00fb5df7 ja 0xfb5e17
00fb5df9 mov ecx dword ptr [eax*4 + 0x117a060]
00fb5e00 mov esi dword ptr [eax*4 + 0x117a050]
00fb5e07 jmp 0xfb5e13
00fb5e09 call 0xfbe6ac
00fb5e0e test eax eax
00fb5e10 jns 0xfb5e1b
00fb5e12 inc ecx
00fb5e13 cmp ecx esi
00fb5e15 jle 0xfb5e09
00fb5e17 mov al 0x69
00fb5e19 pop esi
00fb5e1a ret
00fb5e1b imul ecx eax 0xf70
00fb5e21 mov eax dword ptr [0x129aa54]
00fb5e26 pop esi
00fb5e27 mov al byte ptr [ecx + eax + 0x35]
00fb5e2b ret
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
