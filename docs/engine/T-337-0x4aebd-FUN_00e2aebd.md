# FUN_00e2aebd (0x4aebd)

- Ticket: T-337
- RVA: `0x4aebd` / VA: `0xe2aebd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 193 bytes, decoded 193 bytes, 83 instructions
- Body SHA256: `2f291b7c49e67fcd1a58f15d0146f70e111363d46dd03f2a61be2ec745f2c586`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x4aebd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4aebd.txt`

<!-- procedure-contracts: 0x4aebd -->

## Observed static contract
- Direct callees observed: 0x4c537 (FUN_00e2c537), 0x4c537 (FUN_00e2c537), 0x4c4fe (FUN_00e2c4fe)
- Direct callers observed (1 total): 0x4ab55 (FUN_00e2ab29)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:24, movsd:12, push:6, pop:6, add:6, cmp:5, xor:3, jne:3, call:3, je:3, shl:2, inc:2
- SSE/FPU mnemonics: movsd
- Stack memory operands: 4
- Image immediates referenced: 0xe2aef5, 0xe2c537, 0xe2af76, 0xe2af17, 0xe2af76, 0xe2af76, 0xe2c537, 0xe2af76

## Supported behavioral claims
This body a 83-instruction body over 193 retained bytes with 1 observed direct callers. Mnemonic profile: mov:24, movsd:12, push:6, pop:6, add:6, cmp:5, xor:3, jne:3. Branch census: {"calls_direct": 3, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x4c537 (FUN_00e2c537), 0x4c537 (FUN_00e2c537), 0x4c4fe (FUN_00e2c4fe). Direct callers (sample): 0x4ab55 (FUN_00e2ab29). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x4aebd; no runtime behavior is claimed.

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
00e2aebd push ecx
00e2aebe push ebx
00e2aebf push ebp
00e2aec0 mov ebx ecx
00e2aec2 xor ebp ebp
00e2aec4 push esi
00e2aec5 push edi
00e2aec6 cmp dword ptr [ebx + 0xc] ebp
00e2aec9 jne 0xe2aef5
00e2aecb push 0x10
00e2aecd pop ecx
00e2aece call 0xe2c537
00e2aed3 mov esi dword ptr [esp + 0x18]
00e2aed7 mov edi eax
00e2aed9 mov dword ptr [ebx] eax
00e2aedb mov dword ptr [ebx + 4] ebp
00e2aede mov dword ptr [ebx + 8] 1
00e2aee5 movsd dword ptr es:[edi] dword ptr [esi]
00e2aee6 movsd dword ptr es:[edi] dword ptr [esi]
00e2aee7 movsd dword ptr es:[edi] dword ptr [esi]
00e2aee8 movsd dword ptr es:[edi] dword ptr [esi]
00e2aee9 mov dword ptr [ebx + 0xc] 0x10
00e2aef0 jmp 0xe2af76
00e2aef5 mov edi dword ptr [ebx + 8]
00e2aef8 mov esi dword ptr [esp + 0x18]
00e2aefc shl edi 4
00e2aeff add edi dword ptr [ebx]
00e2af01 movsd dword ptr es:[edi] dword ptr [esi]
00e2af02 movsd dword ptr es:[edi] dword ptr [esi]
00e2af03 movsd dword ptr es:[edi] dword ptr [esi]
00e2af04 movsd dword ptr es:[edi] dword ptr [esi]
00e2af05 inc dword ptr [ebx + 8]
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
