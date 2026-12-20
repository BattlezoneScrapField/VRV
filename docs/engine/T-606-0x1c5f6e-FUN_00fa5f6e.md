# FUN_00fa5f6e (0x1c5f6e)

- Ticket: T-606
- RVA: `0x1c5f6e` / VA: `0xfa5f6e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 343 bytes, decoded 343 bytes, 83 instructions
- Body SHA256: `653ef785a5d43b7a525d4185dd64fea75163817f0494341ba29b1629b3086b24`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c5f6e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c5f6e.txt`

<!-- procedure-contracts: 0x1c5f6e -->

## Observed static contract
- Direct callees observed: 0x1c6106 (FUN_00fa6106), 0x32d6a8 (FUN_0110d6a8), 0x24fc0 (FUN_00e04fc0), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (1 total): 0x1e2046 (FUN_00fc1e27)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:24, push:16, pop:11, cmp:5, call:5, jmp:4, jne:3, test:3, je:2, xor:2, jl:2, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfa607d, 0x123dc48, 0xfa607d, 0xfa6106, 0xfa5fe7, 0x11ae784, 0x11ae72c, 0x1185e58

## Supported behavioral claims
A 83-instruction body over 343 retained bytes with 1 observed direct caller. Mnemonic profile: mov:24, push:16, pop:11, cmp:5, call:5, jmp:4, jne:3, test:3, je:2, xor:2, jl:2, jle:1. Branch census: {"calls_direct": 5, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x1c6106 (FUN_00fa6106), 0x32d6a8 (FUN_0110d6a8), 0x24fc0 (FUN_00e04fc0), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1e2046 (FUN_00fc1e27). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c5f6e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 83 instructions)
```asm
00fa5f6e push ebp
00fa5f6f mov ebp esp
00fa5f71 push ecx
00fa5f72 cmp byte ptr [0x129a9fd] 0
00fa5f79 mov eax ecx
00fa5f7b push ebx
00fa5f7c push esi
00fa5f7d push edi
00fa5f7e mov dword ptr [ebp - 4] eax
00fa5f81 jne 0xfa607d
00fa5f87 cmp dword ptr [0x123dc48] 0xfffffc22
00fa5f91 jne 0xfa607d
00fa5f97 call 0xfa6106
00fa5f9c test al al
00fa5f9e je 0xfa5fe7
00fa5fa0 mov dword ptr [0xb64205c] 0xdd
00fa5faa push 0x11ae784
00fa5faf push 0xb642054
00fa5fb4 mov byte ptr [0xb642069] 1
00fa5fbb mov dword ptr [0xb642064] 3
00fa5fc5 mov dword ptr [0xb642058] 0x11ae72c
00fa5fcf mov dword ptr [0xb642060] 0x1185e58
00fa5fd9 call 0x110d6a8
00fa5fde pop ecx
00fa5fdf pop ecx
00fa5fe0 push 6
00fa5fe2 jmp 0xfa60bf
00fa5fe7 mov ebx dword ptr [0xb673b04]
00fa5fed xor edi edi
00fa5fef test ebx ebx
00fa5ff1 jle 0xfa6015
00fa5ff3 mov ecx dword ptr [ebp - 4]
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
