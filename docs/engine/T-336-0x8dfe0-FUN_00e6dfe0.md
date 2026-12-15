# FUN_00e6dfe0 (0x8dfe0)

- Ticket: T-336
- RVA: `0x8dfe0` / VA: `0xe6dfe0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 36 instructions
- Body SHA256: `70501ab06e10eaab3b6fbc2af08da859ab31bb8e669f9b3b8d1cb73846e5eb18`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x8dfe0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x8dfe0.txt`

<!-- procedure-contracts: 0x8dfe0 -->

## Observed static contract
- Direct callees observed: 0x8e680 (FUN_00e6e680), 0x7457b (memmove), 0x8de60 (FUN_00e6de60)
- Direct callers observed (1 total): 0x8e77e (FUN_00e6e750)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: push:11, mov:11, call:3, pop:3, sub:2, add:2, imul:1, sar:1, shr:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe6e680, 0xe5457b, 0xe6de60

## Supported behavioral claims
This body a 36-instruction body over 83 retained bytes with 1 observed direct callers. Mnemonic profile: push:11, mov:11, call:3, pop:3, sub:2, add:2, imul:1, sar:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x8e680 (FUN_00e6e680), 0x7457b (memmove), 0x8de60 (FUN_00e6de60). Direct callers (sample): 0x8e77e (FUN_00e6e750). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x8dfe0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00e6dfe0 push ebp
00e6dfe1 mov ebp esp
00e6dfe3 push ecx
00e6dfe4 mov edx dword ptr [ecx + 4]
00e6dfe7 mov eax 0x2aaaaaab
00e6dfec sub edx dword ptr [ecx]
00e6dfee imul edx
00e6dff0 push ebx
00e6dff1 sar edx 2
00e6dff4 push esi
00e6dff5 push dword ptr [ebp + 8]
00e6dff8 mov ebx edx
00e6dffa mov dword ptr [ebp - 4] ecx
00e6dffd shr ebx 0x1f
00e6e000 add ebx edx
00e6e002 call 0xe6e680
00e6e007 mov esi eax
00e6e009 mov eax dword ptr [ebp - 4]
00e6e00c mov edx dword ptr [eax]
00e6e00e mov ecx dword ptr [eax + 4]
00e6e011 sub ecx edx
00e6e013 push ecx
00e6e014 push edx
00e6e015 push esi
00e6e016 call 0xe5457b
00e6e01b mov ecx dword ptr [ebp - 4]
00e6e01e add esp 0xc
00e6e021 push dword ptr [ebp + 8]
00e6e024 push ebx
00e6e025 push esi
00e6e026 call 0xe6de60
00e6e02b pop esi
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
