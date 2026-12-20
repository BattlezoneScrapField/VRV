# SetCameraPosition (0xda755)

- Ticket: T-605
- RVA: `0xda755` / VA: `0xeba755`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 109 bytes, decoded 109 bytes, 33 instructions
- Body SHA256: `9a7e45f65424c0d1903099b4dea6e6e832a93bbce4eed0eb09bd8ef55c721ca9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda755.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda755.txt`

<!-- procedure-contracts: 0xda755 -->

## Observed static contract
- Direct callees observed: 0x1143ca (FUN_00ef43ca), 0x21e843 (FUN_00ffe843), 0x2be5b0 (FUN_0109e5b0)
- Direct callers observed (6 total): 0xaeebe (PlayRecording), 0xaf09a (PlayRecording), 0xaf4e5 (FUN_00e8f338), 0xaf64a (FUN_00e8f338), 0xaf852 (FUN_00e8f338), 0xaf9ba (FUN_00e8f338)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, call:4, pop:4, cmp:3, jne:2, je:2, lea:2, and:1, sub:1, test:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123d730, 0xeba7a2, 0xef43ca, 0xeba7be, 0xeba7be, 0x11334e0, 0xeba7be, 0xeba7be

## Supported behavioral claims
A 33-instruction body over 109 retained bytes with 6 observed direct callers. Mnemonic profile: mov:6, push:5, call:4, pop:4, cmp:3, jne:2, je:2, lea:2, and:1, sub:1, test:1, jmp:1. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1143ca (FUN_00ef43ca), 0x21e843 (FUN_00ffe843), 0x2be5b0 (FUN_0109e5b0). Direct callers (sample): 0xaeebe (PlayRecording), 0xaf09a (PlayRecording), 0xaf4e5 (FUN_00e8f338), 0xaf64a (FUN_00e8f338), 0xaf852 (FUN_00e8f338), 0xaf9ba (FUN_00e8f338). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xda755; no runtime behavior is claimed.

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
00eba755 push ebp
00eba756 mov ebp esp
00eba758 and esp 0xfffffff0
00eba75b mov eax dword ptr [0x123d730]
00eba760 sub esp 0x40
00eba763 cmp dword ptr [eax*4 + 0xb65b730] 6
00eba76b push dword ptr [ebp + 0xc]
00eba76e jne 0xeba7a2
00eba770 push dword ptr [ebp + 8]
00eba773 call 0xef43ca
00eba778 cmp byte ptr [0x188fe1c] 0
00eba77f pop ecx
00eba780 pop ecx
00eba781 je 0xeba7be
00eba783 cmp byte ptr [0x1263dd6] 0
00eba78a jne 0xeba7be
00eba78c push 0x20
00eba78e call dword ptr [0x11334e0]
00eba794 test ax ax
00eba797 je 0xeba7be
00eba799 mov byte ptr [0x1263dd6] 1
00eba7a0 jmp 0xeba7be
00eba7a2 mov edx dword ptr [ebp + 8]
00eba7a5 lea ecx [esp + 4]
00eba7a9 call 0xffe843
00eba7ae pop ecx
00eba7af mov ecx dword ptr [0x13dc298]
00eba7b5 lea eax [esp]
00eba7b8 push eax
00eba7b9 call 0x109e5b0
00eba7be mov esp ebp
00eba7c0 pop ebp
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
