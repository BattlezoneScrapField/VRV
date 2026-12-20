# FUN_00ece75e (0xee75e)

- Ticket: T-605
- RVA: `0xee75e` / VA: `0xece75e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 441 bytes, decoded 441 bytes, 123 instructions
- Body SHA256: `f65a915b8f95bfbde02fe6843f58467179246e5c73770b45e8bce3423c818e05`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xee75e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xee75e.txt`

<!-- procedure-contracts: 0xee75e -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xee314 (FUN_00ece085)
- Branch census: `{"calls_direct": 2, "calls_indirect": 6, "jumps_conditional": 10, "jumps_direct": 8, "returns": 1}`
- Mnemonic profile: mov:28, push:27, call:8, jmp:8, movsd:8, cmp:7, lea:7, je:6, xor:5, pop:5, test:3, jne:3
- SSE/FPU mnemonics: movsd
- Stack memory operands: 17
- Image immediates referenced: 0x123c034, 0x1133660, 0xece7a6, 0x1190d60, 0xece8d2, 0xece8c3, 0xece8c3, 0xece7ef

## Supported behavioral claims
A 123-instruction body over 441 retained bytes with 1 observed direct caller. Mnemonic profile: mov:28, push:27, call:8, jmp:8, movsd:8, cmp:7, lea:7, je:6, xor:5, pop:5, test:3, jne:3. Branch census: {"calls_direct": 2, "calls_indirect": 6, "jumps_conditional": 10, "jumps_direct": 8, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xee314 (FUN_00ece085). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0xee75e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 123 instructions)
```asm
00ece75e push ebp
00ece75f mov ebp esp
00ece761 sub esp 0x30
00ece764 mov eax dword ptr [0x123c034]
00ece769 xor eax ebp
00ece76b mov dword ptr [ebp - 4] eax
00ece76e push ebx
00ece76f push esi
00ece770 mov esi dword ptr [0x1133660]
00ece776 mov ebx 0x126abac
00ece77b push edi
00ece77c push 0
00ece77e push 0
00ece780 push ebx
00ece781 push dword ptr [0x126ac08]
00ece787 mov edi ecx
00ece789 mov dword ptr [ebp - 0x30] edi
00ece78c call esi
00ece78e test eax eax
00ece790 je 0xece7a6
00ece792 mov dword ptr [0xb64205c] 0x32
00ece79c push 0x1190d60
00ece7a1 jmp 0xece8d2
00ece7a6 cmp dword ptr [0x126abac] 0x46464952
00ece7b0 jne 0xece8c3
00ece7b6 cmp dword ptr [0x126abb4] 0x45564157
00ece7c0 jne 0xece8c3
00ece7c6 push 0x10
00ece7c8 push ebx
00ece7c9 lea eax [ebp - 0x2c]
00ece7cc mov dword ptr [ebp - 0x2c] 0x20746d66
00ece7d3 push eax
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
