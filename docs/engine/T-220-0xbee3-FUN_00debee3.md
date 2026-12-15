# FUN_00debee3 (0xbee3)

- Ticket: T-220
- RVA: `0xbee3` / VA: `0xdebee3` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 214 bytes, decoded 214 bytes, 86 instructions
- Body SHA256: `1c8249e646d0e9c0c9d0550a8df5356b67b8597f705e65ac5173539a43f2a4f0`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-220-0xbee3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbee3.txt`

<!-- procedure-contracts: 0xbee3 -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:10, jumps_direct:4, returns:1
- Direct callees observed: 0xba49 (FUN_00deba49), 0xba94 (FUN_00deba94), 0xbd77 (FUN_00debd77), 0x72e4c (__security_check_cookie)
- Direct callers observed (34 total, sample): 0x3ccd2 (FUN_00e1cc3e), 0xa15b1 (FUN_00e815a2), 0xa8000 (FUN_00e87fe6), 0xb4854 (FUN_00e947e4), 0xb48c6 (FUN_00e947e4), 0xb48e0 (FUN_00e947e4)
- Mnemonic profile (top): mov:25, push:13, cmp:9, lea:8, jmp:4, je:4, call:4, xor:3, jne:3, jae:3, pop:3, sub:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 15
- Image immediates referenced (sample): 0x123c034, 0xdebf05, 0xdebfa9, 0xdebf12, 0xdebfa9, 0xdebf3d, 0xdebf2a, 0xdebf2e

## Supported behavioral claims
This body an 86-instruction search/comparison routine with 34 observed callers. It tests edi, compares the bytes [ebx+0x55] and [ecx+0xd] to zero, compares [ecx+0x10] to edi and follows pointer chains comparing [edx] and [eax+0x10]. It calls the in-family helpers 0xba49, 0xba94 and 0xbd77 plus the stack-check 0xe52e4c, and returns ret 4. The scout census records 86 decoded instructions and the four call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The nine bodies form one directly evidenced search/dispatch/SSE-helper
family of BZCC 2.0.185. 0xbee3 is a high-fan-in search body with 34 callers;
0xc1fc is a recursive dispatcher reaching 0xc528 and 0xc58e which both use
0xc6f7; 0xdc6d, 0xdd79 and 0xddab share the helper 0xde96/0xe038; and 0xf5c3
is a five-subss float helper. All groupings rest on observed call edges,
operands and mnemonics
from the retained disassembly and scout census; no runtime game behavior is
claimed.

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
00debee3 push ebp
00debee4 mov ebp esp
00debee6 sub esp 0x10
00debee9 mov eax dword ptr [0x123c034]
00debeee xor eax ebp
00debef0 mov dword ptr [ebp - 4] eax
00debef3 push ebx
00debef4 push edi
00debef5 mov edi dword ptr [ebp + 8]
00debef8 mov ebx ecx
00debefa test edi edi
00debefc jne 0xdebf05
00debefe xor eax eax
00debf00 jmp 0xdebfa9
00debf05 cmp byte ptr [ebx + 0x55] 0
00debf09 jne 0xdebf12
00debf0b mov eax edi
00debf0d jmp 0xdebfa9
00debf12 lea edx [ebx + 0x58]
00debf15 mov eax dword ptr [edx]
00debf17 mov ecx dword ptr [eax + 4]
00debf1a cmp byte ptr [ecx + 0xd] 0
00debf1e jne 0xdebf3d
00debf20 cmp dword ptr [ecx + 0x10] edi
00debf23 jae 0xdebf2a
00debf25 mov ecx dword ptr [ecx + 8]
00debf28 jmp 0xdebf2e
00debf2a mov eax ecx
00debf2c mov ecx dword ptr [ecx]
00debf2e cmp byte ptr [ecx + 0xd] 0
00debf32 je 0xdebf20
00debf34 cmp eax dword ptr [edx]
```

## Acceptance
The per-RVA result in [T-220 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t220.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t220.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All nine pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
