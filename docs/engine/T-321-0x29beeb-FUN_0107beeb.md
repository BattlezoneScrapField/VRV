# FUN_0107beeb (0x29beeb)

- Ticket: T-321
- RVA: `0x29beeb` / VA: `0x107beeb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 156 bytes, decoded 156 bytes, 46 instructions
- Body SHA256: `796c3b79d11ae544645c068d87841bd6cfd9aed4aae3f7b4e517504840b9c403`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-321-0x29beeb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x29beeb.txt`

<!-- procedure-contracts: 0x29beeb -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x2a236d (FUN_0108236d), 0x2a23af (FUN_010823af), 0x2a24ba (FUN_010824ba), 0x2a250e (FUN_0108250e), 0x739d3 (FUN_00e539d3)
- Direct callers observed (1 total): 0x2a5343 (FUN_01084099)
- Branch census: `{"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:12, lea:8, push:7, call:7, test:3, je:2, xor:1, cmp:1, cmove:1, inc:1, jne:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x112b265, 0xe53a29, 0x11b51c8, 0x108236d, 0x107bf7d, 0x10823af, 0x107bf7d, 0x11cb9d4

## Supported behavioral claims
This body a 46-instruction body over 156 retained bytes with 1 observed direct callers. Mnemonic profile: mov:12, lea:8, push:7, call:7, test:3, je:2, xor:1, cmp:1. Branch census: {"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x2a236d (FUN_0108236d), 0x2a23af (FUN_010823af), 0x2a24ba (FUN_010824ba), 0x2a250e (FUN_0108250e), 0x739d3 (FUN_00e539d3). Direct callers (sample): 0x2a5343 (FUN_01084099). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x29beeb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
0107beeb push 0xb4
0107bef0 mov eax 0x112b265
0107bef5 call 0xe53a29
0107befa mov esi ecx
0107befc mov edi dword ptr [ebp + 8]
0107beff mov dword ptr [ebp - 0xc0] 0x11b51c8
0107bf09 lea eax [esi + 8]
0107bf0c xor ebx ebx
0107bf0e push eax
0107bf0f lea ecx [ebp - 0xc0]
0107bf15 mov dword ptr [ebp - 4] ebx
0107bf18 call 0x108236d
0107bf1d test al al
0107bf1f je 0x107bf7d
0107bf21 lea ecx [ebp - 0xc0]
0107bf27 call 0x10823af
0107bf2c test al al
0107bf2e je 0x107bf7d
0107bf30 cmp byte ptr [esi] bl
0107bf32 mov edx 0x11cb9d4
0107bf37 mov eax 0x11cb9c4
0107bf3c cmove edx eax
0107bf3f mov ecx edx
0107bf41 lea esi [ecx + 1]
0107bf44 mov al byte ptr [ecx]
0107bf46 inc ecx
0107bf47 test al al
0107bf49 jne 0x107bf44
0107bf4b sub ecx esi
0107bf4d lea eax [ecx + 1]
0107bf50 push eax
0107bf51 mov eax dword ptr [ebp - 0xc0]
```

## Acceptance
The per-RVA result in [acceptance-t321.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t321.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-321` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
