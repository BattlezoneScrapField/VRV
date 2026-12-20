# FUN_00fa3a3b (0x1c3a3b)

- Ticket: T-606
- RVA: `0x1c3a3b` / VA: `0xfa3a3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 278 bytes, decoded 278 bytes, 70 instructions
- Body SHA256: `32951c48a3bd0906d493ea4dd2a9c84ead0e7526bb4ca9b23b602eee9cf8241f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c3a3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c3a3b.txt`

<!-- procedure-contracts: 0x1c3a3b -->

## Observed static contract
- Direct callees observed: 0x1ead2a (FUN_00fcad2a), 0x32d6a8 (FUN_0110d6a8), 0x1bc406 (FUN_00f9c406), 0x1ead84 (FUN_00fcad84), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x1dcdb9 (FUN_00fbcdb9), 0x1dcc41 (FUN_00fbcc41)
- Direct callers observed (1 total): 0x1c3a31 (FUN_00fa386a)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:21, push:16, call:9, cmp:5, pop:5, je:3, add:2, test:1, js:1, imul:1, jg:1, jge:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfa3b4d, 0x123da00, 0xfa3b4d, 0xfa3b4d, 0xfcad2a, 0xfa3ace, 0xfa3ace, 0x11ae4e0

## Supported behavioral claims
A 70-instruction body over 278 retained bytes with 1 observed direct caller. Mnemonic profile: mov:21, push:16, call:9, cmp:5, pop:5, je:3, add:2, test:1, js:1, imul:1, jg:1, jge:1. Branch census: {"calls_direct": 9, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1ead2a (FUN_00fcad2a), 0x32d6a8 (FUN_0110d6a8), 0x1bc406 (FUN_00f9c406), 0x1ead84 (FUN_00fcad84), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2). Direct callers (sample): 0x1c3a31 (FUN_00fa386a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c3a3b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 70 instructions)
```asm
00fa3a3b push ecx
00fa3a3c cmp byte ptr [0x129aa0d] 0
00fa3a43 push esi
00fa3a44 push edi
00fa3a45 je 0xfa3b4d
00fa3a4b mov eax dword ptr [0x123da00]
00fa3a50 test eax eax
00fa3a52 js 0xfa3b4d
00fa3a58 imul ecx eax 0xf70
00fa3a5e mov eax dword ptr [0x129aa54]
00fa3a63 cmp dword ptr [ecx + eax + 8] 0
00fa3a68 jg 0xfa3b4d
00fa3a6e mov eax dword ptr [0x12a8e18]
00fa3a73 mov esi dword ptr [eax + 0x64]
00fa3a76 add esi 0x32
00fa3a79 call 0xfcad2a
00fa3a7e cmp eax 0xfffffc22
00fa3a83 je 0xfa3ace
00fa3a85 cmp eax esi
00fa3a87 jge 0xfa3ace
00fa3a89 push eax
00fa3a8a push esi
00fa3a8b push 0x11ae4e0
00fa3a90 push 0xb642054
00fa3a95 mov dword ptr [0xb642060] 0x11adb40
00fa3a9f mov dword ptr [0xb642058] 0x11ae104
00fa3aa9 mov dword ptr [0xb64205c] 0x5d5
00fa3ab3 mov dword ptr [0xb642064] 3
00fa3abd mov byte ptr [0xb642069] 1
00fa3ac4 call 0x110d6a8
00fa3ac9 add esp 0x10
00fa3acc jmp 0xfa3b4d
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
