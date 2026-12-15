# FUN_00e0b4ff (0x2b4ff)

- Ticket: T-191
- RVA: `0x2b4ff` / VA: `0xe0b4ff` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 97 bytes, decoded 97 bytes, 43 instructions
- Body SHA256: `b2278c93f62f89ef03ff6b33734f9a69fa3f962f838da940079d900ca3c260dc`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-191-0x2b4ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b4ff.txt`

<!-- procedure-contracts: 0x2b4ff -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:3, jumps_direct:2, returns:1
- Direct callees observed: 0x29388f (FUN_0107388f), 0x293ad4 (FUN_01073ad4), 0x293ad4 (FUN_01073ad4), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total, sample): 0x1e52cf (FUN_00fc445d), 0x2980e0 (unnamed), 0x2a4a53 (FUN_01084099), 0x2a5a7f (FUN_01084099)
- Mnemonic profile (top): mov:10, push:9, xor:4, call:4, test:2, lea:2, jmp:2, pop:2, jne:1, je:1, inc:1, dec:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x123c034, 0x107388f, 0xe0b54a, 0x1073ad4, 0xe0b546, 0xe0b536, 0xe0b550, 0xe0b550

## Supported behavioral claims
This body a 43-instruction cookie-framed conversion helper. It calls 0x107388f, then with arguments 1 and 0x20 calls 0x1073ad4 on the object in ecx. On the false branch it calls 0x1073ad4 with a stack output [ebp-8], and on success copies four bytes backwards from [ebp-5] into the output [ebp+8] using a four-iteration loop, returning al=1; otherwise it returns al=0. The true branch calls 0x1073ad4 with the output pointer. The scout census records 43 decoded instructions and both call paths.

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

## Disassembly excerpt (first 32 instructions of 43)
```asm
00e0b4ff push ebp
00e0b500 mov ebp esp
00e0b502 push ecx
00e0b503 push ecx
00e0b504 mov eax dword ptr [0x123c034]
00e0b509 xor eax ebp
00e0b50b mov dword ptr [ebp - 4] eax
00e0b50e push esi
00e0b50f push edi
00e0b510 mov edi dword ptr [ebp + 8]
00e0b513 mov esi ecx
00e0b515 call 0x107388f
00e0b51a mov ecx esi
00e0b51c push 1
00e0b51e push 0x20
00e0b520 test al al
00e0b522 jne 0xe0b54a
00e0b524 lea eax [ebp - 8]
00e0b527 push eax
00e0b528 call 0x1073ad4
00e0b52d test al al
00e0b52f je 0xe0b546
00e0b531 xor edx edx
00e0b533 lea esi [ebp - 5]
00e0b536 mov cl byte ptr [esi]
00e0b538 mov byte ptr [edi + edx] cl
00e0b53b inc edx
00e0b53c dec esi
00e0b53d cmp edx 4
00e0b540 jb 0xe0b536
00e0b542 mov al 1
00e0b544 jmp 0xe0b550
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
