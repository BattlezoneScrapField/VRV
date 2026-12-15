# FUN_00efaddb (0x11addb)

- Ticket: T-263
- RVA: `0x11addb` / VA: `0xefaddb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 294 bytes, decoded 294 bytes, 90 instructions
- Body SHA256: `d1c828e95ca9f171ba829325e8f3c1b0c4220cc631dbc610046cc69ef492ecbb`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-263-0x11addb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11addb.txt`

<!-- procedure-contracts: 0x11addb -->

## Observed static contract
- Branches: calls_direct:10, calls_indirect:0, jumps_conditional:10, jumps_direct:1, returns:1
- Direct callees observed: 0x1d4e6c (FUN_00fb4e6c), 0x1d4e6c (FUN_00fb4e6c), 0x1ead2a (FUN_00fcad2a), 0x1d4e6c (FUN_00fb4e6c), 0x1ead2a (FUN_00fcad2a), 0x192897 (FUN_00f72897), 0x1d4e6c (FUN_00fb4e6c), 0x11b373 (FUN_00efb373)
- Direct callers observed (1 total, sample): 0x11adb6 (FUN_00efada9)
- Mnemonic profile (top): mov:31, call:10, push:7, cmp:6, test:5, jne:4, pop:4, xor:3, inc:2, lea:2, je:2, jge:2
- SSE/FPU mnemonics observed: addss, cvttss2si, movss, mulss
- Stack/frame memory operands: 6
- Image immediates referenced (sample): 0xfb4e6c, 0xefae2f, 0xefae2f, 0xefaefc, 0xfb4e6c, 0xefaefa, 0xfcad2a, 0xefaefa

## Supported behavioral claims
This body a 90-instruction SSE routine with 1 caller. It has 31 mov, 10 call, 7 push, 6 cmp, 5 test, 4 jne, 4 pop, 3 xor with a addss/cvttss2si/movss/mulss SSE profile; the census records 10 direct calls, 10 conditional jumps, 1 direct jumps, 1 returns. Resolved callees include 0x1d4e6c (FUN_00fb4e6c), 0x1d4e6c (FUN_00fb4e6c), 0x1ead2a (FUN_00fcad2a), 0x1d4e6c (FUN_00fb4e6c), 0x1ead2a (FUN_00fcad2a), 0x192897 (FUN_00f72897) and others. The scout census records 90 decoded instructions over 294 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

0x118a0c is the largest body at 201 instructions; 0x118a0c has the most callers (2). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 90)
```asm
00efaddb push ebp
00efaddc mov ebp esp
00efadde push ecx
00efaddf push ecx
00efade0 mov eax dword ptr [0x12a8e18]
00efade5 push ebx
00efade6 push esi
00efade7 mov esi dword ptr [ebp + 8]
00efadea xor ebx ebx
00efadec mov eax dword ptr [eax + 0x64]
00efadef inc ebx
00efadf0 push edi
00efadf1 mov dword ptr [ebp - 4] edx
00efadf4 mov edi ecx
00efadf6 mov dl bl
00efadf8 mov dword ptr [0x126c8c8] esi
00efadfe lea ecx [eax + 0xa]
00efae01 mov dword ptr [ebp + 8] eax
00efae04 call 0xfb4e6c
00efae09 test al al
00efae0b mov ecx 0x3e8
00efae10 mov eax dword ptr [ebp - 4]
00efae13 cmovne esi ecx
00efae16 mov eax dword ptr [eax]
00efae18 sub eax edi
00efae1a cmp eax esi
00efae1c jb 0xefae2f
00efae1e cmp byte ptr [0xb6433d6] 0
00efae25 jne 0xefae2f
00efae27 push 2
00efae29 pop eax
00efae2a jmp 0xefaefc
```

## Acceptance
The per-RVA result in [T-263 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t263.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t263.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
