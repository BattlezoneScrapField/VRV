# FUN_00dedc6d (0xdc6d)

- Ticket: T-220
- RVA: `0xdc6d` / VA: `0xdedc6d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 140 bytes, decoded 140 bytes, 59 instructions
- Body SHA256: `b8df7c54e8d782fe8dea160acae1e791318d6f072d6fefd21ce2c5806113a1f3`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-220-0xdc6d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdc6d.txt`

<!-- procedure-contracts: 0xdc6d -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0xdb5b (FUN_00dedb5b), 0xe07d (FUN_00dee07d), 0xe038 (FUN_00dee038), 0xde96 (FUN_00dede96), 0x72e4c (__security_check_cookie)
- Direct callers observed (6 total, sample): 0xb1ac6 (FUN_00e9188c), 0xb1b41 (FUN_00e9188c), 0xb1e93 (unnamed), 0xb2a7f (FUN_00e92846), 0xb2afa (FUN_00e92846), 0xb2e4c (unnamed)
- Mnemonic profile (top): mov:22, push:15, call:5, lea:4, pop:3, xor:2, add:2, sub:1, and:1, cmp:1, jne:1, leave:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 15
- Image immediates referenced (sample): 0x123c034, 0xdedb5b, 0xdedce6, 0xdee07d, 0xdee038, 0xdede96, 0xe52e4c

## Supported behavioral claims
This body a 59-instruction routine with six callers. It calls 0xdb5b, compares eax to ebx, then calls 0xe07d, 0xe038 and 0xde96, and ends through the stack-check 0xe52e4c. The scout census records 59 decoded instructions and the five call edges.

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

## Disassembly excerpt (first 32 instructions of 59)
```asm
00dedc6d push ebp
00dedc6e mov ebp esp
00dedc70 sub esp 0x14
00dedc73 mov eax dword ptr [0x123c034]
00dedc78 xor eax ebp
00dedc7a mov dword ptr [ebp - 4] eax
00dedc7d and dword ptr [ebp - 8] 0
00dedc81 lea eax [ebp - 8]
00dedc84 push ebx
00dedc85 push esi
00dedc86 mov esi dword ptr [ebp + 8]
00dedc89 mov ebx ecx
00dedc8b push esi
00dedc8c push eax
00dedc8d mov dword ptr [ebp - 0x14] ebx
00dedc90 call 0xdedb5b
00dedc95 lea eax [ebx + 4]
00dedc98 mov ebx dword ptr [eax]
00dedc9a mov dword ptr [ebp - 0xc] eax
00dedc9d mov eax dword ptr [ebp - 8]
00dedca0 cmp eax ebx
00dedca2 jne 0xdedce6
00dedca4 mov ebx dword ptr [ebx]
00dedca6 lea eax [ebp - 8]
00dedca9 push edi
00dedcaa push ecx
00dedcab push eax
00dedcac mov edi dword ptr [ebx + 4]
00dedcaf push ecx
00dedcb0 push edi
00dedcb1 push ebx
00dedcb2 mov dword ptr [ebp - 8] esi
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
