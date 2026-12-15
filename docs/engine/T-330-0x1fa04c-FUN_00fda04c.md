# FUN_00fda04c (0x1fa04c)

- Ticket: T-330
- RVA: `0x1fa04c` / VA: `0xfda04c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 35 instructions
- Body SHA256: `89e89e5b0c4e4b06145c97f27769285c326cd47e934e49b00984a7cf69e9c11b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1fa04c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fa04c.txt`

<!-- procedure-contracts: 0x1fa04c -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x20111e (FUN_00fe111e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1fa11b (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1125830, 0xe539f5, 0xfe111e, 0x11b80e0, 0xfda0d5, 0x11b80ac, 0x1191c2c, 0x11b70f0

## Supported behavioral claims
This body a 35-instruction body over 147 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x20111e (FUN_00fe111e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1fa11b (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fa04c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00fda04c push 4
00fda04e mov eax 0x1125830
00fda053 call 0xe539f5
00fda058 mov esi ecx
00fda05a mov dword ptr [ebp - 0x10] esi
00fda05d push dword ptr [ebp + 8]
00fda060 call 0xfe111e
00fda065 and dword ptr [ebp - 4] 0
00fda069 mov ecx 0x4c0
00fda06e mov eax dword ptr [0x12a23b0]
00fda073 mov dword ptr [esi] 0x11b80e0
00fda079 cmp eax ecx
00fda07b jae 0xfda0d5
00fda07d push eax
00fda07e mov edi 0x11b80ac
00fda083 mov dword ptr [0xb642060] 0x1191c2c
00fda08d mov dword ptr [0xb642058] edi
00fda093 mov dword ptr [0xb64205c] 0x17
00fda09d mov dword ptr [0xb642064] 1
00fda0a7 mov byte ptr [0xb642069] 1
00fda0ae mov eax dword ptr [esi + 0x4a0]
00fda0b4 push ecx
00fda0b5 add eax 0x28
00fda0b8 push eax
00fda0b9 push 0x11b70f0
00fda0be push 0xb642054
00fda0c3 call 0x110d6a8
00fda0c8 add esp 0x14
00fda0cb mov ecx edi
00fda0cd push 0x18
00fda0cf pop edx
00fda0d0 call 0x110d53a
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
