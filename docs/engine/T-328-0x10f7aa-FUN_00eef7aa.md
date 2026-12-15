# FUN_00eef7aa (0x10f7aa)

- Ticket: T-328
- RVA: `0x10f7aa` / VA: `0xeef7aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 116 bytes, decoded 116 bytes, 40 instructions
- Body SHA256: `dc1847be4f5512c68ab9077fb382abe40593b8d56c442f7cf692414e7acd4ae0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x10f7aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10f7aa.txt`

<!-- procedure-contracts: 0x10f7aa -->

## Observed static contract
- Direct callees observed: 0x3339b4 (FUN_011139b4), 0x26fe5d (FUN_0104fe5d), 0x272581 (FUN_01052581)
- Direct callers observed (1 total): 0x110b70 (FUN_00ef07ac)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:12, push:6, pop:6, cmp:5, call:3, jge:2, add:2, jl:2, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeef81a, 0xeef809, 0xeef7fc, 0x1247d28, 0x11139b4, 0x104fe5d, 0xeef7d5, 0xeef7cb

## Supported behavioral claims
This body a 40-instruction body over 116 retained bytes with 1 observed direct callers. Mnemonic profile: mov:12, push:6, pop:6, cmp:5, call:3, jge:2, add:2, jl:2. Branch census: {"calls_direct": 3, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x3339b4 (FUN_011139b4), 0x26fe5d (FUN_0104fe5d), 0x272581 (FUN_01052581). Direct callers (sample): 0x110b70 (FUN_00ef07ac). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10f7aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00eef7aa push ecx
00eef7ab cmp byte ptr [0x126c0a3] 0
00eef7b2 push esi
00eef7b3 push edi
00eef7b4 je 0xeef81a
00eef7b6 mov esi dword ptr [0x126c118]
00eef7bc mov eax dword ptr [0x126c120]
00eef7c1 mov ecx dword ptr [0x126c11c]
00eef7c7 cmp esi eax
00eef7c9 jge 0xeef809
00eef7cb mov edi dword ptr [0x126c114]
00eef7d1 cmp edi ecx
00eef7d3 jge 0xeef7fc
00eef7d5 mov ecx 0x1247d28
00eef7da call 0x11139b4
00eef7df push eax
00eef7e0 mov edx esi
00eef7e2 mov ecx edi
00eef7e4 call 0x104fe5d
00eef7e9 pop ecx
00eef7ea mov ecx dword ptr [0x126c11c]
00eef7f0 add edi 0x10
00eef7f3 cmp edi ecx
00eef7f5 jl 0xeef7d5
00eef7f7 mov eax dword ptr [0x126c120]
00eef7fc add esi 0x10
00eef7ff cmp esi eax
00eef801 jl 0xeef7cb
00eef803 mov esi dword ptr [0x126c118]
00eef809 push eax
00eef80a push ecx
00eef80b mov ecx dword ptr [0x126c114]
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
