# FUN_00fbf0c5 (0x1df0c5)

- Ticket: T-313
- RVA: `0x1df0c5` / VA: `0xfbf0c5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 126 bytes, decoded 126 bytes, 48 instructions
- Body SHA256: `9f3386382edba2c74c06186410f4c6f1d53927d31deb4a24378c73b60b0045c9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-313-0x1df0c5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1df0c5.txt`

<!-- procedure-contracts: 0x1df0c5 -->

## Observed static contract
- Direct callees observed: 0x24170 (FUN_00e04170), 0x24170 (FUN_00e04170), 0x24170 (FUN_00e04170)
- Direct callers observed (15 total): 0x1ca54b (FUN_00faa546), 0x1ca5af (FUN_00faa546), 0x1caea5 (FUN_00faa792), 0x1caec2 (FUN_00faa792), 0x1d1ca4 (FUN_00fb1af3), 0x1d1da0 (FUN_00fb1af3), 0x1d24f6 (FUN_00fb24ae), 0x1d54e5 (FUN_00fb5292)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 7, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: mov:14, jne:6, test:4, cmp:4, call:3, lea:3, inc:3, sub:3, pop:2, ret:2, push:1, cmova:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbf0f2, 0xe04170, 0xfbf0dc, 0xfbf119, 0xe04170, 0xfbf109, 0xfbf0ea, 0xfbf13c

## Supported behavioral claims
This body a 48-instruction body over 126 retained bytes with 15 observed direct callers. Mnemonic profile: mov:14, jne:6, test:4, cmp:4, call:3, lea:3, inc:3, sub:3. Branch census: {"calls_direct": 3, "jumps_conditional": 7, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): 0x24170 (FUN_00e04170), 0x24170 (FUN_00e04170), 0x24170 (FUN_00e04170). Direct callers (sample): 0x1ca54b (FUN_00faa546), 0x1ca5af (FUN_00faa546), 0x1caea5 (FUN_00faa792), 0x1caec2 (FUN_00faa792), 0x1d1ca4 (FUN_00fb1af3), 0x1d1da0 (FUN_00fb1af3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1df0c5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 48 instructions)
```asm
00fbf0c5 push esi
00fbf0c6 test ecx ecx
00fbf0c8 jne 0xfbf0f2
00fbf0ca mov ecx dword ptr [0x129b094]
00fbf0d0 call 0xe04170
00fbf0d5 mov esi eax
00fbf0d7 mov edx esi
00fbf0d9 lea eax [edx + 1]
00fbf0dc mov cl byte ptr [edx]
00fbf0de inc edx
00fbf0df test cl cl
00fbf0e1 jne 0xfbf0dc
00fbf0e3 sub edx eax
00fbf0e5 mov eax dword ptr [0xb65cdb4]
00fbf0ea cmp edx 1
00fbf0ed cmova eax esi
00fbf0f0 pop esi
00fbf0f1 ret
00fbf0f2 cmp ecx 1
00fbf0f5 jne 0xfbf119
00fbf0f7 mov ecx dword ptr [0x129b098]
00fbf0fd call 0xe04170
00fbf102 mov esi eax
00fbf104 mov edx esi
00fbf106 lea eax [edx + 1]
00fbf109 mov cl byte ptr [edx]
00fbf10b inc edx
00fbf10c test cl cl
00fbf10e jne 0xfbf109
00fbf110 sub edx eax
00fbf112 mov eax dword ptr [0xb65cdb8]
00fbf117 jmp 0xfbf0ea
```

## Acceptance
The per-RVA result in [acceptance-t313.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t313.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-313` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
