# FUN_00e1afbe (0x3afbe)

- Ticket: T-257
- RVA: `0x3afbe` / VA: `0xe1afbe` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 29 instructions
- Body SHA256: `353278625a0e92ceb0e1a3ff214fb9fbb8c27f8ae7971222a07fbef65ff194bc`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-257-0x3afbe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3afbe.txt`

<!-- procedure-contracts: 0x3afbe -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0xb26e (FUN_00deb26e), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0x3aebc (FUN_00e1ae54)
- Mnemonic profile (top): mov:12, push:6, pop:4, xor:2, call:2, dec:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x123c034, 0xdeb26e, 0xe52e4c

## Supported behavioral claims
This body a 29-instruction routine with 1 caller. It has 12 mov, 6 push, 4 pop, 2 xor, 2 call, 1 dec, 1 leave, 1 ret; the census records 2 direct calls, 1 returns. Resolved callees include 0xb26e (FUN_00deb26e), 0x72e4c (__security_check_cookie). The scout census records 29 decoded instructions over 65 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

0x39db0 is the largest body at 76 instructions; 0x3a114 has the most callers (24). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 29)
```asm
00e1afbe push ebp
00e1afbf mov ebp esp
00e1afc1 push ecx
00e1afc2 mov eax dword ptr [0x123c034]
00e1afc7 xor eax ebp
00e1afc9 mov dword ptr [ebp - 4] eax
00e1afcc push esi
00e1afcd mov esi dword ptr [ebp + 8]
00e1afd0 push edi
00e1afd1 mov edi ecx
00e1afd3 push 0xc
00e1afd5 mov edx dword ptr [esi + 4]
00e1afd8 mov eax dword ptr [esi]
00e1afda push esi
00e1afdb mov dword ptr [edx] eax
00e1afdd mov ecx dword ptr [esi]
00e1afdf mov eax dword ptr [esi + 4]
00e1afe2 mov dword ptr [ecx + 4] eax
00e1afe5 dec dword ptr [edi + 8]
00e1afe8 call 0xdeb26e
00e1afed pop ecx
00e1afee pop ecx
00e1afef mov ecx dword ptr [ebp - 4]
00e1aff2 pop edi
00e1aff3 xor ecx ebp
00e1aff5 pop esi
00e1aff6 call 0xe52e4c
00e1affb leave
00e1affc ret 4
```

## Acceptance
The per-RVA result in [T-257 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t257.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t257.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
