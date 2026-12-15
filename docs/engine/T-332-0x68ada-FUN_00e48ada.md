# FUN_00e48ada (0x68ada)

- Ticket: T-332
- RVA: `0x68ada` / VA: `0xe48ada`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 99 bytes, decoded 99 bytes, 48 instructions
- Body SHA256: `940bb5c56287eed96f38f28fbfdec4a045367cb7fec5d6e06b9b82765426823f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x68ada.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x68ada.txt`

<!-- procedure-contracts: 0x68ada -->

## Observed static contract
- Direct callees observed: 0x68a6a (FUN_00e48a6a), 0xb26e (FUN_00deb26e)
- Direct callers observed (2 total): 0x68917 (FUN_00e4887b), 0x68b74 (FUN_00e48b3d)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:13, push:9, pop:7, add:3, imul:3, je:2, cmp:2, call:2, test:1, jne:1, sub:1, cdq:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe48b20, 0xe48b08, 0xe48a6a, 0xe48af6, 0xdeb26e

## Supported behavioral claims
This body a 48-instruction body over 99 retained bytes with 2 observed direct callers. Mnemonic profile: mov:13, push:9, pop:7, add:3, imul:3, je:2, cmp:2, call:2. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x68a6a (FUN_00e48a6a), 0xb26e (FUN_00deb26e). Direct callers (sample): 0x68917 (FUN_00e4887b), 0x68b74 (FUN_00e48b3d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x68ada; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 48 instructions)
```asm
00e48ada push ebp
00e48adb mov ebp esp
00e48add push ecx
00e48ade push esi
00e48adf push edi
00e48ae0 mov edi ecx
00e48ae2 mov dword ptr [ebp - 4] edi
00e48ae5 mov esi dword ptr [edi]
00e48ae7 test esi esi
00e48ae9 je 0xe48b20
00e48aeb push ebx
00e48aec mov ebx dword ptr [edi + 4]
00e48aef cmp esi ebx
00e48af1 je 0xe48b08
00e48af3 push 0x64
00e48af5 pop edi
00e48af6 mov ecx esi
00e48af8 call 0xe48a6a
00e48afd add esi edi
00e48aff cmp esi ebx
00e48b01 jne 0xe48af6
00e48b03 mov edi dword ptr [ebp - 4]
00e48b06 mov esi dword ptr [edi]
00e48b08 mov eax dword ptr [edi + 8]
00e48b0b sub eax esi
00e48b0d push 0x64
00e48b0f pop ecx
00e48b10 cdq
00e48b11 idiv ecx
00e48b13 imul eax eax 0x64
00e48b16 push eax
00e48b17 push esi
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
