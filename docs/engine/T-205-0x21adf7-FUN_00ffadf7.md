# FUN_00ffadf7 (0x21adf7)

- Ticket: T-205
- RVA: `0x21adf7` / VA: `0xffadf7` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 77 bytes, decoded 77 bytes, 34 instructions
- Body SHA256: `853e499185bf75b5770fa1508a4aa881dbdad9e9da8be56cd79228d0d1c26eb6`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-205-0x21adf7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21adf7.txt`

<!-- procedure-contracts: 0x21adf7 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:2, jumps_conditional:2, jumps_direct:2, returns:1
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (35 total, sample): 0x427f7 (FUN_00e227d4), 0x434d4 (FUN_00e234af), 0x4357b (FUN_00e234af), 0x442d0 (FUN_00e242b9), 0x4556d (FUN_00e254ab), 0xb62a6 (FUN_00e9628f)
- Mnemonic profile (top): push:9, mov:9, call:3, xor:2, jmp:2, cmp:1, jne:1, lea:1, test:1, je:1, add:1, pop:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 6
- Image immediates referenced (sample): 0x123c034, 0xffae24, 0xffae35, 0xffae31, 0xffae33, 0xe52e4c

## Supported behavioral claims
This body a 34-instruction cookie-framed dispatch helper byte-identical in shape to 0x21acc5: compares [ecx+8] with 3, reads [ecx] and the two stack arguments, and closes with __security_check_cookie. The scout census records 34 decoded instructions and the cookie check.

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

## Disassembly excerpt (first 32 instructions of 34)
```asm
00ffadf7 push ebp
00ffadf8 mov ebp esp
00ffadfa push ecx
00ffadfb push ecx
00ffadfc mov eax dword ptr [0x123c034]
00ffae01 xor eax ebp
00ffae03 mov dword ptr [ebp - 4] eax
00ffae06 cmp dword ptr [ecx + 8] 3
00ffae0a mov edx dword ptr [ebp + 0xc]
00ffae0d mov eax dword ptr [ebp + 8]
00ffae10 push esi
00ffae11 mov esi dword ptr [ecx]
00ffae13 push edx
00ffae14 jne 0xffae24
00ffae16 mov dword ptr [ebp - 8] eax
00ffae19 lea eax [ebp - 8]
00ffae1c push 4
00ffae1e push eax
00ffae1f call dword ptr [esi + 0x38]
00ffae22 jmp 0xffae35
00ffae24 mov esi dword ptr [esi + 0x58]
00ffae27 test eax eax
00ffae29 je 0xffae31
00ffae2b add eax 0x28
00ffae2e push eax
00ffae2f jmp 0xffae33
00ffae31 push 0
00ffae33 call esi
00ffae35 mov ecx dword ptr [ebp - 4]
00ffae38 xor ecx ebp
00ffae3a pop esi
00ffae3b call 0xe52e4c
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
