# FUN_00fbd2bc (0x1dd2bc)

- Ticket: T-337
- RVA: `0x1dd2bc` / VA: `0xfbd2bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 160 bytes, decoded 160 bytes, 65 instructions
- Body SHA256: `09e1a2f4b7c419487f96699857272c669af772d1dbd024e4480944d0a40a102f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1dd2bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd2bc.txt`

<!-- procedure-contracts: 0x1dd2bc -->

## Observed static contract
- Direct callees observed: 0x1d9b3b (FUN_00fb9b3b), 0x1d9b78 (FUN_00fb9b78), 0x1ea976 (FUN_00fca976), 0x1d8e59 (FUN_00fb8e59)
- Direct callers observed (2 total): 0x1c30ec (FUN_00fa2cd0), 0x1c314c (FUN_00fa2cd0)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:15, mov:14, cmp:6, pop:4, je:4, call:4, xor:2, test:2, stosd:2, add:2, jne:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0xfbd2e6, 0xfbd2e6, 0xfbd2e8, 0x123da00, 0xfbd355, 0xfbd355, 0xfbd348, 0xfbd32e

## Supported behavioral claims
This body a 65-instruction body over 160 retained bytes with 2 observed direct callers. Mnemonic profile: push:15, mov:14, cmp:6, pop:4, je:4, call:4, xor:2, test:2. Branch census: {"calls_direct": 4, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1d9b3b (FUN_00fb9b3b), 0x1d9b78 (FUN_00fb9b78), 0x1ea976 (FUN_00fca976), 0x1d8e59 (FUN_00fb8e59). Direct callers (sample): 0x1c30ec (FUN_00fa2cd0), 0x1c314c (FUN_00fa2cd0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd2bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00fbd2bc push ebp
00fbd2bd mov ebp esp
00fbd2bf push ecx
00fbd2c0 push ecx
00fbd2c1 mov eax dword ptr [ebp + 0xc]
00fbd2c4 push ebx
00fbd2c5 push esi
00fbd2c6 push edi
00fbd2c7 xor ebx ebx
00fbd2c9 mov dword ptr [ebp - 4] ecx
00fbd2cc push 5
00fbd2ce mov dword ptr [eax] ebx
00fbd2d0 mov dl bl
00fbd2d2 mov eax dword ptr [0x12a219c]
00fbd2d7 pop esi
00fbd2d8 cmp eax esi
00fbd2da je 0xfbd2e6
00fbd2dc cmp eax 8
00fbd2df je 0xfbd2e6
00fbd2e1 cmp eax 9
00fbd2e4 jne 0xfbd2e8
00fbd2e6 mov dl 1
00fbd2e8 cmp dword ptr [0x123da00] ebx
00fbd2ee jl 0xfbd355
00fbd2f0 test dl dl
00fbd2f2 je 0xfbd355
00fbd2f4 xor eax eax
00fbd2f6 lea edi [ecx + 0x23d]
00fbd2fc stosd dword ptr es:[edi] eax
00fbd2fd stosd dword ptr es:[edi] eax
00fbd2fe stosw word ptr es:[edi] ax
00fbd300 mov eax dword ptr [ebp + 8]
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
