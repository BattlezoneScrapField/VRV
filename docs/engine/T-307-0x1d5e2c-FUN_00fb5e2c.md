# FUN_00fb5e2c (0x1d5e2c)

- Ticket: T-307
- RVA: `0x1d5e2c` / VA: `0xfb5e2c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 121 bytes, decoded 121 bytes, 43 instructions
- Body SHA256: `d0f90b493424b9f0310998b15697a998a55dfd57ed3a22eed9a81c640fe469e3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x1d5e2c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d5e2c.txt`

<!-- procedure-contracts: 0x1d5e2c -->

## Observed static contract
- Direct callees observed: 0x1de6ac (FUN_00fbe6ac), 0x1df0c5 (FUN_00fbf0c5)
- Direct callers observed (16 total): 0xd5415 (FlagScore), 0xd5503 (FlagRecover), 0xd55e2 (FlagSteal), 0xd5f7d (GetPlayerName), 0xea906 (FUN_00eca49d), 0x197241 (FUN_00f77183), 0x19dd7e (FUN_00f7dd38), 0x1ab7cf (FUN_00f8b6be)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 10, "jumps_direct": 1, "returns": 5}`
- Mnemonic profile: cmp:5, mov:5, pop:5, ret:5, test:4, call:2, js:2, add:2, je:2, jne:2, jle:2, push:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbe6ac, 0xfb5e50, 0xfb5e50, 0xfb5e77, 0xfb5e67, 0x11b1eb0, 0xfb5e6a, 0xfb5e77

## Supported behavioral claims
This body a 43-instruction body over 121 retained bytes with 16 observed direct callers. Mnemonic profile: cmp:5, mov:5, pop:5, ret:5, test:4, call:2, js:2, add:2. Branch census: {"calls_direct": 2, "jumps_conditional": 10, "jumps_direct": 1, "returns": 5}. Resolved callees (sample): 0x1de6ac (FUN_00fbe6ac), 0x1df0c5 (FUN_00fbf0c5). Direct callers (sample): 0xd5415 (FlagScore), 0xd5503 (FlagRecover), 0xd55e2 (FlagSteal), 0xd5f7d (GetPlayerName), 0xea906 (FUN_00eca49d), 0x197241 (FUN_00f77183). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d5e2c; no runtime behavior is claimed.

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
00fb5e2c push ecx
00fb5e2d call 0xfbe6ac
00fb5e32 test eax eax
00fb5e34 js 0xfb5e50
00fb5e36 cmp eax dword ptr [0x129aa58]
00fb5e3c jge 0xfb5e50
00fb5e3e imul ecx eax 0xf70
00fb5e44 mov eax dword ptr [0x129aa54]
00fb5e49 add eax 0x14
00fb5e4c add eax ecx
00fb5e4e pop ecx
00fb5e4f ret
00fb5e50 cmp byte ptr [0x129aa29] 0
00fb5e57 je 0xfb5e77
00fb5e59 cmp ecx 0xf
00fb5e5c ja 0xfb5e67
00fb5e5e mov eax dword ptr [ecx*4 + 0x11b1eb0]
00fb5e65 jmp 0xfb5e6a
00fb5e67 or eax 0xffffffff
00fb5e6a test eax eax
00fb5e6c js 0xfb5e77
00fb5e6e mov ecx eax
00fb5e70 call 0xfbf0c5
00fb5e75 pop ecx
00fb5e76 ret
00fb5e77 cmp dword ptr [0x129b324] 1
00fb5e7e jne 0xfb5e91
00fb5e80 test ecx ecx
00fb5e82 jle 0xfb5e8b
00fb5e84 mov eax dword ptr [0xb65cf6c]
00fb5e89 pop ecx
00fb5e8a ret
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
