# FUN_00fbe9cf (0x1de9cf)

- Ticket: T-566
- RVA: `0x1de9cf` / VA: `0xfbe9cf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 144 bytes, decoded 144 bytes, 40 instructions
- Body SHA256: `9e63d477d807b0ebf5f3afebd063cb63823fb73ee0f49d5d78f9763200f89fb9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-566-0x1de9cf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1de9cf.txt`

<!-- procedure-contracts: 0x1de9cf -->

## Observed static contract
- Direct callees observed: 0x1e0187 (FUN_00fc0187), 0x1e387a (FUN_00fc387a), 0x1e3aa1 (FUN_00fc3aa1)
- Direct callers observed (1 total): 0x1d466b (FUN_00fb451e)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:5, cmp:4, add:4, call:3, pop:3, test:2, js:2, imul:2, je:2, jg:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123dc44, 0xfbea5b, 0xfbea5b, 0x123da00, 0xfbea5b, 0x123dc44, 0xfc0187, 0xfbea5b

## Supported behavioral claims
A 40-instruction body over 144 retained bytes with 1 observed direct caller. Mnemonic profile: mov:9, push:5, cmp:4, add:4, call:3, pop:3, test:2, js:2, imul:2, je:2, jg:1, jne:1. Branch census: {"calls_direct": 3, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e0187 (FUN_00fc0187), 0x1e387a (FUN_00fc387a), 0x1e3aa1 (FUN_00fc3aa1). Direct callers (sample): 0x1d466b (FUN_00fb451e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1de9cf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00fbe9cf push ecx
00fbe9d0 mov ecx dword ptr [0x123dc44]
00fbe9d6 push ebx
00fbe9d7 push esi
00fbe9d8 test ecx ecx
00fbe9da js 0xfbea5b
00fbe9dc mov eax dword ptr [0x12a8e18]
00fbe9e1 cmp ecx dword ptr [eax + 0x64]
00fbe9e4 jg 0xfbea5b
00fbe9e6 mov esi dword ptr [0x123da00]
00fbe9ec test esi esi
00fbe9ee js 0xfbea5b
00fbe9f0 mov bl byte ptr [0x12a1a56]
00fbe9f6 mov cl bl
00fbe9f8 mov dword ptr [0x123dc44] 0xfffffc22
00fbea02 call 0xfc0187
00fbea07 mov edx dword ptr [0x129aa54]
00fbea0d imul ecx esi 0xf70
00fbea13 cmp bl byte ptr [ecx + edx + 0x11]
00fbea17 je 0xfbea5b
00fbea19 cmp byte ptr [0x129aa0d] 0
00fbea20 jne 0xfbea5b
00fbea22 mov ecx dword ptr [0x12a2ec0]
00fbea28 imul eax eax 0xf70
00fbea2e cmp byte ptr [ecx + 0xda] 0
00fbea35 mov ecx dword ptr [0x12a21a0]
00fbea3b je 0xfbea4d
00fbea3d add edx 0xa8
00fbea43 add eax edx
00fbea45 push eax
00fbea46 call 0xfc387a
00fbea4b jmp 0xfbea5b
```

## Acceptance
The per-RVA result in [acceptance-t566.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t566.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-566` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
