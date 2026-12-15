# FUN_00e8d8dd (0xad8dd)

- Ticket: T-338
- RVA: `0xad8dd` / VA: `0xe8d8dd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 173 bytes, decoded 173 bytes, 65 instructions
- Body SHA256: `17e932c6aa4789574e8694f7ddcd4e30b3c72d53e9a87a4b6bb98e22697f55ae`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xad8dd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xad8dd.txt`

<!-- procedure-contracts: 0xad8dd -->

## Observed static contract
- Direct callees observed: 0xe72a7 (FUN_00ec72a7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:30, push:17, call:5, lea:5, pop:4, cmp:1, jge:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec72a7, 0xe8d93e, 0xe8d983, 0x1185e00, 0x1185e00, 0x1185e00

## Supported behavioral claims
This body a 65-instruction body over 173 retained bytes with 0 observed direct callers. Mnemonic profile: mov:30, push:17, call:5, lea:5, pop:4, cmp:1, jge:1, jmp:1. Branch census: {"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xe72a7 (FUN_00ec72a7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xad8dd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00e8d8dd push ebp
00e8d8de mov ebp esp
00e8d8e0 push ebx
00e8d8e1 push esi
00e8d8e2 push edi
00e8d8e3 mov edi dword ptr [ebp + 8]
00e8d8e6 mov esi ecx
00e8d8e8 push edi
00e8d8e9 call 0xec72a7
00e8d8ee cmp dword ptr [edi + 4] 0x45e
00e8d8f5 lea ecx [esi + 0x158]
00e8d8fb lea ebx [esi + 0x164]
00e8d901 lea edx [esi + 0x170]
00e8d907 jge 0xe8d93e
00e8d909 mov eax dword ptr [esi + 0x1c]
00e8d90c mov dword ptr [ecx] eax
00e8d90e mov eax dword ptr [esi + 0x20]
00e8d911 mov dword ptr [ecx + 4] eax
00e8d914 mov eax dword ptr [esi + 0x24]
00e8d917 mov dword ptr [ecx + 8] eax
00e8d91a mov eax dword ptr [esi + 0x1c]
00e8d91d mov dword ptr [ebx] eax
00e8d91f mov eax dword ptr [esi + 0x20]
00e8d922 mov dword ptr [ebx + 4] eax
00e8d925 mov eax dword ptr [esi + 0x24]
00e8d928 mov dword ptr [ebx + 8] eax
00e8d92b mov eax dword ptr [esi + 0x1c]
00e8d92e mov dword ptr [edx] eax
00e8d930 mov eax dword ptr [esi + 0x20]
00e8d933 mov dword ptr [edx + 4] eax
00e8d936 mov eax dword ptr [esi + 0x24]
00e8d939 mov dword ptr [edx + 8] eax
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
