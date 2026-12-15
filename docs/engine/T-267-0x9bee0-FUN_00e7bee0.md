# FUN_00e7bee0 (0x9bee0)

- Ticket: T-267
- RVA: `0x9bee0` / VA: `0xe7bee0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 786 bytes, decoded 786 bytes, 255 instructions
- Body SHA256: `feb29f627217ea5c7f2791bf29faa19c96224cf941adea523c298072e85bec45`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-267-0x9bee0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9bee0.txt`

<!-- procedure-contracts: 0x9bee0 -->

## Observed static contract
- Branches: calls_direct:14, calls_indirect:10, jumps_conditional:15, jumps_direct:3, returns:4
- Direct callees observed: 0x72e4c (__security_check_cookie), 0x9c210 (FUN_00e7c210), 0x9c210 (FUN_00e7c210), 0x9c210 (FUN_00e7c210), 0x9c210 (FUN_00e7c210), 0x9c210 (FUN_00e7c210), 0x9c210 (FUN_00e7c210), 0x9c210 (FUN_00e7c210)
- Direct callers observed (2 total, sample): 0x8eb86 (FUN_00e6e970), 0x8ec86 (FUN_00e6e970)
- Mnemonic profile (top): mov:81, push:44, call:24, lea:23, test:14, pop:13, js:9, xor:7, xorps:5, jmp:4, ret:4, je:3
- SSE/FPU mnemonics observed: comiss, movss
- Stack/frame memory operands: 62
- Image immediates referenced (sample): 0x123c034, 0xe7c1dc, 0xe7c1dc, 0xe7c1dc, 0xe7bf37, 0xe7bf40, 0xe7c1b8, 0xe7c1f4

## Supported behavioral claims
This body a 255-instruction SSE routine with 2 callers. It has 81 mov, 44 push, 24 call, 23 lea, 14 test, 13 pop, 9 js, 7 xor with a comiss/movss SSE profile; the census records 14 direct calls, 10 indirect calls, 15 conditional jumps, 3 direct jumps, 4 returns. Resolved callees include 0x72e4c (__security_check_cookie), 0x9c210 (FUN_00e7c210), 0x9c210 (FUN_00e7c210), 0x9c210 (FUN_00e7c210), 0x9c210 (FUN_00e7c210), 0x9c210 (FUN_00e7c210) and others. The scout census records 255 decoded instructions over 786 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x9cc51 reaches 0x9d0e6, 0x9ce0d reaches 0x9cc51, 0x9d0e6, 0x9cf20 reaches 0x9ce0d, 0x9d01a reaches 0x9d0e6, 0x9d0b3 reaches 0x9d0e6, 0x9d0ce reaches 0x9d0e6. 0x9bee0 is the largest body at 255 instructions; 0x9d0e6 has the most callers (27). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 255)
```asm
00e7bee0 push ebp
00e7bee1 mov ebp esp
00e7bee3 sub esp 0x2c
00e7bee6 mov eax dword ptr [0x123c034]
00e7beeb xor eax ebp
00e7beed mov dword ptr [ebp - 4] eax
00e7bef0 push ebx
00e7bef1 mov ebx ecx
00e7bef3 mov ecx dword ptr [ebp + 8]
00e7bef6 test ecx ecx
00e7bef8 je 0xe7c1dc
00e7befe mov edx dword ptr [ebp + 0xc]
00e7bf01 test edx edx
00e7bf03 je 0xe7c1dc
00e7bf09 movss xmm1 dword ptr [ebp + 0x18]
00e7bf0e xorps xmm0 xmm0
00e7bf11 comiss xmm0 xmm1
00e7bf14 ja 0xe7c1dc
00e7bf1a mov eax dword ptr [ebp + 0x10]
00e7bf1d mov dword ptr [ebx + 0x10] ecx
00e7bf20 mov dword ptr [ebx + 0x14] edx
00e7bf23 movss dword ptr [ebx + 8] xmm1
00e7bf28 test eax 0x100000
00e7bf2d je 0xe7bf37
00e7bf2f mov byte ptr [ebp - 0x1d] 0
00e7bf33 xor al al
00e7bf35 jmp 0xe7bf40
00e7bf37 shr eax 0x13
00e7bf3a mov byte ptr [ebp - 0x1d] 1
00e7bf3e and al 1
00e7bf40 mov byte ptr [ebx + 0xc] al
00e7bf43 mov al byte ptr [ebp - 0x1d]
```

## Acceptance
The per-RVA result in [T-267 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t267.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t267.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
