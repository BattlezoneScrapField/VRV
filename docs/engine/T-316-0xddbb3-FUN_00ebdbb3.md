# FUN_00ebdbb3 (0xddbb3)

- Ticket: T-316
- RVA: `0xddbb3` / VA: `0xebdbb3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 172 bytes, decoded 172 bytes, 54 instructions
- Body SHA256: `340d7be3e30fc4ffe62a64883f11f718d5832939bfcaba4351f3e1de77c7d1b1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-316-0xddbb3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xddbb3.txt`

<!-- procedure-contracts: 0xddbb3 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0xde39f (FUN_00ebe357)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:20, cmp:4, jmp:4, movss:4, je:3, stosd:3, push:2, jle:2, jne:2, call:2, test:2, pop:2
- SSE/FPU mnemonics: movss
- Stack memory operands: 0
- Image immediates referenced: 0xebdc12, 0xebdc5b, 0xebdbd7, 0xebdbeb, 0xebdc5b, 0xdeb37d, 0xebdc07, 0xebdc0d

## Supported behavioral claims
This body a 54-instruction body over 172 retained bytes with 1 observed direct callers. Mnemonic profile: mov:20, cmp:4, jmp:4, movss:4, je:3, stosd:3, push:2, jle:2. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xde39f (FUN_00ebe357). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xddbb3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00ebdbb3 push esi
00ebdbb4 mov esi ecx
00ebdbb6 mov eax dword ptr [esi + 0x20]
00ebdbb9 cmp eax 2
00ebdbbc je 0xebdc12
00ebdbbe jle 0xebdc5b
00ebdbc4 cmp eax 4
00ebdbc7 jle 0xebdbd7
00ebdbc9 cmp eax 6
00ebdbcc je 0xebdbeb
00ebdbce cmp eax 8
00ebdbd1 jne 0xebdc5b
00ebdbd7 mov ecx dword ptr [esi + 0x24]
00ebdbda mov ecx dword ptr [ecx + 0x444]
00ebdbe0 call 0xdeb37d
00ebdbe5 test eax eax
00ebdbe7 jne 0xebdc07
00ebdbe9 jmp 0xebdc0d
00ebdbeb mov ecx dword ptr [esi + 0x24]
00ebdbee call 0xdeabb1
00ebdbf3 mov ecx dword ptr [eax + 0x30]
00ebdbf6 mov dword ptr [esi + 0x28] ecx
00ebdbf9 mov ecx dword ptr [eax + 0x34]
00ebdbfc mov dword ptr [esi + 0x2c] ecx
00ebdbff mov eax dword ptr [eax + 0x38]
00ebdc02 mov dword ptr [esi + 0x30] eax
00ebdc05 jmp 0xebdc5b
00ebdc07 mov eax dword ptr [eax + 0x2e0]
00ebdc0d mov dword ptr [esi + 0x34] eax
00ebdc10 jmp 0xebdc5b
00ebdc12 push edi
00ebdc13 xor eax eax
```

## Acceptance
The per-RVA result in [acceptance-t316.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t316.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-316` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
