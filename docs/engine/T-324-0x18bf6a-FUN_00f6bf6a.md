# FUN_00f6bf6a (0x18bf6a)

- Ticket: T-324
- RVA: `0x18bf6a` / VA: `0xf6bf6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 165 bytes, decoded 165 bytes, 42 instructions
- Body SHA256: `c60bebda8780b1733e80822977484a65faf8d0fd73fc2e57bd912ed275885624`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-324-0x18bf6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18bf6a.txt`

<!-- procedure-contracts: 0x18bf6a -->

## Observed static contract
- Direct callees observed: 0x1476b5 (FUN_00f276b5), 0x133b67 (FUN_00f13b67), 0xf3a43 (FUN_00ed3a43), 0xedbde (FUN_00ecdbde)
- Direct callers observed (1 total): 0x12d156 (FUN_00f0d153)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:5, je:5, call:4, pop:4, cmp:3, test:2, and:2, xor:2, jmp:1, lea:1, or:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf6bf95, 0xf276b5, 0xf6bfeb, 0xf13b67, 0xf6bfeb, 0xf6bfab, 0xed3a43, 0xecdbde

## Supported behavioral claims
This body a 42-instruction body over 165 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:5, je:5, call:4, pop:4, cmp:3, test:2, and:2. Branch census: {"calls_direct": 4, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1476b5 (FUN_00f276b5), 0x133b67 (FUN_00f13b67), 0xf3a43 (FUN_00ed3a43), 0xedbde (FUN_00ecdbde). Direct callers (sample): 0x12d156 (FUN_00f0d153). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18bf6a; no runtime behavior is claimed.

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
00f6bf6a push esi
00f6bf6b mov esi ecx
00f6bf6d push edi
00f6bf6e mov edi dword ptr [esi + 0x478]
00f6bf74 cmp byte ptr [edi + 0x33ab] 0
00f6bf7b je 0xf6bf95
00f6bf7d call 0xf276b5
00f6bf82 mov ecx dword ptr [esi + 0x4b8]
00f6bf88 test ecx ecx
00f6bf8a je 0xf6bfeb
00f6bf8c push 0
00f6bf8e call 0xf13b67
00f6bf93 jmp 0xf6bfeb
00f6bf95 mov ecx dword ptr [esi + 0x750]
00f6bf9b test ecx ecx
00f6bf9d je 0xf6bfab
00f6bf9f call 0xed3a43
00f6bfa4 and dword ptr [esi + 0x750] 0
00f6bfab mov edx dword ptr [edi + 0x45a0]
00f6bfb1 push ecx
00f6bfb2 push esi
00f6bfb3 lea ecx [edi + 0x455c]
00f6bfb9 call 0xecdbde
00f6bfbe cmp byte ptr [esi + 0x944] 0
00f6bfc5 pop ecx
00f6bfc6 mov dword ptr [esi + 0x750] eax
00f6bfcc mov eax dword ptr [esi + 0x938]
00f6bfd2 pop ecx
00f6bfd3 mov dword ptr [esi + 0x940] eax
00f6bfd9 je 0xf6bfeb
00f6bfdb cmp dword ptr [esi + 0x250] 0
00f6bfe2 je 0xf6bfeb
```

## Acceptance
The per-RVA result in [acceptance-t324.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t324.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-324` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
