# GetCameraPosition (0xda719)

- Ticket: T-605
- RVA: `0xda719` / VA: `0xeba719`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 19 instructions
- Body SHA256: `d269ed058ae7d1a25bf988366ae10617e6b5f549503f5a8950335013f8d84943`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda719.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda719.txt`

<!-- procedure-contracts: 0xda719 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0xaf0f9 (FUN_00e8f0ba), 0xaf72f (FUN_00e8f338), 0xaf8df (FUN_00e8f338), 0xb0f8d (FUN_00e90e04), 0xb102e (FUN_00e90e04)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:16, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: none

## Supported behavioral claims
A 19-instruction body over 60 retained bytes with 5 observed direct callers. Mnemonic profile: mov:16, push:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xaf0f9 (FUN_00e8f0ba), 0xaf72f (FUN_00e8f338), 0xaf8df (FUN_00e8f338), 0xb0f8d (FUN_00e90e04), 0xb102e (FUN_00e90e04). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xda719; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00eba719 push ebp
00eba71a mov ebp esp
00eba71c mov edx dword ptr [0x13dc298]
00eba722 mov ecx dword ptr [ebp + 8]
00eba725 mov eax dword ptr [edx + 0x80]
00eba72b mov dword ptr [ecx] eax
00eba72d mov eax dword ptr [edx + 0x84]
00eba733 mov dword ptr [ecx + 4] eax
00eba736 mov eax dword ptr [edx + 0x88]
00eba73c mov dword ptr [ecx + 8] eax
00eba73f mov ecx dword ptr [ebp + 0xc]
00eba742 mov eax dword ptr [edx + 0x70]
00eba745 mov dword ptr [ecx] eax
00eba747 mov eax dword ptr [edx + 0x74]
00eba74a mov dword ptr [ecx + 4] eax
00eba74d mov eax dword ptr [edx + 0x78]
00eba750 mov dword ptr [ecx + 8] eax
00eba753 pop ebp
00eba754 ret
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
