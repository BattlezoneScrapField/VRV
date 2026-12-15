# FUN_00e8affe (0xaaffe)

- Ticket: T-328
- RVA: `0xaaffe` / VA: `0xe8affe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1049 bytes, decoded 1049 bytes, 270 instructions
- Body SHA256: `abb7bb878e5e288c0ddaa585f5e7da83e4c770c19326a3f9488fec2d3e79e8e3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0xaaffe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaaffe.txt`

<!-- procedure-contracts: 0xaaffe -->

## Observed static contract
- Direct callees observed: 0xa1bb7 (FUN_00e81bb7), 0xe5cd4 (FUN_00ec5cd4), 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0x156ad3 (FUN_00f36ad3), 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xc9d6 (FUN_00dec9d6)
- Direct callers observed (3 total): 0xaba8f (unnamed), 0xabcd6 (FUN_00e8bc83), 0xabe72 (FUN_00e8bd3b)
- Branch census: `{"calls_direct": 21, "calls_indirect": 2, "jumps_conditional": 30, "jumps_direct": 11, "returns": 1}`
- Mnemonic profile: mov:88, call:23, push:14, test:14, movss:14, je:12, cmp:11, lea:11, jne:11, jmp:11, pop:9, mulss:7
- SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss, ucomiss
- Stack memory operands: 18
- Image immediates referenced: 0xe8b027, 0xe81bb7, 0xec5cd4, 0xe8b3cf, 0xe8b3c1, 0xe8b410, 0xe8b3b5, 0xe8b204

## Supported behavioral claims
This body a 270-instruction body over 1049 retained bytes with 3 observed direct callers. Mnemonic profile: mov:88, call:23, push:14, test:14, movss:14, je:12, cmp:11, lea:11. Branch census: {"calls_direct": 21, "calls_indirect": 2, "jumps_conditional": 30, "jumps_direct": 11, "returns": 1}. Resolved callees (sample): 0xa1bb7 (FUN_00e81bb7), 0xe5cd4 (FUN_00ec5cd4), 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0x156ad3 (FUN_00f36ad3), 0xb37d (FUN_00deb37d). Direct callers (sample): 0xaba8f (unnamed), 0xabcd6 (FUN_00e8bc83), 0xabe72 (FUN_00e8bd3b). SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss, ucomiss. These are static observations from the retained linear decode of 0xaaffe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 270 instructions)
```asm
00e8affe push ebp
00e8afff mov ebp esp
00e8b001 sub esp 0x18
00e8b004 push ebx
00e8b005 push esi
00e8b006 mov esi dword ptr [ebp + 8]
00e8b009 mov ebx ecx
00e8b00b push edi
00e8b00c cmp esi 1
00e8b00f je 0xe8b027
00e8b011 mov ecx dword ptr [ebx + 0x14]
00e8b014 lea eax [ebx + 0x124]
00e8b01a push eax
00e8b01b lea edx [ebx + 0xb4]
00e8b021 call 0xe81bb7
00e8b026 pop ecx
00e8b027 mov ecx ebx
00e8b029 call 0xec5cd4
00e8b02e xor ecx ecx
00e8b030 mov dword ptr [ebp - 8] ecx
00e8b033 sub esi ecx
00e8b035 je 0xe8b3cf
00e8b03b sub esi 1
00e8b03e je 0xe8b3c1
00e8b044 sub esi 1
00e8b047 jne 0xe8b410
00e8b04d mov esi dword ptr [ebx + 0x98]
00e8b053 mov dword ptr [ebp - 4] esi
00e8b056 test esi esi
00e8b058 je 0xe8b3b5
00e8b05e mov eax dword ptr [0x12a8e18]
00e8b063 mov eax dword ptr [eax + 0x60]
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
