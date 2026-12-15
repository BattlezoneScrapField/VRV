# FUN_00fcfda3 (0x1efda3)

- Ticket: T-309
- RVA: `0x1efda3` / VA: `0xfcfda3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 543 bytes, decoded 543 bytes, 165 instructions
- Body SHA256: `d2ea9e9a41fb7212ee32040f170d61f832853f5d82e3c08a8c06b6dc3ac72b15`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1efda3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1efda3.txt`

<!-- procedure-contracts: 0x1efda3 -->

## Observed static contract
- Direct callees observed: 0x2b83c0 (FUN_010983c0), 0x18ebf (FUN_00df8ebf), 0x336d50 (FUN_01116d50), 0x1ee6f1 (FUN_00fce6f1), 0x2debe0 (FUN_010bebe0), 0x2b8c10 (FUN_01098c10), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x1f0277 (FUN_00fd013f), 0x217a25 (FUN_00ff7a0b)
- Branch census: `{"calls_direct": 7, "calls_indirect": 9, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:54, push:36, call:16, lea:11, cmp:7, xor:6, je:5, pop:5, test:3, add:3, and:2, or:2
- SSE/FPU mnemonics: movss, ucomiss
- Stack memory operands: 13
- Image immediates referenced: 0x123c034, 0x1185e00, 0xfcfdf3, 0xfcfdf3, 0x10983c0, 0xfcfea1, 0x1185e00, 0x1185e00

## Supported behavioral claims
This body a 165-instruction body over 543 retained bytes with 2 observed direct callers. Mnemonic profile: mov:54, push:36, call:16, lea:11, cmp:7, xor:6, je:5, pop:5. Branch census: {"calls_direct": 7, "calls_indirect": 9, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2b83c0 (FUN_010983c0), 0x18ebf (FUN_00df8ebf), 0x336d50 (FUN_01116d50), 0x1ee6f1 (FUN_00fce6f1), 0x2debe0 (FUN_010bebe0), 0x2b8c10 (FUN_01098c10). Direct callers (sample): 0x1f0277 (FUN_00fd013f), 0x217a25 (FUN_00ff7a0b). SSE/FPU mnemonics: movss, ucomiss. These are static observations from the retained linear decode of 0x1efda3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 165 instructions)
```asm
00fcfda3 push ebp
00fcfda4 mov ebp esp
00fcfda6 sub esp 0x40
00fcfda9 mov eax dword ptr [0x123c034]
00fcfdae xor eax ebp
00fcfdb0 mov dword ptr [ebp - 4] eax
00fcfdb3 push ebx
00fcfdb4 push esi
00fcfdb5 mov esi dword ptr [ebp + 8]
00fcfdb8 mov ebx 0x1185e00
00fcfdbd push edi
00fcfdbe mov edi ecx
00fcfdc0 mov dword ptr [ebp - 0x10] esi
00fcfdc3 mov byte ptr [ebp - 5] 0
00fcfdc7 cmp dword ptr [esi + 4] 0x479
00fcfdce jl 0xfcfdf3
00fcfdd0 mov eax dword ptr [esi]
00fcfdd2 lea ecx [ebp - 5]
00fcfdd5 push ebx
00fcfdd6 push 1
00fcfdd8 push ecx
00fcfdd9 mov ecx esi
00fcfddb call dword ptr [eax + 0xa4]
00fcfde1 cmp byte ptr [ebp - 5] 0
00fcfde5 je 0xfcfdf3
00fcfde7 mov ecx edi
00fcfde9 call 0x10983c0
00fcfdee jmp 0xfcfea1
00fcfdf3 mov edx dword ptr [esi]
00fcfdf5 lea eax [edi + 0x254]
00fcfdfb push ebx
00fcfdfc push 4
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
