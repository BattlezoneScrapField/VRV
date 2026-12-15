# OP_NEW_ARRAY<RakNet::NatPunchthroughClient::DSTAndFac> (0x2c4de)

- Ticket: T-262
- RVA: `0x2c4de` / VA: `0xe0c4de` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 43 instructions
- Body SHA256: `7ee8a750ab94ada4e72876e45ec261ec5c28ab80e78139fa53e0d264c05f1260`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-262-0x2c4de.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2c4de.txt`

<!-- procedure-contracts: 0x2c4de -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:4, jumps_direct:2, returns:1
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x292597 (FUN_01072597), 0x292501 (FUN_01072501)
- Direct callers observed (4 total, sample): 0x2b67f (Queue<RakNet::NatPunchthroughClient::DSTAndFac>), 0x2b734 (operator=), 0x47825 (FUN_00e2780b), 0x47885 (FUN_00e2780b)
- Mnemonic profile (top): mov:8, push:6, pop:6, test:3, xor:3, call:3, jne:2, jmp:2, je:2, mul:1, seto:1, neg:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xe0c4ed, 0xe0c534, 0xe52e9b, 0xe0c52f, 0xe0c52c, 0x1072597, 0x1072501, 0xe0c515

## Supported behavioral claims
This body a 43-instruction routine with 4 callers. It has 8 mov, 6 push, 6 pop, 3 test, 3 xor, 3 call, 2 jne, 2 jmp; the census records 3 direct calls, 4 conditional jumps, 2 direct jumps, 1 returns. Resolved callees include 0x72e9b (FUN_00e52e9b), 0x292597 (FUN_01072597), 0x292501 (FUN_01072501). The scout census records 43 decoded instructions over 89 body bytes.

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
00e0c4de push ebp
00e0c4df mov ebp esp
00e0c4e1 push esi
00e0c4e2 mov esi dword ptr [ebp + 8]
00e0c4e5 test esi esi
00e0c4e7 jne 0xe0c4ed
00e0c4e9 xor eax eax
00e0c4eb jmp 0xe0c534
00e0c4ed push edi
00e0c4ee xor ecx ecx
00e0c4f0 mov eax esi
00e0c4f2 push 0x28
00e0c4f4 pop edx
00e0c4f5 mul edx
00e0c4f7 seto cl
00e0c4fa neg ecx
00e0c4fc or ecx eax
00e0c4fe push ecx
00e0c4ff call 0xe52e9b
00e0c504 mov edi eax
00e0c506 mov dword ptr [ebp + 8] edi
00e0c509 pop ecx
00e0c50a test edi edi
00e0c50c je 0xe0c52f
00e0c50e push ebx
00e0c50f mov ebx edi
00e0c511 test esi esi
00e0c513 je 0xe0c52c
00e0c515 mov ecx ebx
00e0c517 call 0x1072597
00e0c51c lea ecx [ebx + 0x10]
00e0c51f call 0x1072501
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
