# FUN_00ebeee3 (0xdeee3)

- Ticket: T-231
- RVA: `0xdeee3` / VA: `0xebeee3` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 135 bytes, decoded 135 bytes, 43 instructions
- Body SHA256: `154072ca42a851634d80e278dda17787c7b20c7c1d1578c409720a7beeefc108`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-231-0xdeee3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdeee3.txt`

<!-- procedure-contracts: 0xdeee3 -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:1, jumps_direct:1, returns:1
- Direct callees observed: 0x271d6b (FUN_01051d6b), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total, sample): 0xded26 (FUN_00ebed00), 0xdedb0 (FUN_00ebed00), 0xdee3c (FUN_00ebed00), 0xdeec3 (FUN_00ebed00)
- Mnemonic profile (top): push:6, movss:6, mov:5, xor:4, subss:3, mulss:3, addss:2, lea:2, call:2, sub:1, comiss:1, jbe:1
- SSE/FPU mnemonics observed: addss, comiss, movss, mulss, subss
- Stack/frame memory operands: 8
- Image immediates referenced (sample): 0x123c034, 0xebef3b, 0xebef5e, 0x1051d6b, 0xe52e4c

## Supported behavioral claims
This body a 43-instruction SSE helper with four callers. It loads three floats from [edx], [edx+4] and [edx+8], stores two to locals, squares xmm1 with mulss and has an addss/comiss/movss/mulss/subss profile, ending through the stack-check 0x72e4c. The scout census records 43 decoded instructions and the one call edge.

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

## Disassembly excerpt (first 32 instructions of 43)
```asm
00ebeee3 push ebp
00ebeee4 mov ebp esp
00ebeee6 sub esp 0x18
00ebeee9 mov eax dword ptr [0x123c034]
00ebeeee xor eax ebp
00ebeef0 mov dword ptr [ebp - 4] eax
00ebeef3 movss xmm3 dword ptr [edx]
00ebeef7 movss xmm1 dword ptr [edx + 4]
00ebeefc subss xmm1 dword ptr [ecx + 4]
00ebef01 subss xmm3 dword ptr [ecx]
00ebef05 movss xmm0 dword ptr [edx + 8]
00ebef0a subss xmm0 dword ptr [ecx + 8]
00ebef0f movss dword ptr [ebp - 0x10] xmm1
00ebef14 movss dword ptr [ebp - 0x14] xmm3
00ebef19 mulss xmm1 xmm1
00ebef1d mulss xmm3 xmm3
00ebef21 movss dword ptr [ebp - 0xc] xmm0
00ebef26 mulss xmm0 xmm0
00ebef2a addss xmm1 xmm3
00ebef2e addss xmm1 xmm0
00ebef32 comiss xmm1 xmm2
00ebef35 jbe 0xebef3b
00ebef37 xor al al
00ebef39 jmp 0xebef5e
00ebef3b xor eax eax
00ebef3d mov dword ptr [ebp - 8] 0x3f800000
00ebef44 push 1
00ebef46 push eax
00ebef47 push eax
00ebef48 push eax
00ebef49 lea eax [ebp - 8]
00ebef4c push eax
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
