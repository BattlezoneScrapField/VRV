# FUN_00fc8d0e (0x1e8d0e)

- Ticket: T-314
- RVA: `0x1e8d0e` / VA: `0xfc8d0e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 116 bytes, decoded 116 bytes, 48 instructions
- Body SHA256: `5f4cf77bf5182681287b60242c4999d3f4751bf738d4ab1f45d68a1289cd1c55`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-314-0x1e8d0e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e8d0e.txt`

<!-- procedure-contracts: 0x1e8d0e -->

## Observed static contract
- Direct callees observed: 0x121d8 (FUN_00df21d8), 0x178c0 (operator=)
- Direct callers observed (1 total): 0x1c983c (FUN_00fa8c86)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:9, pop:7, je:4, cmp:4, call:4, test:2, add:2, lea:1, jb:1, inc:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfc8d58, 0xfc8d58, 0xfc8d58, 0xfc8d3e, 0x1133908, 0xfc8d75, 0xfc8d34, 0x1185e00

## Supported behavioral claims
This body a 48-instruction body over 116 retained bytes with 1 observed direct callers. Mnemonic profile: push:10, mov:9, pop:7, je:4, cmp:4, call:4, test:2, add:2. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x121d8 (FUN_00df21d8), 0x178c0 (operator=). Direct callers (sample): 0x1c983c (FUN_00fa8c86). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e8d0e; no runtime behavior is claimed.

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
00fc8d0e push ebp
00fc8d0f mov ebp esp
00fc8d11 mov eax dword ptr [ebp + 8]
00fc8d14 push ebx
00fc8d15 push esi
00fc8d16 push edi
00fc8d17 mov edi dword ptr [ebp + 0xc]
00fc8d1a test eax eax
00fc8d1c je 0xfc8d58
00fc8d1e cmp byte ptr [eax] 0
00fc8d21 je 0xfc8d58
00fc8d23 mov esi dword ptr [0x160c7f4]
00fc8d29 cmp esi dword ptr [0x160c7f8]
00fc8d2f je 0xfc8d58
00fc8d31 lea ebx [eax + 1]
00fc8d34 cmp dword ptr [esi + 0x14] 0x10
00fc8d38 mov eax esi
00fc8d3a jb 0xfc8d3e
00fc8d3c mov eax dword ptr [esi]
00fc8d3e inc eax
00fc8d3f push eax
00fc8d40 push ebx
00fc8d41 call dword ptr [0x1133908]
00fc8d47 pop ecx
00fc8d48 pop ecx
00fc8d49 test eax eax
00fc8d4b je 0xfc8d75
00fc8d4d add esi 0x30
00fc8d50 cmp esi dword ptr [0x160c7f8]
00fc8d56 jne 0xfc8d34
00fc8d58 mov esi 0x1185e00
00fc8d5d push esi
```

## Acceptance
The per-RVA result in [acceptance-t314.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t314.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-314` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
