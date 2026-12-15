# FUN_0107fccb (0x29fccb)

- Ticket: T-336
- RVA: `0x29fccb` / VA: `0x107fccb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 96 bytes, decoded 96 bytes, 39 instructions
- Body SHA256: `c20cf7009eb2334feb87eac610eecc16423b7aeb95c5d787a0035a685da946e7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x29fccb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x29fccb.txt`

<!-- procedure-contracts: 0x29fccb -->

## Observed static contract
- Direct callees observed: 0x2a0741 (FUN_01080741), 0x74575 (memcpy), 0x2a0741 (FUN_01080741), 0x74575 (memcpy)
- Direct callers observed (10 total): 0x29f701 (FUN_0107f596), 0x29f77a (FUN_0107f596), 0x29f7d9 (FUN_0107f786), 0x29f81a (FUN_0107f786), 0x29f850 (FUN_0107f786), 0x29f875 (FUN_0107f786), 0x29f89a (FUN_0107f786), 0x29f8bd (FUN_0107f786)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:11, mov:10, lea:6, call:4, pop:3, shl:2, add:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1080741, 0xe54575, 0x1080741, 0xe54575

## Supported behavioral claims
This body a 39-instruction body over 96 retained bytes with 10 observed direct callers. Mnemonic profile: push:11, mov:10, lea:6, call:4, pop:3, shl:2, add:2, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x2a0741 (FUN_01080741), 0x74575 (memcpy), 0x2a0741 (FUN_01080741), 0x74575 (memcpy). Direct callers (sample): 0x29f701 (FUN_0107f596), 0x29f77a (FUN_0107f596), 0x29f7d9 (FUN_0107f786), 0x29f81a (FUN_0107f786), 0x29f850 (FUN_0107f786), 0x29f875 (FUN_0107f786). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x29fccb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
0107fccb push ebx
0107fccc mov ebx dword ptr [esp + 0xc]
0107fcd0 push esi
0107fcd1 mov esi dword ptr [esp + 0xc]
0107fcd5 mov edx esi
0107fcd7 push edi
0107fcd8 push ebx
0107fcd9 mov edi ecx
0107fcdb call 0x1080741
0107fce0 mov edx dword ptr [edi + 0x18]
0107fce3 mov eax dword ptr [edi + 4]
0107fce6 shl eax 2
0107fce9 push eax
0107fcea lea eax [esi + edx*4]
0107fced push eax
0107fcee lea eax [ebx + edx*4]
0107fcf1 push eax
0107fcf2 call 0xe54575
0107fcf7 mov ecx dword ptr [edi + 0x1c]
0107fcfa add esp 0xc
0107fcfd lea eax [ebx + ecx*4]
0107fd00 lea edx [esi + ecx*4]
0107fd03 mov ecx edi
0107fd05 push eax
0107fd06 call 0x1080741
0107fd0b mov ecx dword ptr [edi + 0x20]
0107fd0e mov eax dword ptr [edi + 4]
0107fd11 shl eax 2
0107fd14 push eax
0107fd15 lea eax [esi + ecx*4]
0107fd18 push eax
0107fd19 lea eax [ebx + ecx*4]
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
