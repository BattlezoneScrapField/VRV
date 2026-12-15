# FUN_00f0b5ec (0x12b5ec)

- Ticket: T-327
- RVA: `0x12b5ec` / VA: `0xf0b5ec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 387 bytes, decoded 387 bytes, 104 instructions
- Body SHA256: `4920a4c3423ab4289fcfe1719a842c908c6818fddaba201fb58d5faeab59ea2a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x12b5ec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12b5ec.txt`

<!-- procedure-contracts: 0x12b5ec -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x173220 (FUN_00f53220), 0x11409 (FUN_00df1409), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x12c29a (FUN_00f0c29a), 0x190e4 (FUN_00df90e4), 0x1f3296 (FUN_00fd3296)
- Direct callers observed (1 total): 0x12bcd9 (unnamed)
- Branch census: `{"calls_direct": 10, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:38, push:12, call:10, lea:6, stosd:6, xor:5, cmp:5, pop:3, test:3, jne:3, add:2, je:2
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x11204b1, 0xe539f5, 0xf53220, 0x11998bc, 0xdf1409, 0xf0b685, 0x1199780, 0x1185e58

## Supported behavioral claims
This body a 104-instruction body over 387 retained bytes with 1 observed direct callers. Mnemonic profile: mov:38, push:12, call:10, lea:6, stosd:6, xor:5, cmp:5, pop:3. Branch census: {"calls_direct": 10, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x173220 (FUN_00f53220), 0x11409 (FUN_00df1409), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x12c29a (FUN_00f0c29a). Direct callers (sample): 0x12bcd9 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x12b5ec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 104 instructions)
```asm
00f0b5ec push 4
00f0b5ee mov eax 0x11204b1
00f0b5f3 call 0xe539f5
00f0b5f8 mov esi ecx
00f0b5fa mov dword ptr [ebp - 0x10] esi
00f0b5fd push dword ptr [ebp + 8]
00f0b600 call 0xf53220
00f0b605 xor ebx ebx
00f0b607 lea ecx [esi + 0x860]
00f0b60d mov dword ptr [ebp - 4] ebx
00f0b610 mov dword ptr [esi] 0x11998bc
00f0b616 call 0xdf1409
00f0b61b mov byte ptr [ebp - 4] 1
00f0b61f mov ecx 0x8b0
00f0b624 mov eax dword ptr [0x12a23b0]
00f0b629 cmp eax ecx
00f0b62b jae 0xf0b685
00f0b62d push eax
00f0b62e mov edi 0x1199780
00f0b633 mov dword ptr [0xb642060] 0x1185e58
00f0b63d mov dword ptr [0xb642058] edi
00f0b643 mov dword ptr [0xb64205c] 0x23
00f0b64d mov dword ptr [0xb642064] 1
00f0b657 mov byte ptr [0xb642069] 1
00f0b65e mov eax dword ptr [esi + 0x478]
00f0b664 push ecx
00f0b665 add eax 0x28
00f0b668 push eax
00f0b669 push 0x11879b4
00f0b66e push 0xb642054
00f0b673 call 0x110d6a8
00f0b678 add esp 0x14
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
