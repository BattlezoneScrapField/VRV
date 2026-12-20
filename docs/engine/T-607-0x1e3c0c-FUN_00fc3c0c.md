# FUN_00fc3c0c (0x1e3c0c)

- Ticket: T-607
- RVA: `0x1e3c0c` / VA: `0xfc3c0c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1400 bytes, decoded 1400 bytes, 350 instructions
- Body SHA256: `8ad561209452c974caee96ef85e2fe25fe00ce27d5bc7ab41b291f35d191ae15`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e3c0c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e3c0c.txt`

<!-- procedure-contracts: 0x1e3c0c -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x214387 (FUN_00ff4387), 0x7458d (memset), 0x2af96 (FUN_00e0af96), 0x2b082 (FUN_00e0b082), 0x2b082 (FUN_00e0b082), 0x2bbf5 (FUN_00e0bbf5), 0x2b199 (FUN_00e0b199)
- Direct callers observed (3 total): 0x1deff3 (FUN_00fbea82), 0x1e5712 (FUN_00fc56f2), 0x1e5de2 (FUN_00fc5dcb)
- Branch census: `{"calls_direct": 25, "calls_indirect": 18, "jumps_conditional": 15, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:92, push:89, call:43, lea:34, pop:16, jne:11, cmp:10, stosd:8, xor:7, add:6, inc:5, sub:5
- SSE/FPU mnemonics: none
- Stack memory operands: 76
- Image immediates referenced: 0x1124d0b, 0xe53a29, 0xfc417c, 0xfc417c, 0xfc417c, 0xfc3c56, 0xff4387, 0xe5458d

## Supported behavioral claims
A 350-instruction body over 1400 retained bytes with 3 observed direct callers. Mnemonic profile: mov:92, push:89, call:43, lea:34, pop:16, jne:11, cmp:10, stosd:8, xor:7, add:6, inc:5, sub:5. Branch census: {"calls_direct": 25, "calls_indirect": 18, "jumps_conditional": 15, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x214387 (FUN_00ff4387), 0x7458d (memset), 0x2af96 (FUN_00e0af96), 0x2b082 (FUN_00e0b082), 0x2b082 (FUN_00e0b082). Direct callers (sample): 0x1deff3 (FUN_00fbea82), 0x1e5712 (FUN_00fc56f2), 0x1e5de2 (FUN_00fc5dcb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e3c0c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 350 instructions)
```asm
00fc3c0c push 0x4d8
00fc3c11 mov eax 0x1124d0b
00fc3c16 call 0xe53a29
00fc3c1b mov esi ecx
00fc3c1d mov dword ptr [ebp - 0x4e4] esi
00fc3c23 xor edx edx
00fc3c25 cmp dword ptr [esi + 0x1c] edx
00fc3c28 je 0xfc417c
00fc3c2e mov eax dword ptr [0x12a2ec0]
00fc3c33 cmp byte ptr [eax + 0xda] dl
00fc3c39 jne 0xfc417c
00fc3c3f cmp dword ptr [esi + 0x48] -1
00fc3c43 je 0xfc417c
00fc3c49 mov ebx 0x400
00fc3c4e lea eax [ebp - 0x414]
00fc3c54 mov ecx ebx
00fc3c56 mov byte ptr [eax] dl
00fc3c58 inc eax
00fc3c59 sub ecx 1
00fc3c5c jne 0xfc3c56
00fc3c5e mov dword ptr [ebp - 0x448] edx
00fc3c64 mov dword ptr [ebp - 0x444] 0xf
00fc3c6e mov byte ptr [ebp - 0x458] dl
00fc3c74 mov dword ptr [ebp - 4] edx
00fc3c77 lea edx [ebp - 0x458]
00fc3c7d mov ecx dword ptr [esi + 0x40]
00fc3c80 sar ecx 4
00fc3c83 call 0xff4387
00fc3c88 push 0x38
00fc3c8a lea eax [ebp - 0x4b4]
00fc3c90 push 0
00fc3c92 push eax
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
