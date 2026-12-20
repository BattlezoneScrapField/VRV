# FUN_00ed43fe (0xf43fe)

- Ticket: T-605
- RVA: `0xf43fe` / VA: `0xed43fe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 126 bytes, decoded 126 bytes, 36 instructions
- Body SHA256: `edc50a7ce2c872761495ae8d7d439eab284569073b57a92e8300131f60b3a3f9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xf43fe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf43fe.txt`

<!-- procedure-contracts: 0xf43fe -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xf4e79 (FUN_00ed4d2a)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:15, mov:10, xor:3, call:3, lea:1, add:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0x1133168, 0x119156c, 0x1191974, 0x1191544, 0x110d6a8, 0xe52e4c

## Supported behavioral claims
A 36-instruction body over 126 retained bytes with 1 observed direct caller. Mnemonic profile: push:15, mov:10, xor:3, call:3, lea:1, add:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xf4e79 (FUN_00ed4d2a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf43fe; no runtime behavior is claimed.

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
00ed43fe push ebp
00ed43ff mov ebp esp
00ed4401 push ecx
00ed4402 push ecx
00ed4403 mov eax dword ptr [0x123c034]
00ed4408 xor eax ebp
00ed440a mov dword ptr [ebp - 4] eax
00ed440d push esi
00ed440e mov esi ecx
00ed4410 lea eax [ebp - 8]
00ed4413 xor ecx ecx
00ed4415 push ecx
00ed4416 push ecx
00ed4417 push eax
00ed4418 push 0x400
00ed441d push esi
00ed441e push ecx
00ed441f push 0x1300
00ed4424 call dword ptr [0x1133168]
00ed442a push dword ptr [ebp - 8]
00ed442d mov dword ptr [0xb642060] 0x119156c
00ed4437 push esi
00ed4438 push 0x1191974
00ed443d push 0xb642054
00ed4442 mov dword ptr [0xb642058] 0x1191544
00ed444c mov dword ptr [0xb64205c] 0x1ce
00ed4456 mov dword ptr [0xb642064] 1
00ed4460 mov byte ptr [0xb642069] 1
00ed4467 call 0x110d6a8
00ed446c mov ecx dword ptr [ebp - 4]
00ed446f add esp 0x10
00ed4472 xor ecx ebp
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
