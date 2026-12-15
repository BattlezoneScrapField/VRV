# FUN_00f9efec (0x1befec)

- Ticket: T-280
- RVA: `0x1befec` / VA: `0xf9efec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 221 bytes, decoded 221 bytes, 69 instructions
- Body SHA256: `9741a84e290c5bd3675050c5c3ca078f14e2487949406469f9904c3bd53d485a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-280-0x1befec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1befec.txt`

<!-- procedure-contracts: 0x1befec -->

## Observed static contract
- Direct callees observed: 0x22279b (FUN_0100279b), 0x1bf1e2 (FUN_00f9f1e2), 0x120ed (FUN_00df20ed), 0xb26e (FUN_00deb26e), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x1d0ae9 (FUN_00fb096a)
- Branch census: `{"calls_direct": 5, "calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:19, push:10, call:8, pop:7, cmp:5, test:3, je:3, lea:3, xor:2, jne:2, and:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x123c034, 0x113318c, 0xf9f0b7, 0xf9f0b7, 0xf9f0b7, 0x1133140, 0xf9f09b, 0xf9f060

## Supported behavioral claims
This body a 69-instruction body over 221 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, push:10, call:8, pop:7, cmp:5, test:3, je:3, lea:3. Branch census: {"calls_direct": 5, "calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x22279b (FUN_0100279b), 0x1bf1e2 (FUN_00f9f1e2), 0x120ed (FUN_00df20ed), 0xb26e (FUN_00deb26e), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1d0ae9 (FUN_00fb096a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1befec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 69 instructions)
```asm
00f9efec push ebp
00f9efed mov ebp esp
00f9efef and esp 0xfffffff8
00f9eff2 push ecx
00f9eff3 mov eax dword ptr [0x123c034]
00f9eff8 xor eax esp
00f9effa mov dword ptr [esp] eax
00f9effd push ebx
00f9effe push esi
00f9efff push edi
00f9f000 call dword ptr [0x113318c]
00f9f006 cmp dword ptr [0x129aa2c] eax
00f9f00c jne 0xf9f0b7
00f9f012 mov edi dword ptr [0x12a21a0]
00f9f018 test edi edi
00f9f01a je 0xf9f0b7
00f9f020 cmp byte ptr [edi + 0x6d0] 0
00f9f027 je 0xf9f0b7
00f9f02d lea ebx [edi + 0x6b8]
00f9f033 push ebx
00f9f034 call dword ptr [0x1133140]
00f9f03a jmp 0xf9f09b
00f9f03c mov esi dword ptr [edi + 0x6d4]
00f9f042 mov esi dword ptr [esi]
00f9f044 cmp dword ptr [esi + 0xc] 0
00f9f048 je 0xf9f060
00f9f04a mov ecx dword ptr [0x12a8e18]
00f9f050 call 0x100279b
00f9f055 mov ecx dword ptr [edi + 0x6d8]
00f9f05b cmp eax dword ptr [esi + 0xc]
00f9f05e jbe 0xf9f0a5
00f9f060 lea ecx [esi + 0x10]
```

## Acceptance
The per-RVA result in [acceptance-t280.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t280.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-280` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
