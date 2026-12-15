# FUN_00f5ccd1 (0x17ccd1)

- Ticket: T-514
- RVA: `0x17ccd1` / VA: `0xf5ccd1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 142 bytes, decoded 142 bytes, 46 instructions
- Body SHA256: `a22c7c629e241b5d5d8fe11cb29a40ca9f488234bf784ca633425188427a8971`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-514-0x17ccd1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17ccd1.txt`

<!-- procedure-contracts: 0x17ccd1 -->

## Observed static contract
- Direct callees observed: 0x17526e (FUN_00f5526e)
- Direct callers observed (3 total): 0x45ea (unnamed), 0x460b (unnamed), 0x462c (unnamed)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:12, mov:11, stosd:3, and:3, pop:3, call:2, lea:2, cmp:2, je:2, jmp:2, xor:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xf5526e, 0x11a4d04, 0x11a4cb8, 0x1133958, 0xf5cd42, 0xf5cd39, 0xf5cd4f, 0xf5cd4f

## Supported behavioral claims
A 46-instruction body over 142 retained bytes with 3 observed direct callers. Mnemonic profile: push:12, mov:11, stosd:3, and:3, pop:3, call:2, lea:2, cmp:2, je:2, jmp:2, xor:1, add:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x17526e (FUN_00f5526e). Direct callers (sample): 0x45ea (unnamed), 0x460b (unnamed), 0x462c (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17ccd1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00f5ccd1 push ebp
00f5ccd2 mov ebp esp
00f5ccd4 push ecx
00f5ccd5 mov eax dword ptr [ebp + 8]
00f5ccd8 push ebx
00f5ccd9 push esi
00f5ccda push edi
00f5ccdb push ecx
00f5ccdc push dword ptr [ebp + 0xc]
00f5ccdf mov esi ecx
00f5cce1 push eax
00f5cce2 mov dword ptr [ebp - 4] esi
00f5cce5 call 0xf5526e
00f5ccea lea ebx [esi + 0x27d0]
00f5ccf0 mov dword ptr [esi] 0x11a4d04
00f5ccf6 xor eax eax
00f5ccf8 mov edi ebx
00f5ccfa push -1
00f5ccfc push 0x11a4cb8
00f5cd01 push 0x40
00f5cd03 stosd dword ptr es:[edi] eax
00f5cd04 stosd dword ptr es:[edi] eax
00f5cd05 stosd dword ptr es:[edi] eax
00f5cd06 lea eax [esi + 0x26d0]
00f5cd0c push eax
00f5cd0d call dword ptr [0x1133958]
00f5cd13 mov eax dword ptr [ebp + 8]
00f5cd16 add esp 0x10
00f5cd19 cmp eax 0x414d4d4f
00f5cd1e je 0xf5cd42
00f5cd20 mov dword ptr [ebx] 0x447a0000
00f5cd26 cmp eax 0x524b4954
```

## Acceptance
The per-RVA result in [acceptance-t514.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t514.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-514` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
