# FUN_00dfbc5c (0x1bc5c)

- Ticket: T-600
- RVA: `0x1bc5c` / VA: `0xdfbc5c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1176 bytes, decoded 1176 bytes, 273 instructions
- Body SHA256: `cc1b098fe7b0062125d301f5775e67a778e38d2e906f744b8d7e1f164fd2fee5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-600-0x1bc5c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bc5c.txt`

<!-- procedure-contracts: 0x1bc5c -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x21b01c (FUN_00ffb01c), 0x1c5f3 (FUN_00dfc5f3), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x336260 (FUN_01116260), 0x3362d0 (FUN_011162d0), 0x336aa0 (FUN_01116aa0)
- Direct callers observed (1 total): 0x149d78 (FUN_00f29c9d)
- Branch census: `{"calls_direct": 14, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:100, push:38, movss:24, lea:15, call:14, and:13, movups:8, add:7, pop:6, xor:5, test:4, inc:4
- SSE/FPU mnemonics: addss, cvtdq2ps, divss, movss, mulss
- Stack memory operands: 46
- Image immediates referenced: 0x111968d, 0xe54530, 0x123c034, 0xffb01c, 0x119dd0c, 0xdfc5f3, 0xdfbd2b, 0xdfc0a8

## Supported behavioral claims
A 273-instruction body over 1176 retained bytes with 1 observed direct caller. Mnemonic profile: mov:100, push:38, movss:24, lea:15, call:14, and:13, movups:8, add:7, pop:6, xor:5, test:4, inc:4. Branch census: {"calls_direct": 14, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x21b01c (FUN_00ffb01c), 0x1c5f3 (FUN_00dfc5f3), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x336260 (FUN_01116260). Direct callers (sample): 0x149d78 (FUN_00f29c9d). SSE/FPU mnemonics: addss, cvtdq2ps, divss, movss, mulss. These are static observations from the retained linear decode of 0x1bc5c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 273 instructions)
```asm
00dfbc5c push ebx
00dfbc5d mov ebx esp
00dfbc5f push ecx
00dfbc60 push ecx
00dfbc61 and esp 0xfffffff0
00dfbc64 add esp 4
00dfbc67 push ebp
00dfbc68 mov ebp dword ptr [ebx + 4]
00dfbc6b mov dword ptr [esp + 4] ebp
00dfbc6f mov ebp esp
00dfbc71 push -1
00dfbc73 push 0x111968d
00dfbc78 mov eax dword ptr fs:[0]
00dfbc7e push eax
00dfbc7f push ebx
00dfbc80 mov eax 0x2cc8
00dfbc85 call 0xe54530
00dfbc8a mov eax dword ptr [0x123c034]
00dfbc8f xor eax ebp
00dfbc91 mov dword ptr [ebp - 0x14] eax
00dfbc94 push esi
00dfbc95 push edi
00dfbc96 push eax
00dfbc97 lea eax [ebp - 0xc]
00dfbc9a mov dword ptr fs:[0] eax
00dfbca0 mov edi ecx
00dfbca2 mov dword ptr [ebp - 0x2cd4] edi
00dfbca8 mov dword ptr [ebp - 0x2ccc] edi
00dfbcae mov eax dword ptr [ebx + 8]
00dfbcb1 mov dword ptr [ebp - 0x2cc8] edi
00dfbcb7 push eax
00dfbcb8 mov dword ptr [ebp - 0x2cc4] eax
```

## Acceptance
The per-RVA result in [acceptance-t600.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t600.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-600` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
