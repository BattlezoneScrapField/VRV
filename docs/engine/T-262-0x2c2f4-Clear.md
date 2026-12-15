# Clear (0x2c2f4)

- Ticket: T-262
- RVA: `0x2c2f4` / VA: `0xe0c2f4` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 19 instructions
- Body SHA256: `66063da31be0c7d24b96ea20a232f873c1cf1355e38bcc2c82ad34601a4c3777`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-262-0x2c2f4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2c2f4.txt`

<!-- procedure-contracts: 0x2c2f4 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0x72ea4 (free)
- Direct callers observed (9 total, sample): 0x2b5f3 (operator=), 0x2b7dd (~OrderedList<RakNet::RakNetGUID,RakNet::NatPunchthroughServer::User*,&public:_static_int___cdecl_RakNet::NatPunchthroughServer::NatPunchthroughUserComp(struct_RakNet::RakNetGUID_const&,struct_RakNet::NatPunchthroughServer::User*_const&)>), 0x2b987 (operator=), 0x293ea2 (FUN_01073e86), 0x297ae3 (FUN_01077ab3), 0x2ad62a (FUN_0108d5f4)
- Mnemonic profile (top): push:3, cmp:3, and:3, pop:3, mov:2, je:1, ja:1, jne:1, call:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xe0c322, 0xe0c30f, 0xe0c31e, 0xe52ea4

## Supported behavioral claims
This body a 19-instruction routine with 9 callers. It has 3 push, 3 cmp, 3 and, 3 pop, 2 mov, 1 je, 1 ja, 1 jne; the census records 1 direct calls, 3 conditional jumps, 1 returns. Resolved callees include 0x72ea4 (free). The scout census records 19 decoded instructions over 51 body bytes.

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
00e0c2f4 push ebp
00e0c2f5 mov ebp esp
00e0c2f7 push esi
00e0c2f8 mov esi ecx
00e0c2fa cmp dword ptr [esi + 8] 0
00e0c2fe je 0xe0c322
00e0c300 cmp dword ptr [esi + 8] 0x200
00e0c307 ja 0xe0c30f
00e0c309 cmp byte ptr [ebp + 8] 0
00e0c30d jne 0xe0c31e
00e0c30f push dword ptr [esi]
00e0c311 call 0xe52ea4
00e0c316 and dword ptr [esi + 8] 0
00e0c31a and dword ptr [esi] 0
00e0c31d pop ecx
00e0c31e and dword ptr [esi + 4] 0
00e0c322 pop esi
00e0c323 pop ebp
00e0c324 ret 0xc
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
