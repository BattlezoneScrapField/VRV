# FUN_00e0aaf4 (0x2aaf4)

- Ticket: T-191
- RVA: `0x2aaf4` / VA: `0xe0aaf4` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 214 bytes, decoded 214 bytes, 61 instructions
- Body SHA256: `458bc17e28ddf08146944c8fa760c1faa648fd23ac22a8571b33366ef75a79cd`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-191-0x2aaf4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2aaf4.txt`

<!-- procedure-contracts: 0x2aaf4 -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:1, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x29220e (FUN_0107220e), 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x32d6a8 (FUN_0110d6a8), 0x1e3164 (FUN_00fc3164), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): push:19, mov:14, call:7, lea:4, xor:3, movzx:2, cmp:2, jne:2, add:2, pop:2, sub:1, inc:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 9
- Image immediates referenced (sample): 0x123c034, 0x11b2e68, 0xe0ab43, 0xe0ab13, 0x107220e, 0x1185e58, 0x11b2e74, 0x10724d2

## Supported behavioral claims
This body a 61-instruction cookie-framed prefix check. It compares the first ten bytes of the argument [ebp+8] against the constant bytes at 0x11b2e68 with movzx/cmp, and on a full match calls a routine with the global [0x12a21a0], a zero argument and a 0x104-byte stack buffer at [ebp-0x104]. A mismatch at any of the ten bytes branches to 0xe0ab43. The scout census records 61 decoded instructions, the byte-compare loop and the call site; no decoded prefix text is claimed.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced string/container management family
of BZCC 2.0.185. The seed 0x2bc68 reads the word [edi+0xe], masks it with and 7 and
dispatches an eight-way switch over the argument and object. 0x2b112 and 0x2bb71
scan NUL-terminated strings, build a 16-byte stack structure with length and the
word 0x405, and hand it to the in-family helper 0xe0c059; 0x2c059 computes a
container capacity as [edi]<<5 + [edi+8]. 0x2aaf4 compares a ten-byte prefix against
the constant bytes at 0x11b2e68. 0x2df70 trims leading space/newline/carriage-return/
tab bytes from a 24-byte string field. 0x2b4ff calls 0x107388f/0x1073ad4 and copies
four bytes backwards on success. 0x2b17f is a pure stack-cookie frame. The 0x2f11a
and 0x2f1b7 builders allocate 0x38/0x50-byte records through 0xe53a29 and walk
0x30-byte entries; 0x2f2e3 compares two objects via 0xdf201c and 0xe0f2bf; 0x2f9c6
relinks and frees a 0x24-byte node through 0xdf20ed and 0xdeb26e. All groupings
rest on observed call edges, operands and mnemonics from the retained disassembly
and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 61)
```asm
00e0aaf4 push ebp
00e0aaf5 mov ebp esp
00e0aaf7 sub esp 0x104
00e0aafd mov eax dword ptr [0x123c034]
00e0ab02 xor eax ebp
00e0ab04 mov dword ptr [ebp - 4] eax
00e0ab07 push esi
00e0ab08 push edi
00e0ab09 mov edi dword ptr [ebp + 8]
00e0ab0c mov edx 0x11b2e68
00e0ab11 xor ecx ecx
00e0ab13 movzx eax byte ptr [edi + ecx]
00e0ab17 cmp al byte ptr [edx + ecx]
00e0ab1a jne 0xe0ab43
00e0ab1c inc ecx
00e0ab1d cmp ecx 0xa
00e0ab20 jne 0xe0ab13
00e0ab22 push ecx
00e0ab23 mov ecx dword ptr [0x12a21a0]
00e0ab29 lea eax [ebp - 0x104]
00e0ab2f push eax
00e0ab30 push 0
00e0ab32 add ecx 0x63c
00e0ab38 call 0x107220e
00e0ab3d lea edi [ebp - 0x104]
00e0ab43 mov esi dword ptr [ebp + 0xc]
00e0ab46 movzx eax si
00e0ab49 push eax
00e0ab4a push edi
00e0ab4b push ecx
00e0ab4c push 1
00e0ab4e lea ecx [ebp + 0x38]
```

## Acceptance
The per-RVA result in [T-191 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t191.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t191.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
