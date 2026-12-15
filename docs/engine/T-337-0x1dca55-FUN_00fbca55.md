# FUN_00fbca55 (0x1dca55)

- Ticket: T-337
- RVA: `0x1dca55` / VA: `0xfbca55`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 200 bytes, decoded 200 bytes, 65 instructions
- Body SHA256: `6613a4c8c6ee15856a297fd340164d4077e04ffe19629eeaf64166e216e05f97`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1dca55.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dca55.txt`

<!-- procedure-contracts: 0x1dca55 -->

## Observed static contract
- Direct callees observed: 0x1e0590 (FUN_00fc0590), 0xf7040 (FUN_00ed7040), 0x1e0b02 (FUN_00fc0b02), 0x73069 (FUN_00e53069), 0x1d3781 (FUN_00fb3781), 0x733c5 (_atexit), 0x7301f (FUN_00e5301f)
- Direct callers observed (1 total): 0x1d450b (FUN_00fb44df)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:13, push:10, pop:8, call:7, cmp:4, add:4, imul:3, jl:2, and:2, lea:2, jne:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0xfbcae3, 0xfbcab8, 0xfc0590, 0xfbcac8, 0xfbca94, 0xed7040, 0xfc0b02, 0xfbcac0

## Supported behavioral claims
This body a 65-instruction body over 200 retained bytes with 1 observed direct callers. Mnemonic profile: mov:13, push:10, pop:8, call:7, cmp:4, add:4, imul:3, jl:2. Branch census: {"calls_direct": 7, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1e0590 (FUN_00fc0590), 0xf7040 (FUN_00ed7040), 0x1e0b02 (FUN_00fc0b02), 0x73069 (FUN_00e53069), 0x1d3781 (FUN_00fb3781), 0x733c5 (_atexit). Direct callers (sample): 0x1d450b (FUN_00fb44df). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dca55; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00fbca55 push ebp
00fbca56 mov ebp esp
00fbca58 push ecx
00fbca59 mov eax dword ptr fs:[0x2c]
00fbca5f push ebx
00fbca60 push esi
00fbca61 push edi
00fbca62 mov edx dword ptr [eax]
00fbca64 mov edi ecx
00fbca66 mov eax dword ptr [0xb6da514]
00fbca6b cmp eax dword ptr [edx + 4]
00fbca71 jg 0xfbcae3
00fbca73 imul esi dword ptr [ebp + 8] 0x3e010
00fbca7a mov edi dword ptr [edi + 0x1f0]
00fbca80 mov edx dword ptr [ebp + 0xc]
00fbca83 cmp edx dword ptr [edi + esi]
00fbca86 jl 0xfbcab8
00fbca88 mov eax edx
00fbca8a and eax 0x1ff
00fbca8f xor ebx ebx
00fbca91 mov dword ptr [ebp + 8] eax
00fbca94 mov eax edx
00fbca96 lea ecx [esi + 0x10]
00fbca99 and eax 0x1ff
00fbca9e imul eax eax 0x1f0
00fbcaa4 add eax edi
00fbcaa6 add ecx eax
00fbcaa8 call 0xfc0590
00fbcaad test al al
00fbcaaf jne 0xfbcac8
00fbcab1 inc ebx
00fbcab2 dec edx
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
