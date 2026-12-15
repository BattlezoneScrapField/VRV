# FUN_00ffcaef (0x21caef)

- Ticket: T-205
- RVA: `0x21caef` / VA: `0xffcaef` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 26 instructions
- Body SHA256: `9772477e1bc8241abaaa917f4cc52a746efcf98b2a595467651b8dd41119d34a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-205-0x21caef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21caef.txt`

<!-- procedure-contracts: 0x21caef -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x192897 (FUN_00f72897), 0x1f0ab1 (FUN_00fd0ab1), 0x21b0aa (FUN_00ffb0aa), 0x192897 (FUN_00f72897)
- Direct callers observed (4 total, sample): 0x11a59c (unnamed), 0x11c62c (unnamed), 0x11c690 (FUN_00efc633), 0x19353d (FUN_00f72e26)
- Mnemonic profile (top): mov:6, push:4, call:4, pop:4, test:2, je:2, xor:2, inc:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x123d730, 0xffcb05, 0xf72897, 0xfd0ab1, 0xffb0aa, 0xffcb23, 0xf72897

## Supported behavioral claims
This body a 26-instruction conditional helper. It reads the global [0x123d730], calls 0xf72897 when non-null, then calls the shared 0xfd0ab1 and 0xffb0aa with edx=0 on the saved ecx and calls 0xf72897 once more. The scout census records 26 decoded instructions, the global gate and the four call edges.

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

## Disassembly excerpt (first 32 instructions of 26)
```asm
00ffcaef push ecx
00ffcaf0 push esi
00ffcaf1 mov esi dword ptr [0x123d730]
00ffcaf7 push edi
00ffcaf8 mov edi ecx
00ffcafa test esi esi
00ffcafc je 0xffcb05
00ffcafe xor ecx ecx
00ffcb00 call 0xf72897
00ffcb05 call 0xfd0ab1
00ffcb0a xor edx edx
00ffcb0c mov ecx edi
00ffcb0e inc edx
00ffcb0f push edx
00ffcb10 call 0xffb0aa
00ffcb15 mov edi eax
00ffcb17 pop ecx
00ffcb18 test esi esi
00ffcb1a je 0xffcb23
00ffcb1c mov ecx esi
00ffcb1e call 0xf72897
00ffcb23 mov eax edi
00ffcb25 pop edi
00ffcb26 pop esi
00ffcb27 pop ecx
00ffcb28 ret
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
