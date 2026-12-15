# FUN_00deb00f (0xb00f)

- Ticket: T-379
- RVA: `0xb00f` / VA: `0xdeb00f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 17 instructions
- Body SHA256: `4dd8d46bdbbaed5fd201f370c92c346888a7c73e7731ccd0f1bafe0b995c7a80`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0xb00f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb00f.txt`

<!-- procedure-contracts: 0xb00f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0xaf78 (FUN_00deaf4b), 0x1cfc2 (FUN_00dfcf83), 0x35a93 (FUN_00e15a54), 0x3f0fd (FUN_00e1f0b1), 0x681af (FUN_00e4817b)
- Branch census: `{"jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:5, sub:2, cmp:2, push:1, sar:1, shr:1, ja:1, lea:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb031, 0xdeb034

## Supported behavioral claims
This body a 17-instruction body over 41 retained bytes with 5 observed direct callers. Mnemonic profile: mov:5, sub:2, cmp:2, push:1, sar:1, shr:1, ja:1, lea:1, jae:1, pop:1, ret:1. Branch census: {"jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xaf78 (FUN_00deaf4b), 0x1cfc2 (FUN_00dfcf83), 0x35a93 (FUN_00e15a54), 0x3f0fd (FUN_00e1f0b1), 0x681af (FUN_00e4817b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb00f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00deb00f push ebp
00deb010 mov ebp esp
00deb012 mov edx dword ptr [ecx + 8]
00deb015 mov eax 0x3fffffff
00deb01a sub edx dword ptr [ecx]
00deb01c sar edx 2
00deb01f mov ecx edx
00deb021 shr ecx 1
00deb023 sub eax ecx
00deb025 cmp edx eax
00deb027 ja 0xdeb031
00deb029 lea eax [ecx + edx]
00deb02c cmp eax dword ptr [ebp + 8]
00deb02f jae 0xdeb034
00deb031 mov eax dword ptr [ebp + 8]
00deb034 pop ebp
00deb035 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
