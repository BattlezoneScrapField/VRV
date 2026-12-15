# FUN_00ffdac4 (0x21dac4)

- Ticket: T-337
- RVA: `0x21dac4` / VA: `0xffdac4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 78 bytes, decoded 78 bytes, 38 instructions
- Body SHA256: `e147d8d300cbc0701d6f58d487e52eb7e244c778ce0f501e7a4838077bc27cde`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x21dac4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21dac4.txt`

<!-- procedure-contracts: 0x21dac4 -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0xb19f (FUN_00deb19f)
- Direct callers observed (3 total): 0x1c804d (unnamed), 0x21d0cf (FUN_00ffcf79), 0x21d674 (FUN_00ffd130)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:11, mov:7, pop:5, call:4, inc:2, xor:1, mul:1, seto:1, neg:1, or:1, cmp:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe52e9b, 0xffdaf1, 0x1133714, 0x113394c, 0xdeb19f

## Supported behavioral claims
This body a 38-instruction body over 78 retained bytes with 3 observed direct callers. Mnemonic profile: push:11, mov:7, pop:5, call:4, inc:2, xor:1, mul:1, seto:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0xb19f (FUN_00deb19f). Direct callers (sample): 0x1c804d (unnamed), 0x21d0cf (FUN_00ffcf79), 0x21d674 (FUN_00ffd130). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21dac4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00ffdac4 push ebx
00ffdac5 push esi
00ffdac6 mov esi edx
00ffdac8 mov ebx ecx
00ffdaca push edi
00ffdacb xor ecx ecx
00ffdacd push 2
00ffdacf mov eax dword ptr [esi + 0x10]
00ffdad2 inc eax
00ffdad3 pop edx
00ffdad4 mul edx
00ffdad6 seto cl
00ffdad9 neg ecx
00ffdadb or ecx eax
00ffdadd push ecx
00ffdade call 0xe52e9b
00ffdae3 cmp dword ptr [esi + 0x14] 0x10
00ffdae7 mov edi eax
00ffdae9 pop ecx
00ffdaea mov ecx dword ptr [esi + 0x10]
00ffdaed jb 0xffdaf1
00ffdaef mov esi dword ptr [esi]
00ffdaf1 inc ecx
00ffdaf2 push ecx
00ffdaf3 push esi
00ffdaf4 push edi
00ffdaf5 call dword ptr [0x1133714]
00ffdafb push edi
00ffdafc call dword ptr [0x113394c]
00ffdb02 add esp 0x10
00ffdb05 mov ecx ebx
00ffdb07 push eax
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
