# OP_NEW_ARRAY<RakNet::NatPunchthroughClient::AddrAndGuid> (0x2c477)

- Ticket: T-262
- RVA: `0x2c477` / VA: `0xe0c477` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 43 instructions
- Body SHA256: `06c6be5c05bf63f6967bdaec8f0b8e0469316330bfeaf4746a71e53662576c8d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-262-0x2c477.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2c477.txt`

<!-- procedure-contracts: 0x2c477 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:4, jumps_direct:2, returns:1
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x292501 (FUN_01072501), 0x292597 (FUN_01072597)
- Direct callers observed (3 total, sample): 0x2b582 (List<RakNet::NatPunchthroughClient::AddrAndGuid>), 0x2b612 (operator=), 0x479df (FUN_00e279b8)
- Mnemonic profile (top): mov:8, push:6, pop:6, test:3, xor:3, call:3, jne:2, jmp:2, je:2, mul:1, seto:1, neg:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xe0c486, 0xe0c4cd, 0xe52e9b, 0xe0c4c8, 0xe0c4c5, 0x1072501, 0x1072597, 0xe0c4ae

## Supported behavioral claims
This body a 43-instruction routine with 3 callers. It has 8 mov, 6 push, 6 pop, 3 test, 3 xor, 3 call, 2 jne, 2 jmp; the census records 3 direct calls, 4 conditional jumps, 2 direct jumps, 1 returns. Resolved callees include 0x72e9b (FUN_00e52e9b), 0x292501 (FUN_01072501), 0x292597 (FUN_01072597). The scout census records 43 decoded instructions over 89 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

0x2f84a is the largest body at 44 instructions; 0x2c4d0 has the most callers (51). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 43)
```asm
00e0c477 push ebp
00e0c478 mov ebp esp
00e0c47a push esi
00e0c47b mov esi dword ptr [ebp + 8]
00e0c47e test esi esi
00e0c480 jne 0xe0c486
00e0c482 xor eax eax
00e0c484 jmp 0xe0c4cd
00e0c486 push edi
00e0c487 xor ecx ecx
00e0c489 mov eax esi
00e0c48b push 0x28
00e0c48d pop edx
00e0c48e mul edx
00e0c490 seto cl
00e0c493 neg ecx
00e0c495 or ecx eax
00e0c497 push ecx
00e0c498 call 0xe52e9b
00e0c49d mov edi eax
00e0c49f mov dword ptr [ebp + 8] edi
00e0c4a2 pop ecx
00e0c4a3 test edi edi
00e0c4a5 je 0xe0c4c8
00e0c4a7 push ebx
00e0c4a8 mov ebx edi
00e0c4aa test esi esi
00e0c4ac je 0xe0c4c5
00e0c4ae mov ecx ebx
00e0c4b0 call 0x1072501
00e0c4b5 lea ecx [ebx + 0x18]
00e0c4b8 call 0x1072597
```

## Acceptance
The per-RVA result in [T-262 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t262.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t262.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
