# FUN_00e0cd2a (0x2cd2a)

- Ticket: T-330
- RVA: `0x2cd2a` / VA: `0xe0cd2a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 178 bytes, decoded 178 bytes, 72 instructions
- Body SHA256: `873cc2c2a6a30d2f093bdc9837312289f6ee36939920932bf95a3dc6adbb72d8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x2cd2a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cd2a.txt`

<!-- procedure-contracts: 0x2cd2a -->

## Observed static contract
- Direct callees observed: 0x2d3f1 (FUN_00e0d3f1), 0x2c845 (FUN_00e0c845), 0x2d3a4 (FUN_00e0d3a4), 0x2c845 (FUN_00e0c845), 0x2c845 (FUN_00e0c845), 0x2c7e1 (FUN_00e0c7e1)
- Direct callers observed (1 total): 0x2c82d (FUN_00e0c7e1)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 9, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:22, push:8, jne:8, cmp:7, call:6, inc:5, jmp:5, pop:4, test:2, sub:2, xor:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe0d3f1, 0xe0cd53, 0xe0cdd2, 0xe0c845, 0xe0cdd5, 0xe0cd79, 0xe0d3a4, 0xe0cdd5

## Supported behavioral claims
This body a 72-instruction body over 178 retained bytes with 1 observed direct callers. Mnemonic profile: mov:22, push:8, jne:8, cmp:7, call:6, inc:5, jmp:5, pop:4. Branch census: {"calls_direct": 6, "jumps_conditional": 9, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x2d3f1 (FUN_00e0d3f1), 0x2c845 (FUN_00e0c845), 0x2d3a4 (FUN_00e0d3a4), 0x2c845 (FUN_00e0c845), 0x2c845 (FUN_00e0c845), 0x2c7e1 (FUN_00e0c7e1). Direct callers (sample): 0x2c82d (FUN_00e0c7e1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2cd2a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 72 instructions)
```asm
00e0cd2a push ebp
00e0cd2b mov ebp esp
00e0cd2d push ebx
00e0cd2e mov ebx dword ptr [ebp + 0xc]
00e0cd31 push esi
00e0cd32 mov esi dword ptr [ebp + 8]
00e0cd35 push edi
00e0cd36 mov edi ecx
00e0cd38 mov ecx ebx
00e0cd3a inc dword ptr [esi]
00e0cd3c call 0xe0d3f1
00e0cd41 test al al
00e0cd43 jne 0xe0cd53
00e0cd45 mov eax dword ptr [esi]
00e0cd47 sub eax dword ptr [esi + 4]
00e0cd4a mov dword ptr [edi + 0x18] 0x10
00e0cd51 jmp 0xe0cdd2
00e0cd53 mov ecx esi
00e0cd55 call 0xe0c845
00e0cd5a cmp dword ptr [edi + 0x18] 0
00e0cd5e jne 0xe0cdd5
00e0cd60 mov eax dword ptr [esi]
00e0cd62 cmp byte ptr [eax] 0x5d
00e0cd65 jne 0xe0cd79
00e0cd67 inc eax
00e0cd68 mov dword ptr [esi] eax
00e0cd6a push 0
00e0cd6c mov ecx ebx
00e0cd6e call 0xe0d3a4
00e0cd73 test al al
00e0cd75 jne 0xe0cdd5
00e0cd77 jmp 0xe0cd45
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
