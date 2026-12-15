# FUN_01086fcf (0x2a6fcf)

- Ticket: T-289
- RVA: `0x2a6fcf` / VA: `0x1086fcf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 177 bytes, decoded 177 bytes, 65 instructions
- Body SHA256: `0263e6a0d16092211f92e897c8137b3d995bb45606de786a87f5f71fede16d62`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-289-0x2a6fcf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2a6fcf.txt`

<!-- procedure-contracts: 0x2a6fcf -->

## Observed static contract
- Direct callees observed: 0x29251b (FUN_0107251b), 0x292536 (FUN_01072536), 0x292551 (FUN_01072551), 0x292551 (FUN_01072551), 0x292469 (FUN_01072469), 0x292551 (FUN_01072551), 0x292469 (FUN_01072469)
- Direct callers observed (4 total): 0x2a699b (FUN_010868e8), 0x2a74b1 (FUN_0108744d), 0x2aa5a3 (FUN_0108a52d), 0x2aa746 (FUN_0108a6ca)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 9, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: push:10, mov:10, call:7, lea:7, test:6, jne:6, jmp:4, pop:4, cmp:3, je:2, and:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x12575e0, 0x107251b, 0x1086ff5, 0x1072536, 0x1087069, 0x125748c, 0x1072551, 0x1087049

## Supported behavioral claims
This body a 65-instruction body over 177 retained bytes with 4 observed direct callers. Mnemonic profile: push:10, mov:10, call:7, lea:7, test:6, jne:6, jmp:4, pop:4. Branch census: {"calls_direct": 7, "jumps_conditional": 9, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x29251b (FUN_0107251b), 0x292536 (FUN_01072536), 0x292551 (FUN_01072551), 0x292551 (FUN_01072551), 0x292469 (FUN_01072469), 0x292551 (FUN_01072551). Direct callers (sample): 0x2a699b (FUN_010868e8), 0x2a74b1 (FUN_0108744d), 0x2aa5a3 (FUN_0108a52d), 0x2aa746 (FUN_0108a6ca). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2a6fcf; no runtime behavior is claimed.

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
01086fcf push ebp
01086fd0 push edi
01086fd1 mov edi dword ptr [esp + 0xc]
01086fd5 mov ebp ecx
01086fd7 push 0x12575e0
01086fdc mov ecx edi
01086fde call 0x107251b
01086fe3 test al al
01086fe5 je 0x1086ff5
01086fe7 lea eax [ebp + 0x450]
01086fed push eax
01086fee call 0x1072536
01086ff3 jmp 0x1087069
01086ff5 and dword ptr [esp + 0xc] 0
01086ffa push ebx
01086ffb push esi
01086ffc lea ebx [ebp + 0x494]
01087002 lea esi [edi + 0x10]
01087005 push 0x125748c
0108700a mov ecx ebx
0108700c call 0x1072551
01087011 test al al
01087013 jne 0x1087049
01087015 lea esi [edi + 0x10]
01087018 mov ecx ebx
0108701a push esi
0108701b cmp byte ptr [esp + 0x1c] al
0108701f je 0x108702f
01087021 call 0x1072551
01087026 test al al
01087028 jne 0x108706e
0108702a lea esi [edi + 0x10]
```

## Acceptance
The per-RVA result in [acceptance-t289.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t289.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-289` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
