# FUN_00f45bfc (0x165bfc)

- Ticket: T-655
- RVA: `0x165bfc` / VA: `0xf45bfc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 485 bytes, decoded 485 bytes, 158 instructions
- Body SHA256: `121434926c007b99ce2d775612eeb2b7d7f57a3c052b898a881ec59785ddc354`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-655-0x165bfc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x165bfc.txt`

<!-- procedure-contracts: 0x165bfc -->

## Observed static contract
- Direct callees observed: 0x147a5c (FUN_00f27a5c)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 19, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:64, mov:49, call:20, lea:12, add:5, pop:4, cmp:1, je:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0xf45dd3, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00, 0x1185e00

## Supported behavioral claims
A 158-instruction body over 485 retained bytes with 0 observed direct callers. Mnemonic profile: push:64, mov:49, call:20, lea:12, add:5, pop:4, cmp:1, je:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 19, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x147a5c (FUN_00f27a5c). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x165bfc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 158 instructions)
```asm
00f45bfc push ebp
00f45bfd mov ebp esp
00f45bff push ecx
00f45c00 push ebx
00f45c01 mov ebx dword ptr [ebp + 8]
00f45c04 push esi
00f45c05 mov esi ecx
00f45c07 mov dword ptr [ebp - 4] esi
00f45c0a cmp dword ptr [ebx + 8] 0
00f45c0e je 0xf45dd3
00f45c14 mov edx dword ptr [ebx]
00f45c16 lea eax [esi + 0x850]
00f45c1c push edi
00f45c1d mov edi 0x1185e00
00f45c22 mov ecx ebx
00f45c24 push edi
00f45c25 push 4
00f45c27 push eax
00f45c28 call dword ptr [edx + 0x88]
00f45c2e mov edx dword ptr [ebx]
00f45c30 lea eax [esi + 0x854]
00f45c36 push edi
00f45c37 push 4
00f45c39 push eax
00f45c3a mov ecx ebx
00f45c3c call dword ptr [edx + 0x88]
00f45c42 mov eax dword ptr [ebx]
00f45c44 lea edi [esi + 0x858]
00f45c4a push 0x1185e00
00f45c4f push 4
00f45c51 push edi
00f45c52 mov ecx ebx
```

## Acceptance
The per-RVA result in [acceptance-t655.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t655.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-655` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
