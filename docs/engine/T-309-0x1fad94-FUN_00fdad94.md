# FUN_00fdad94 (0x1fad94)

- Ticket: T-309
- RVA: `0x1fad94` / VA: `0xfdad94`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 429 bytes, decoded 429 bytes, 112 instructions
- Body SHA256: `1a5b5b42214593188bff2925067c8770a88311e667c777b3d79f855df8b28529`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1fad94.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fad94.txt`

<!-- procedure-contracts: 0x1fad94 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x7458d (memset), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (1 total): 0x1fad7c (unnamed)
- Branch census: `{"calls_direct": 15, "returns": 1}`
- Mnemonic profile: push:31, mov:29, call:15, movss:12, pop:12, lea:9, add:2, and:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 13
- Image immediates referenced: 0x1125968, 0xe539f5, 0xfe4d32, 0x11b844c, 0xe5458d, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5

## Supported behavioral claims
This body a 112-instruction body over 429 retained bytes with 1 observed direct callers. Mnemonic profile: push:31, mov:29, call:15, movss:12, pop:12, lea:9, add:2, and:1. Branch census: {"calls_direct": 15, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x7458d (memset), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5). Direct callers (sample): 0x1fad7c (unnamed). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x1fad94; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 112 instructions)
```asm
00fdad94 push 4
00fdad96 mov eax 0x1125968
00fdad9b call 0xe539f5
00fdada0 mov edi ecx
00fdada2 mov dword ptr [ebp - 0x10] edi
00fdada5 push dword ptr [ebp + 0xc]
00fdada8 mov ebx dword ptr [ebp + 8]
00fdadab push ebx
00fdadac call 0xfe4d32
00fdadb1 and dword ptr [ebp - 4] 0
00fdadb5 lea esi [edi + 0x730]
00fdadbb push 0xa0
00fdadc0 push 0
00fdadc2 push esi
00fdadc3 mov dword ptr [edi] 0x11b844c
00fdadc9 call 0xe5458d
00fdadce movss xmm0 dword ptr [ebx + 0x734]
00fdadd6 lea eax [edi + 0x734]
00fdaddc pop ecx
00fdaddd pop ecx
00fdadde mov ecx dword ptr [edi + 0xac]
00fdade4 mov edx 0x270ddf95
00fdade9 movss dword ptr [esp] xmm0
00fdadee push eax
00fdadef push 0xf78bbb57
00fdadf4 call 0xf4b0a5
00fdadf9 movss xmm0 dword ptr [ebx + 0x730]
00fdae01 pop ecx
00fdae02 pop ecx
00fdae03 mov ecx dword ptr [edi + 0xac]
00fdae09 movss dword ptr [esp] xmm0
00fdae0e push esi
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
