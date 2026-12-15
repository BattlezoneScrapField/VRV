# FUN_00e3e5af (0x5e5af)

- Ticket: T-311
- RVA: `0x5e5af` / VA: `0xe3e5af`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 348 bytes, decoded 348 bytes, 141 instructions
- Body SHA256: `c77d28ce2a48ad92f81a8e3ebefdfef25e5125f5039d9ea95172061d4b28cee1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-311-0x5e5af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5e5af.txt`

<!-- procedure-contracts: 0x5e5af -->

## Observed static contract
- Direct callees observed: 0x5b265 (FUN_00e3b265)
- Direct callers observed (2 total): 0x5f2d5 (FUN_00e3f280), 0x6089e (FUN_00e40865)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 18, "jumps_direct": 19, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:29, push:22, jmp:20, je:9, sub:8, pop:7, xor:6, cmp:5, jne:5, and:4, inc:4, add:4
- SSE/FPU mnemonics: none
- Stack memory operands: 24
- Image immediates referenced: 0xe3e5cf, 0xe3e5da, 0xe3e704, 0xe3e654, 0xe3e650, 0xe3e62d, 0xe3e629, 0xe3e625

## Supported behavioral claims
This body a 141-instruction body over 348 retained bytes with 2 observed direct callers. Mnemonic profile: mov:29, push:22, jmp:20, je:9, sub:8, pop:7, xor:6, cmp:5. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 18, "jumps_direct": 19, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x5b265 (FUN_00e3b265). Direct callers (sample): 0x5f2d5 (FUN_00e3f280), 0x6089e (FUN_00e40865). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5e5af; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 141 instructions)
```asm
00e3e5af push ebp
00e3e5b0 mov ebp esp
00e3e5b2 sub esp 0x1c
00e3e5b5 mov al byte ptr [ecx]
00e3e5b7 push ebx
00e3e5b8 mov dword ptr [ebp - 0x14] edx
00e3e5bb xor edx edx
00e3e5bd mov dword ptr [ebp - 4] edx
00e3e5c0 push esi
00e3e5c1 push edi
00e3e5c2 cmp al 0x2b
00e3e5c4 jne 0xe3e5cf
00e3e5c6 mov dword ptr [ebp - 8] 1
00e3e5cd jmp 0xe3e5da
00e3e5cf cmp al 0x2d
00e3e5d1 jne 0xe3e704
00e3e5d7 and dword ptr [ebp - 8] edx
00e3e5da inc ecx
00e3e5db and dword ptr [ebp - 0xc] edx
00e3e5de movsx ebx byte ptr [ecx]
00e3e5e1 inc ecx
00e3e5e2 mov dword ptr [ebp - 0x10] ecx
00e3e5e5 cmp ebx 0x6d
00e3e5e8 jg 0xe3e654
00e3e5ea je 0xe3e650
00e3e5ec cmp ebx 0x65
00e3e5ef jg 0xe3e62d
00e3e5f1 je 0xe3e629
00e3e5f3 mov eax ebx
00e3e5f5 sub eax 0
00e3e5f8 je 0xe3e625
00e3e5fa sub eax 0x2b
```

## Acceptance
The per-RVA result in [acceptance-t311.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t311.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-311` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
