# FUN_00ffabe0 (0x21abe0)

- Ticket: T-205
- RVA: `0x21abe0` / VA: `0xffabe0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 229 bytes, decoded 229 bytes, 86 instructions
- Body SHA256: `55ba7217c470603a81edbc337aa6932cf67cac3b60d9289ae0ee7059f83817e5`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-205-0x21abe0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21abe0.txt`

<!-- procedure-contracts: 0x21abe0 -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:3, jumps_conditional:8, jumps_direct:4, returns:1
- Direct callees observed: 0x7458d (memset), 0x242d6f (FUN_01022d6f), 0x217b9b (FUN_00ff7b9b), 0x338053 (FUN_01118053), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total, sample): 0x13f489 (FUN_00f1f25a), 0x24143f (FUN_010213db), 0x241509 (FUN_010213db)
- Mnemonic profile (top): push:20, mov:18, call:8, lea:7, test:5, je:5, xor:4, jmp:4, add:3, cmp:3, jne:2, pop:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 13
- Image immediates referenced (sample): 0x123c034, 0xe5458d, 0x1185e00, 0xffac2a, 0xffac53, 0xffac45, 0xffacb1, 0xffacab

## Supported behavioral claims
This body a 86-instruction cookie-framed routine with a 0x50-byte stack. It zeroes a 0x40-byte local at [ebp-0x48] with memset, then calls 0x1022d6f, the shared 0xff7b9b and 0x1118053 before __security_check_cookie. It is structurally parallel to 0x21ad12 and 0x21ae44, which substitute 0xfe5515 and 0xf3cc6c for the first helper. The scout census records 86 decoded instructions and the four call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced alloca/stack-buffer and
string-helper family of BZCC 2.0.185. The routines 0x21abe0, 0x21ad12 and
0x21ae44 share the same 0x40-byte memset-local shape and call 0xff7b9b and
0x1118053; 0x21acc5 and 0x21adf7 are structurally identical [ecx+8]==3
dispatch helpers. The pair 0x21b3a7 and 0x21b419 push string/format pointers
into large locals, and 0x21b3fd and 0x21caef share the helpers 0xfd0ab1 and
0xffb0aa. 0x219cd8 is alloca-backed with a 0x200c frame; 0x21b531 is a 371-
instruction state machine reaching 20 distinct helpers. All groupings rest on
observed call edges, operands and mnemonics from the retained disassembly and
scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 86)
```asm
00ffabe0 push ebp
00ffabe1 mov ebp esp
00ffabe3 sub esp 0x50
00ffabe6 mov eax dword ptr [0x123c034]
00ffabeb xor eax ebp
00ffabed mov dword ptr [ebp - 4] eax
00ffabf0 push esi
00ffabf1 push edi
00ffabf2 mov edi dword ptr [ebp + 8]
00ffabf5 lea eax [ebp - 0x48]
00ffabf8 push 0x40
00ffabfa push 0
00ffabfc push eax
00ffabfd mov esi ecx
00ffabff call 0xe5458d
00ffac04 and dword ptr [edi] 0
00ffac07 add esp 0xc
00ffac0a cmp dword ptr [esi + 4] 0x479
00ffac11 mov eax dword ptr [esi]
00ffac13 push 0x1185e00
00ffac18 jge 0xffac2a
00ffac1a push 0x10
00ffac1c lea ecx [ebp - 0x48]
00ffac1f push ecx
00ffac20 mov ecx esi
00ffac22 call dword ptr [eax + 0x80]
00ffac28 jmp 0xffac53
00ffac2a cmp dword ptr [esi + 8] 3
00ffac2e jne 0xffac45
00ffac30 push 4
00ffac32 lea ecx [ebp - 0x4c]
00ffac35 push ecx
```

## Acceptance
The per-RVA result in [T-205 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t205.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t205.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
