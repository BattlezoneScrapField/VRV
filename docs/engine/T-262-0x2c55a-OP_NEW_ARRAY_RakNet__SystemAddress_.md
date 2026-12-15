# OP_NEW_ARRAY<RakNet::SystemAddress> (0x2c55a)

- Ticket: T-262
- RVA: `0x2c55a` / VA: `0xe0c55a` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 41 instructions
- Body SHA256: `61061ac73f5ecf8d2915b66f463a23524555827c11754e3c60b2706e1310b936`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-262-0x2c55a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2c55a.txt`

<!-- procedure-contracts: 0x2c55a -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:4, jumps_direct:2, returns:1
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x292501 (FUN_01072501)
- Direct callers observed (5 total, sample): 0x2ba5e (Queue<RakNet::SystemAddress>), 0x2bb04 (operator=), 0x482c3 (FUN_00e282aa), 0x48322 (FUN_00e282aa), 0x49fff (FUN_00e29fd9)
- Mnemonic profile (top): mov:8, push:6, pop:6, test:3, xor:3, jne:2, jmp:2, call:2, je:2, mul:1, seto:1, neg:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xe0c569, 0xe0c5a8, 0xe52e9b, 0xe0c5a3, 0xe0c5a0, 0x1072501, 0xe0c591, 0xe0c5a5

## Supported behavioral claims
This body a 41-instruction routine with 5 callers. It has 8 mov, 6 push, 6 pop, 3 test, 3 xor, 2 jne, 2 jmp, 2 call; the census records 2 direct calls, 4 conditional jumps, 2 direct jumps, 1 returns. Resolved callees include 0x72e9b (FUN_00e52e9b), 0x292501 (FUN_01072501). The scout census records 41 decoded instructions over 81 body bytes.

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

## Disassembly excerpt (first 32 instructions of 41)
```asm
00e0c55a push ebp
00e0c55b mov ebp esp
00e0c55d push esi
00e0c55e mov esi dword ptr [ebp + 8]
00e0c561 test esi esi
00e0c563 jne 0xe0c569
00e0c565 xor eax eax
00e0c567 jmp 0xe0c5a8
00e0c569 push edi
00e0c56a xor ecx ecx
00e0c56c mov eax esi
00e0c56e push 0x14
00e0c570 pop edx
00e0c571 mul edx
00e0c573 seto cl
00e0c576 neg ecx
00e0c578 or ecx eax
00e0c57a push ecx
00e0c57b call 0xe52e9b
00e0c580 mov edi eax
00e0c582 mov dword ptr [ebp + 8] edi
00e0c585 pop ecx
00e0c586 test edi edi
00e0c588 je 0xe0c5a3
00e0c58a push ebx
00e0c58b mov ebx edi
00e0c58d test esi esi
00e0c58f je 0xe0c5a0
00e0c591 mov ecx ebx
00e0c593 call 0x1072501
00e0c598 add ebx 0x14
00e0c59b sub esi 1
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
