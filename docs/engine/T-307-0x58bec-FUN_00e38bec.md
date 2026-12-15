# FUN_00e38bec (0x58bec)

- Ticket: T-307
- RVA: `0x58bec` / VA: `0xe38bec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 22 instructions
- Body SHA256: `d8d6fceb3d3281a2ce292ce7b3b574d2c4be680df50929efda8b706765359011`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x58bec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x58bec.txt`

<!-- procedure-contracts: 0x58bec -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x121d8 (FUN_00df21d8), 0x739be (__EH_epilog3)
- Direct callers observed (17 total): 0x65700 (FUN_00e456dc), 0x72540 (FUN_00e5251b), 0x313a89 (unnamed), 0x313af4 (unnamed), 0x3162b7 (FUN_010f625d), 0x3162c3 (FUN_010f625d), 0x3163f8 (FUN_010f63b8), 0x316404 (FUN_010f63b8)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:4, call:4, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111a14c, 0xe539f5, 0x1185e00, 0x11338f4, 0xdf21d8, 0xe539be

## Supported behavioral claims
This body a 22-instruction body over 67 retained bytes with 17 observed direct callers. Mnemonic profile: mov:11, push:4, call:4, xor:1, pop:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x121d8 (FUN_00df21d8), 0x739be (__EH_epilog3). Direct callers (sample): 0x65700 (FUN_00e456dc), 0x72540 (FUN_00e5251b), 0x313a89 (unnamed), 0x313af4 (unnamed), 0x3162b7 (FUN_010f625d), 0x3162c3 (FUN_010f625d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x58bec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00e38bec push 4
00e38bee mov eax 0x111a14c
00e38bf3 call 0xe539f5
00e38bf8 mov esi ecx
00e38bfa mov dword ptr [ebp - 0x10] esi
00e38bfd xor ebx ebx
00e38bff mov dword ptr [esi + 0x14] 0xf
00e38c06 mov dword ptr [esi + 0x10] ebx
00e38c09 mov byte ptr [esi] bl
00e38c0b mov edi 0x1185e00
00e38c10 mov dword ptr [ebp - 4] ebx
00e38c13 push edi
00e38c14 call dword ptr [0x11338f4]
00e38c1a pop ecx
00e38c1b push eax
00e38c1c push edi
00e38c1d mov ecx esi
00e38c1f call 0xdf21d8
00e38c24 mov dword ptr [esi + 0x18] ebx
00e38c27 mov eax esi
00e38c29 call 0xe539be
00e38c2e ret
```

## Acceptance
The per-RVA result in [acceptance-t307.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t307.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-307` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
