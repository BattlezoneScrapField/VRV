# FUN_00fb6f3d (0x1d6f3d)

- Ticket: T-269
- RVA: `0x1d6f3d` / VA: `0xfb6f3d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 307 bytes, decoded 307 bytes, 120 instructions
- Body SHA256: `188f5115ec12719ae783c84052bb388692cb7ef66ba0f34548c3de1d7e5a63b9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-269-0x1d6f3d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d6f3d.txt`

<!-- procedure-contracts: 0x1d6f3d -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x7458d (memset)
- Direct callers observed (1 total): 0x1d98e1 (FUN_00fb93d7)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 11, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:37, push:12, cmp:8, test:6, lea:5, pop:5, jmp:5, xor:4, jne:4, add:4, je:4, sub:3
- SSE/FPU mnemonics: none
- Stack memory operands: 24
- Image immediates referenced: 0xfb7069, 0xfb7005, 0xfb6fc5, 0xfb704d, 0xe5458d, 0xfb703e, 0xfb6fd8, 0xfb6fea

## Supported behavioral claims
This body a 120-instruction body over 307 retained bytes with 1 observed direct callers. Mnemonic profile: mov:37, push:12, cmp:8, test:6, lea:5, pop:5, jmp:5, xor:4. Branch census: {"calls_direct": 2, "jumps_conditional": 11, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x7458d (memset). Direct callers (sample): 0x1d98e1 (FUN_00fb93d7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d6f3d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 120 instructions)
```asm
00fb6f3d push ebp
00fb6f3e mov ebp esp
00fb6f40 sub esp 0x18
00fb6f43 push ebx
00fb6f44 mov eax ecx
00fb6f46 mov dword ptr [ebp - 0xc] edx
00fb6f49 push esi
00fb6f4a mov ch 1
00fb6f4c mov dword ptr [ebp - 8] eax
00fb6f4f xor esi esi
00fb6f51 mov byte ptr [ebp - 1] ch
00fb6f54 push edi
00fb6f55 xor edx edx
00fb6f57 mov cl byte ptr [esi + eax]
00fb6f5a mov al cl
00fb6f5c mov byte ptr [ebp - 2] ch
00fb6f5f shr al 4
00fb6f62 test ch ch
00fb6f64 movzx ebx al
00fb6f67 movzx eax cl
00fb6f6a mov cl byte ptr [ebp - 1]
00fb6f6d cmove ebx eax
00fb6f70 test cl cl
00fb6f72 mov dword ptr [ebp - 0x14] ebx
00fb6f75 lea eax [esi + 1]
00fb6f78 movzx ebx bl
00fb6f7b cmove esi eax
00fb6f7e and ebx 7
00fb6f81 xor cl 1
00fb6f84 mov edi esi
00fb6f86 mov byte ptr [ebp - 1] cl
00fb6f89 lea eax [ebx + edx]
```

## Acceptance
The per-RVA result in [acceptance-t269.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t269.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-269` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
