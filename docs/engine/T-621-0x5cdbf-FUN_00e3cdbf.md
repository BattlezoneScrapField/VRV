# FUN_00e3cdbf (0x5cdbf)

- Ticket: T-621
- RVA: `0x5cdbf` / VA: `0xe3cdbf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 269 bytes, decoded 269 bytes, 91 instructions
- Body SHA256: `b42b49c5c3c784efe8be9e81886c4e9eed8637ddc95ec4cecabc92bae37e87f7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-621-0x5cdbf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5cdbf.txt`

<!-- procedure-contracts: 0x5cdbf -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x5d02a (FUN_00e3cecc)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 11, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:33, push:10, cmp:7, add:5, test:4, je:4, pop:4, jne:3, movzx:2, sub:2, lea:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 17
- Image immediates referenced: 0xe3ce04, 0xe3cec0, 0xe3cec0, 0xe3ce49, 0xe3cec7, 0xe3ce49, 0xe3ce2a, 0xe3cec7

## Supported behavioral claims
A 91-instruction body over 269 retained bytes with 1 observed direct caller. Mnemonic profile: mov:33, push:10, cmp:7, add:5, test:4, je:4, pop:4, jne:3, movzx:2, sub:2, lea:2, jmp:2. Branch census: {"calls_indirect": 2, "jumps_conditional": 11, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x5d02a (FUN_00e3cecc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5cdbf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 91 instructions)
```asm
00e3cdbf push ebp
00e3cdc0 mov ebp esp
00e3cdc2 push ecx
00e3cdc3 push ecx
00e3cdc4 mov eax dword ptr [ebp + 0xc]
00e3cdc7 mov dword ptr [ebp - 4] edx
00e3cdca cdq
00e3cdcb idiv dword ptr [0xb6e1f48]
00e3cdd1 push ebx
00e3cdd2 mov bx word ptr [ebp - 4]
00e3cdd6 push esi
00e3cdd7 mov esi ecx
00e3cdd9 mov ecx eax
00e3cddb mov dword ptr [ebp - 8] ecx
00e3cdde push edi
00e3cddf mov edi 0x7fff
00e3cde4 add bx word ptr [esi + 0xe]
00e3cde8 mov word ptr [ebp - 4] bx
00e3cdec mov eax dword ptr [ebp - 4]
00e3cdef add ecx eax
00e3cdf1 movzx edx cx
00e3cdf4 mov cx word ptr [esi + 0xc]
00e3cdf8 sub cx dx
00e3cdfb cmp cx di
00e3cdfe jbe 0xe3ce04
00e3ce00 mov word ptr [esi + 0xc] dx
00e3ce04 cmp dword ptr [ebp + 0x10] 0
00e3ce08 jne 0xe3cec0
00e3ce0e cmp dword ptr [0xb6e1f38] 0
00e3ce15 jne 0xe3cec0
00e3ce1b lea edi [esi + 0x18]
00e3ce1e mov ecx dword ptr [edi + 4]
```

## Acceptance
The per-RVA result in [acceptance-t621.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t621.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-621` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
