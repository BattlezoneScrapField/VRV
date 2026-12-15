# FUN_00fcf5f2 (0x1ef5f2)

- Ticket: T-336
- RVA: `0x1ef5f2` / VA: `0xfcf5f2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 23 instructions
- Body SHA256: `003e7de908f1e22e49a4db048f7de3fbd9d1e8e6ee8f17e6980c707fa665a5ae`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1ef5f2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ef5f2.txt`

<!-- procedure-contracts: 0x1ef5f2 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (10 total): 0x151fd2 (FUN_00f31e54), 0x191ed9 (FUN_00f71ec4), 0x1ee114 (FUN_00fce0b3), 0x1f074c (FUN_00fd06f6), 0x1f122b (FUN_00fd10e7), 0x203f80 (FUN_00fe3e5e), 0x219b04 (FUN_00ff9af6), 0x219b0c (FUN_00ff9af6)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:12, test:2, je:2, jmp:2, xor:2, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfcf62d, 0xfcf629, 0xfcf63b, 0xfcf63b

## Supported behavioral claims
This body a 23-instruction body over 83 retained bytes with 10 observed direct callers. Mnemonic profile: mov:12, test:2, je:2, jmp:2, xor:2, push:1, pop:1, ret:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x151fd2 (FUN_00f31e54), 0x191ed9 (FUN_00f71ec4), 0x1ee114 (FUN_00fce0b3), 0x1f074c (FUN_00fd06f6), 0x1f122b (FUN_00fd10e7), 0x203f80 (FUN_00fe3e5e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ef5f2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00fcf5f2 push ebp
00fcf5f3 mov ebp esp
00fcf5f5 mov edx dword ptr [ebp + 8]
00fcf5f8 mov dword ptr [ecx + 0x384] edx
00fcf5fe test edx edx
00fcf600 je 0xfcf62d
00fcf602 mov eax dword ptr [edx + 0x2e0]
00fcf608 mov dword ptr [ecx + 0x388] eax
00fcf60e mov al byte ptr [edx + 0x382]
00fcf614 mov byte ptr [ecx + 0x383] al
00fcf61a mov eax dword ptr [edx + 0x3cc]
00fcf620 test eax eax
00fcf622 je 0xfcf629
00fcf624 mov eax dword ptr [eax + 0x1c]
00fcf627 jmp 0xfcf63b
00fcf629 xor eax eax
00fcf62b jmp 0xfcf63b
00fcf62d xor eax eax
00fcf62f mov dword ptr [ecx + 0x388] eax
00fcf635 mov byte ptr [ecx + 0x383] al
00fcf63b mov dword ptr [ecx + 0x38c] eax
00fcf641 pop ebp
00fcf642 ret 4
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
