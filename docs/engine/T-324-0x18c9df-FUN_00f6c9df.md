# FUN_00f6c9df (0x18c9df)

- Ticket: T-324
- RVA: `0x18c9df` / VA: `0xf6c9df`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 43 instructions
- Body SHA256: `00863d0925120703f3e73263385e993cb1f0453807b7cb1139511a8b58c73d50`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-324-0x18c9df.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18c9df.txt`

<!-- procedure-contracts: 0x18c9df -->

## Observed static contract
- Direct callees observed: 0x133b67 (FUN_00f13b67), 0x18b89f (FUN_00f6b89f), 0x18b8d3 (FUN_00f6b8d3), 0x18b82a (FUN_00f6b82a), 0x18b7f5 (FUN_00f6b7f5), 0x140a3d (FUN_00f20a3d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:10, call:7, push:6, cmp:4, je:3, jmp:3, test:2, jne:2, pop:2, sete:1, movzx:1, shr:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf6ca03, 0xf6c9fc, 0xf6c9fe, 0xf13b67, 0xf6ca31, 0xf6b89f, 0xf6ca36, 0xf6b8d3

## Supported behavioral claims
This body a 43-instruction body over 136 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, call:7, push:6, cmp:4, je:3, jmp:3, test:2, jne:2. Branch census: {"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x133b67 (FUN_00f13b67), 0x18b89f (FUN_00f6b89f), 0x18b8d3 (FUN_00f6b8d3), 0x18b82a (FUN_00f6b82a), 0x18b7f5 (FUN_00f6b7f5), 0x140a3d (FUN_00f20a3d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18c9df; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00f6c9df push ebp
00f6c9e0 mov ebp esp
00f6c9e2 push esi
00f6c9e3 mov esi ecx
00f6c9e5 mov ecx dword ptr [esi + 0x4b8]
00f6c9eb test ecx ecx
00f6c9ed je 0xf6ca03
00f6c9ef cmp dword ptr [esi + 0x590] 2
00f6c9f6 jne 0xf6c9fc
00f6c9f8 push -1
00f6c9fa jmp 0xf6c9fe
00f6c9fc push 0
00f6c9fe call 0xf13b67
00f6ca03 cmp dword ptr [esi + 0x590] 0
00f6ca0a mov ecx esi
00f6ca0c mov edx dword ptr [esi]
00f6ca0e sete al
00f6ca11 movzx eax al
00f6ca14 push eax
00f6ca15 call dword ptr [edx + 0x110]
00f6ca1b mov eax dword ptr [esi + 0x2e8]
00f6ca21 mov ecx esi
00f6ca23 shr eax 0x1a
00f6ca26 test al 1
00f6ca28 je 0xf6ca31
00f6ca2a call 0xf6b89f
00f6ca2f jmp 0xf6ca36
00f6ca31 call 0xf6b8d3
00f6ca36 cmp dword ptr [esi + 0x590] 2
00f6ca3d jne 0xf6ca51
00f6ca3f cmp dword ptr [esi + 0x47c] 0
00f6ca46 je 0xf6ca51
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
