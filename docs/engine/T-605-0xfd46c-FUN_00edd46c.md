# FUN_00edd46c (0xfd46c)

- Ticket: T-605
- RVA: `0xfd46c` / VA: `0xedd46c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 18 instructions
- Body SHA256: `d613970a3d8d2dbf963234e52bb77212501617a9c05a639b233a73379b5f00a2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xfd46c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfd46c.txt`

<!-- procedure-contracts: 0xfd46c -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:4, cmp:1, jb:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1190d44, 0x1193440, 0xedd4a9, 0x119346c, 0x110d6a8

## Supported behavioral claims
A 18-instruction body over 82 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:4, cmp:1, jb:1, call:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfd46c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00edd46c push ebp
00edd46d mov ebp esp
00edd46f mov eax dword ptr [ebp + 8]
00edd472 mov dword ptr [0xb642060] 0x1190d44
00edd47c mov dword ptr [0xb642058] 0x1193440
00edd486 mov dword ptr [0xb64205c] 0x1c
00edd490 mov dword ptr [0xb642064] 3
00edd49a mov byte ptr [0xb642069] 1
00edd4a1 cmp dword ptr [eax + 0x14] 0x10
00edd4a5 jb 0xedd4a9
00edd4a7 mov eax dword ptr [eax]
00edd4a9 push eax
00edd4aa push 0x119346c
00edd4af push 0xb642054
00edd4b4 call 0x110d6a8
00edd4b9 add esp 0xc
00edd4bc pop ebp
00edd4bd ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
