# FUN_00ebed00 (0xded00)

- Ticket: T-231
- RVA: `0xded00` / VA: `0xebed00` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 475 bytes, decoded 475 bytes, 116 instructions
- Body SHA256: `b9f021392f70eadd172730a93cf64e901eb81b4f9ecbee9968147311d8eb9660`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-231-0xded00.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xded00.txt`

<!-- procedure-contracts: 0xded00 -->

## Observed static contract
- Branches: calls_direct:14, calls_indirect:0, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xdeee3 (FUN_00ebeee3), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0x271b54 (FUN_01051b54), 0xdeee3 (FUN_00ebeee3), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f)
- Direct callers observed (1 total, sample): 0xdecc6 (FUN_00ebec16)
- Mnemonic profile (top): movss:25, call:14, mov:11, addss:9, push:7, lea:7, xorps:6, mulss:6, pop:6, xor:5, test:4, inc:4
- SSE/FPU mnemonics observed: addss, movss, mulss
- Stack/frame memory operands: 31
- Image immediates referenced (sample): 0xdeabb1, 0xebeee3, 0xebeed4, 0x11172a0, 0x111727f, 0x11fd604, 0x11fd604, 0x11fd6d0

## Supported behavioral claims
This body a 116-instruction routine with one caller. It calls the resolver 0xdeabb1, loads [ebx+0x104] into xmm2, calls the in-family 0xdeee3 and tests al, then calls 0x11172a0 and stores a float local, with 25 movss and 14 call instructions. The scout census records 116 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE resolver/vtable family of
BZCC 2.0.185. Several bodies call the shared resolver 0xdeabb1 and load float
fields from resolved objects; others are vtable dispatchers or float helpers
(0xdeee3 squares a float from [edx]). All groupings rest on observed call
edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 116)
```asm
00ebed00 push ebp
00ebed01 mov ebp esp
00ebed03 sub esp 0x10
00ebed06 push ebx
00ebed07 mov ebx ecx
00ebed09 push esi
00ebed0a push edi
00ebed0b mov ecx dword ptr [ebx + 0xb4]
00ebed11 call 0xdeabb1
00ebed16 movss xmm2 dword ptr [ebx + 0x104]
00ebed1e mov edi eax
00ebed20 mov ecx dword ptr [ebp + 8]
00ebed23 lea edx [edi + 0x30]
00ebed26 call 0xebeee3
00ebed2b test al al
00ebed2d je 0xebeed4
00ebed33 xorps xmm0 xmm0
00ebed36 call 0x11172a0
00ebed3b movss dword ptr [ebp - 4] xmm0
00ebed40 xorps xmm0 xmm0
00ebed43 call 0x111727f
00ebed48 movss xmm1 dword ptr [ebp - 4]
00ebed4d lea ecx [ebp - 0xc]
00ebed50 mulss xmm1 dword ptr [0x11fd604]
00ebed58 xor edx edx
00ebed5a push 0
00ebed5c mulss xmm0 dword ptr [0x11fd604]
00ebed64 mov dword ptr [ebp - 0xc] 0x447a0000
00ebed6b addss xmm1 dword ptr [edi + 0x38]
00ebed70 addss xmm0 dword ptr [edi + 0x30]
00ebed75 movss dword ptr [ebp - 8] xmm1
00ebed7a movaps xmm2 xmm1
```

## Acceptance
The per-RVA result in [T-231 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t231.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t231.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
