# FUN_00e0edcd (0x2edcd)

- Ticket: T-336
- RVA: `0x2edcd` / VA: `0xe0edcd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 197 bytes, decoded 197 bytes, 91 instructions
- Body SHA256: `0af387685c7bdf705f872e808c437003207f137eb29f98a3aed224cfd6604031`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2edcd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2edcd.txt`

<!-- procedure-contracts: 0x2edcd -->

## Observed static contract
- Direct callees observed: 0x2ee92 (FUN_00e0ee92), 0x2edcd (FUN_00e0edcd), 0x2edcd (FUN_00e0edcd), 0x2f09b (FUN_00e0f09b), 0x2f11a (FUN_00e0f11a), 0x2f1b7 (FUN_00e0f1b7)
- Direct callers observed (3 total): 0x2ee39 (FUN_00e0edcd), 0x2ee48 (FUN_00e0edcd), 0x1e8cf2 (FUN_00fc8c31)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:26, push:14, pop:12, cmp:6, call:6, sub:5, cdq:4, idiv:4, jle:3, sar:2, jmp:2, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 14
- Image immediates referenced: 0xe0ee7d, 0xe0ee61, 0xe0ee92, 0xe0ee43, 0xe0edcd, 0xe0ee50, 0xe0edcd, 0xe0edf3

## Supported behavioral claims
This body a 91-instruction body over 197 retained bytes with 3 observed direct callers. Mnemonic profile: mov:26, push:14, pop:12, cmp:6, call:6, sub:5, cdq:4, idiv:4. Branch census: {"calls_direct": 6, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x2ee92 (FUN_00e0ee92), 0x2edcd (FUN_00e0edcd), 0x2edcd (FUN_00e0edcd), 0x2f09b (FUN_00e0f09b), 0x2f11a (FUN_00e0f11a), 0x2f1b7 (FUN_00e0f1b7). Direct callers (sample): 0x2ee39 (FUN_00e0edcd), 0x2ee48 (FUN_00e0edcd), 0x1e8cf2 (FUN_00fc8c31). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2edcd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 91 instructions)
```asm
00e0edcd push ebp
00e0edce mov ebp esp
00e0edd0 sub esp 0xc
00e0edd3 push ebx
00e0edd4 push esi
00e0edd5 mov esi edx
00e0edd7 mov ebx dword ptr [ebp + 0xc]
00e0edda push edi
00e0eddb mov edi ecx
00e0eddd mov eax esi
00e0eddf sub eax edi
00e0ede1 push 0x30
00e0ede3 pop ecx
00e0ede4 cdq
00e0ede5 idiv ecx
00e0ede7 mov dword ptr [ebp - 4] ecx
00e0edea cmp eax 0x20
00e0eded jle 0xe0ee7d
00e0edf3 cmp dword ptr [ebp + 8] 0
00e0edf7 jle 0xe0ee61
00e0edf9 push ebx
00e0edfa push esi
00e0edfb mov edx edi
00e0edfd lea ecx [ebp - 0xc]
00e0ee00 call 0xe0ee92
00e0ee05 pop ecx
00e0ee06 pop ecx
00e0ee07 mov ecx dword ptr [ebp + 8]
00e0ee0a mov eax ecx
00e0ee0c sar eax 2
00e0ee0f sar ecx 1
00e0ee11 add ecx eax
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
