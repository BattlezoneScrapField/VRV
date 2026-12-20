# SetCommand (0xd36d3)

- Ticket: T-604
- RVA: `0xd36d3` / VA: `0xeb36d3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 47 instructions
- Body SHA256: `82d1f2aab317c1e056014e680f83515942df5a75b7bf783e1bce632b7156caa1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd36d3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd36d3.txt`

<!-- procedure-contracts: 0xd36d3 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xb37d (FUN_00deb37d), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xa126f (FUN_00e8126f), 0x1553de (FUN_00f353de), 0x739be (__EH_epilog3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:20, call:7, push:6, lea:2, test:2, je:2, cmp:1, ja:1, and:1, xor:1, pop:1, rep stosd:1
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0x111ea6a, 0xe539f5, 0xeb3755, 0xdeb37d, 0xeb3755, 0x110c613, 0xeb3741, 0xdeabb1

## Supported behavioral claims
A 47-instruction body over 136 retained bytes with 0 observed direct callers. Mnemonic profile: mov:20, call:7, push:6, lea:2, test:2, je:2, cmp:1, ja:1, and:1, xor:1, pop:1, rep stosd:1. Branch census: {"calls_direct": 7, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xb37d (FUN_00deb37d), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xa126f (FUN_00e8126f), 0x1553de (FUN_00f353de). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd36d3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00eb36d3 push 0x18
00eb36d5 mov eax 0x111ea6a
00eb36da call 0xe539f5
00eb36df mov edi dword ptr [ebp + 0xc]
00eb36e2 lea eax [edi - 1]
00eb36e5 cmp eax 0x34
00eb36e8 ja 0xeb3755
00eb36ea mov ecx dword ptr [ebp + 8]
00eb36ed call 0xdeb37d
00eb36f2 mov esi eax
00eb36f4 test esi esi
00eb36f6 je 0xeb3755
00eb36f8 mov ecx dword ptr [ebp + 0x10]
00eb36fb and dword ptr [ebp - 0x14] 0
00eb36ff mov dword ptr [ebp - 0x24] ecx
00eb3702 mov ecx dword ptr [ebp + 0x14]
00eb3705 mov dword ptr [ebp - 0x1c] ecx
00eb3708 mov ecx 0x1496cd8
00eb370d push 0x18
00eb370f mov dword ptr [ebp - 0x20] edi
00eb3712 call 0x110c613
00eb3717 mov ebx eax
00eb3719 mov dword ptr [ebp + 0xc] ebx
00eb371c xor eax eax
00eb371e mov dword ptr [ebp - 4] eax
00eb3721 test ebx ebx
00eb3723 je 0xeb3741
00eb3725 push 6
00eb3727 pop ecx
00eb3728 mov edi ebx
00eb372a rep stosd dword ptr es:[edi] eax
00eb372c mov ecx esi
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
