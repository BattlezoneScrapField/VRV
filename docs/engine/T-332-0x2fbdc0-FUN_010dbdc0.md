# FUN_010dbdc0 (0x2fbdc0)

- Ticket: T-332
- RVA: `0x2fbdc0` / VA: `0x10dbdc0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 33 instructions
- Body SHA256: `059854bd7ff809aff93364164b930fa5c4fc2e3648eb48f7fbf682659be656a4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x2fbdc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fbdc0.txt`

<!-- procedure-contracts: 0x2fbdc0 -->

## Observed static contract
- Direct callees observed: 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:12, mov:10, call:4, lea:3, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe7ca7f, 0xe7ca7f, 0xe7ca7f, 0xe7ca7f

## Supported behavioral claims
This body a 33-instruction body over 75 retained bytes with 0 observed direct callers. Mnemonic profile: push:12, mov:10, call:4, lea:3, pop:3, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fbdc0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
010dbdc0 push ebp
010dbdc1 mov ebp esp
010dbdc3 push ecx
010dbdc4 push esi
010dbdc5 push edi
010dbdc6 mov edi ecx
010dbdc8 mov esi edx
010dbdca push 4
010dbdcc push esi
010dbdcd mov ecx dword ptr [edi + 0xc]
010dbdd0 call 0xe7ca7f
010dbdd5 mov eax dword ptr [esi + 4]
010dbdd8 mov ecx dword ptr [edi + 0xc]
010dbddb mov dword ptr [ebp - 4] eax
010dbdde lea eax [ebp - 4]
010dbde1 push 4
010dbde3 push eax
010dbde4 call 0xe7ca7f
010dbde9 mov ecx dword ptr [edi + 0xc]
010dbdec lea eax [esi + 8]
010dbdef push 4
010dbdf1 push eax
010dbdf2 call 0xe7ca7f
010dbdf7 mov ecx dword ptr [edi + 0xc]
010dbdfa lea eax [esi + 0xc]
010dbdfd push 4
010dbdff push eax
010dbe00 call 0xe7ca7f
010dbe05 pop edi
010dbe06 pop esi
010dbe07 mov esp ebp
010dbe09 pop ebp
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
