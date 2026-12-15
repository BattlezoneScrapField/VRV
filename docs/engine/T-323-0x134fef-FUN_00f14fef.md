# FUN_00f14fef (0x134fef)

- Ticket: T-323
- RVA: `0x134fef` / VA: `0xf14fef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 158 bytes, decoded 158 bytes, 39 instructions
- Body SHA256: `6620caaac84f18100ebe15cc75780edad5b4b83219227fc4d58d117e192c8e0c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-323-0x134fef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x134fef.txt`

<!-- procedure-contracts: 0x134fef -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x135384 (FUN_00f15384), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (3 total): 0x19f7d (unnamed), 0x134d4f (unnamed), 0x14f9f3 (FUN_00f2f655)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:16, push:12, call:5, and:1, cmp:1, jae:1, lea:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x1120c7f, 0xe539f5, 0xf15384, 0x119ba0c, 0xf15083, 0x118b598, 0x11879b4, 0x119b838

## Supported behavioral claims
This body a 39-instruction body over 158 retained bytes with 3 observed direct callers. Mnemonic profile: mov:16, push:12, call:5, and:1, cmp:1, jae:1, lea:1, add:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x135384 (FUN_00f15384), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x19f7d (unnamed), 0x134d4f (unnamed), 0x14f9f3 (FUN_00f2f655). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x134fef; no runtime behavior is claimed.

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
00f14fef push 8
00f14ff1 mov eax 0x1120c7f
00f14ff6 call 0xe539f5
00f14ffb mov esi ecx
00f14ffd mov dword ptr [ebp - 0x10] esi
00f15000 mov edi dword ptr [ebp + 0x18]
00f15003 push 0x12
00f15005 push edi
00f15006 push dword ptr [ebp + 0x14]
00f15009 push dword ptr [ebp + 0x10]
00f1500c push dword ptr [ebp + 0xc]
00f1500f push dword ptr [ebp + 8]
00f15012 call 0xf15384
00f15017 and dword ptr [ebp - 4] 0
00f1501b mov ecx 0x420
00f15020 mov eax dword ptr [0x12a23b0]
00f15025 mov dword ptr [esi] 0x119ba0c
00f1502b cmp eax ecx
00f1502d jae 0xf15083
00f1502f push eax
00f15030 push ecx
00f15031 lea eax [edi + 0x28]
00f15034 mov dword ptr [0xb642060] 0x118b598
00f1503e push eax
00f1503f push 0x11879b4
00f15044 mov ebx 0x119b838
00f15049 mov dword ptr [0xb64205c] 0xd7
00f15053 push 0xb642054
00f15058 mov dword ptr [0xb642058] ebx
00f1505e mov dword ptr [0xb642064] 1
00f15068 mov byte ptr [0xb642069] 1
00f1506f call 0x110d6a8
```

## Acceptance
The per-RVA result in [acceptance-t323.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t323.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-323` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
