# FUN_00fbe6e1 (0x1de6e1)

- Ticket: T-525
- RVA: `0x1de6e1` / VA: `0xfbe6e1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 85 bytes, decoded 85 bytes, 35 instructions
- Body SHA256: `9275bbd1c2f4fd4896dc60ba0def62979e3782a268d9a57909a62e41fd5cbbef`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-525-0x1de6e1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1de6e1.txt`

<!-- procedure-contracts: 0x1de6e1 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0x1d186f (FUN_00fb17ad), 0x1d1c5e (FUN_00fb1af3), 0x1d5691 (FUN_00fb5292), 0x1dfa33 (FUN_00fbf7f9), 0x1ebe10 (FUN_00fcba95)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:4, pop:4, sub:3, cmp:2, jne:2, lea:2, xor:1, jmp:1, add:1, jl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfbe70f, 0xfbe6fd, 0xfbe732, 0xfbe714

## Supported behavioral claims
A 35-instruction body over 85 retained bytes with 5 observed direct callers. Mnemonic profile: mov:13, push:4, pop:4, sub:3, cmp:2, jne:2, lea:2, xor:1, jmp:1, add:1, jl:1, ret:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1d186f (FUN_00fb17ad), 0x1d1c5e (FUN_00fb1af3), 0x1d5691 (FUN_00fb5292), 0x1dfa33 (FUN_00fbf7f9), 0x1ebe10 (FUN_00fcba95). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1de6e1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00fbe6e1 push ebp
00fbe6e2 mov ebp esp
00fbe6e4 push esi
00fbe6e5 push edi
00fbe6e6 mov edi dword ptr [ebp + 8]
00fbe6e9 mov esi ecx
00fbe6eb sub esi edx
00fbe6ed sub edi edx
00fbe6ef cmp byte ptr [0x129aa29] 0
00fbe6f6 jne 0xfbe70f
00fbe6f8 push 2
00fbe6fa pop eax
00fbe6fb xor ecx ecx
00fbe6fd mov dword ptr [edi + edx] ecx
00fbe700 mov dword ptr [edx] ecx
00fbe702 mov dword ptr [esi + edx] ecx
00fbe705 lea edx [edx + 4]
00fbe708 sub eax 1
00fbe70b jne 0xfbe6fd
00fbe70d jmp 0xfbe732
00fbe70f mov ecx 0x12a1a60
00fbe714 mov eax dword ptr [ecx + 4]
00fbe717 mov dword ptr [esi + edx] eax
00fbe71a mov eax dword ptr [ecx]
00fbe71c mov dword ptr [edx] eax
00fbe71e mov eax dword ptr [ecx + 8]
00fbe721 add ecx 0xc
00fbe724 mov dword ptr [edi + edx] eax
00fbe727 lea edx [edx + 4]
00fbe72a cmp ecx 0x12a1a78
00fbe730 jl 0xfbe714
00fbe732 pop edi
```

## Acceptance
The per-RVA result in [acceptance-t525.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t525.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-525` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
