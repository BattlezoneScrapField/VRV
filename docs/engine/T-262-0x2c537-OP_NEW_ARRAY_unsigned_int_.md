# OP_NEW_ARRAY<unsigned_int> (0x2c537)

- Ticket: T-262
- RVA: `0x2c537` / VA: `0xe0c537` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 19 instructions
- Body SHA256: `f7f0b3379414976a32edc93cf8c1fb24a35bd92fd6b52b5db176d6f54a09444a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-262-0x2c537.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2c537.txt`

<!-- procedure-contracts: 0x2c537 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:2
- Direct callees observed: 0x72e9b (FUN_00e52e9b)
- Direct callers observed (16 total, sample): 0x2b828 (Queue<RakNet::RemoteClient**>), 0x2b8be (operator=), 0x2b938 (List<unsigned_int>), 0x2b9a6 (operator=), 0x47c26 (FUN_00e27c00), 0x47ce5 (FUN_00e27cbd)
- Mnemonic profile (top): pop:4, push:3, mov:2, ret:2, test:1, jne:1, xor:1, mul:1, seto:1, neg:1, or:1, call:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xe0c543, 0xe52e9b

## Supported behavioral claims
This body a 19-instruction routine with 16 callers. It has 4 pop, 3 push, 2 mov, 2 ret, 1 test, 1 jne, 1 xor, 1 mul; the census records 1 direct calls, 1 conditional jumps, 2 returns. Resolved callees include 0x72e9b (FUN_00e52e9b). The scout census records 19 decoded instructions over 35 body bytes.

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

## Disassembly excerpt (first 32 instructions of 19)
```asm
00e0c537 push ebp
00e0c538 mov ebp esp
00e0c53a mov eax dword ptr [ebp + 8]
00e0c53d test eax eax
00e0c53f jne 0xe0c543
00e0c541 pop ebp
00e0c542 ret
00e0c543 xor ecx ecx
00e0c545 push 4
00e0c547 pop edx
00e0c548 mul edx
00e0c54a seto cl
00e0c54d neg ecx
00e0c54f or ecx eax
00e0c551 push ecx
00e0c552 call 0xe52e9b
00e0c557 pop ecx
00e0c558 pop ebp
00e0c559 ret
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
