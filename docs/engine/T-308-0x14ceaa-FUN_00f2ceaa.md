# FUN_00f2ceaa (0x14ceaa)

- Ticket: T-308
- RVA: `0x14ceaa` / VA: `0xf2ceaa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 78 bytes, decoded 78 bytes, 37 instructions
- Body SHA256: `c14cf5c4f1914914f24fb71b561e4d5676c3411ef6b60fc0c4f8b8fcd60e50d0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0x14ceaa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14ceaa.txt`

<!-- procedure-contracts: 0x14ceaa -->

## Observed static contract
- Direct callees observed: 0x14b77e (FUN_00f2b77e)
- Direct callers observed (1 total): 0x28d07c (FUN_0106d012)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:7, je:3, xor:3, cmp:3, pop:3, test:2, inc:2, jl:2, call:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf2ceeb, 0xf2b77e, 0xf2cedc, 0xf2cef4, 0xf2cec1, 0xf2cebf, 0xf2ceed

## Supported behavioral claims
This body a 37-instruction body over 78 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, push:7, je:3, xor:3, cmp:3, pop:3, test:2, inc:2. Branch census: {"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x14b77e (FUN_00f2b77e). Direct callers (sample): 0x28d07c (FUN_0106d012). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14ceaa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00f2ceaa push ebp
00f2ceab mov ebp esp
00f2cead push ecx
00f2ceae push ebx
00f2ceaf mov ebx dword ptr [ebp + 8]
00f2ceb2 mov eax ecx
00f2ceb4 mov dword ptr [ebp - 4] eax
00f2ceb7 push esi
00f2ceb8 push edi
00f2ceb9 test ebx ebx
00f2cebb je 0xf2ceeb
00f2cebd xor esi esi
00f2cebf xor edi edi
00f2cec1 push edi
00f2cec2 push esi
00f2cec3 mov ecx eax
00f2cec5 call 0xf2b77e
00f2ceca test eax eax
00f2cecc je 0xf2cedc
00f2cece mov eax dword ptr [eax + 0x61c]
00f2ced4 cmp eax dword ptr [ebx + 0x61c]
00f2ceda je 0xf2cef4
00f2cedc mov eax dword ptr [ebp - 4]
00f2cedf inc edi
00f2cee0 cmp edi 0xa
00f2cee3 jl 0xf2cec1
00f2cee5 inc esi
00f2cee6 cmp esi 0xa
00f2cee9 jl 0xf2cebf
00f2ceeb xor al al
00f2ceed pop edi
00f2ceee pop esi
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
