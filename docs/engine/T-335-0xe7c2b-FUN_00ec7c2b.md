# FUN_00ec7c2b (0xe7c2b)

- Ticket: T-335
- RVA: `0xe7c2b` / VA: `0xec7c2b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 145 bytes, decoded 145 bytes, 39 instructions
- Body SHA256: `58190094cddbb33e10ff210f311ccfa11933c1601fbf1ab4b0d79fc4ff91a3eb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xe7c2b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe7c2b.txt`

<!-- procedure-contracts: 0xe7c2b -->

## Observed static contract
- Direct callees observed: 0x24cb5d (FUN_0102cb5d), 0xbfdb (FUN_00debfdb)
- Direct callers observed (29 total): 0xa7252 (FUN_00e86fd1), 0xa864e (unnamed), 0xa984c (FUN_00e8975d), 0xaa8ff (FUN_00e8a7b3), 0xaafab (FUN_00e8ad4d), 0xab3ae (FUN_00e8affe), 0xb1687 (FUN_00e91654), 0xb1c21 (FUN_00e91b60)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: mov:16, cmp:5, je:3, jne:3, push:2, test:2, call:2, pop:2, jbe:1, shr:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec7c52, 0xec7c52, 0xec7cb7, 0xec7c6e, 0xec7cb7, 0x102cb5d, 0xec7cb7, 0xec7cb0

## Supported behavioral claims
This body a 39-instruction body over 145 retained bytes with 29 observed direct callers. Mnemonic profile: mov:16, cmp:5, je:3, jne:3, push:2, test:2, call:2, pop:2. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x24cb5d (FUN_0102cb5d), 0xbfdb (FUN_00debfdb). Direct callers (sample): 0xa7252 (FUN_00e86fd1), 0xa864e (unnamed), 0xa984c (FUN_00e8975d), 0xaa8ff (FUN_00e8a7b3), 0xaafab (FUN_00e8ad4d), 0xab3ae (FUN_00e8affe). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe7c2b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00ec7c2b push ebp
00ec7c2c mov ebp esp
00ec7c2e cmp byte ptr [ebp + 8] 0
00ec7c32 push esi
00ec7c33 mov esi ecx
00ec7c35 je 0xec7c52
00ec7c37 cmp byte ptr [esi + 0x14c] 0
00ec7c3e je 0xec7c52
00ec7c40 mov eax dword ptr [esi + 0x14]
00ec7c43 mov eax dword ptr [eax + 0x478]
00ec7c49 cmp byte ptr [eax + 0x33ca] 0
00ec7c50 jne 0xec7cb7
00ec7c52 mov ecx dword ptr [esi + 0x14]
00ec7c55 test dword ptr [ecx + 0x46c] 0x300
00ec7c5f jbe 0xec7c6e
00ec7c61 mov dword ptr [ecx + 0x710] 0x3e4ccccd
00ec7c6b mov ecx dword ptr [esi + 0x14]
00ec7c6e mov eax dword ptr [ecx + 0x2e8]
00ec7c74 shr eax 0x1a
00ec7c77 test al 1
00ec7c79 je 0xec7cb7
00ec7c7b call 0x102cb5d
00ec7c80 cmp dword ptr [esi + 0x140] 1
00ec7c87 jne 0xec7cb7
00ec7c89 mov ecx dword ptr [esi + 0x14]
00ec7c8c mov eax dword ptr [ecx + 0x740]
00ec7c92 cmp byte ptr [eax + 8] 0
00ec7c96 jne 0xec7cb0
00ec7c98 call 0xdebfdb
00ec7c9d mov ecx dword ptr [esi + 0x14]
00ec7ca0 mov edx dword ptr [ecx + 0x740]
00ec7ca6 mov ecx dword ptr [eax]
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
