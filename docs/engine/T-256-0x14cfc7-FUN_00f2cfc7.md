# FUN_00f2cfc7 (0x14cfc7)

- Ticket: T-256
- RVA: `0x14cfc7` / VA: `0xf2cfc7` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 756 bytes, decoded 756 bytes, 215 instructions
- Body SHA256: `006c6bb0d4308ff391176f5e02adca9f6a83a7afab76ba8fa87d4065910e6c77`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-256-0x14cfc7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14cfc7.txt`

<!-- procedure-contracts: 0x14cfc7 -->

## Observed static contract
- Branches: calls_direct:21, calls_indirect:1, jumps_conditional:17, jumps_direct:5, returns:1
- Direct callees observed: 0x1732da (FUN_00f532da), 0x14b77e (FUN_00f2b77e), 0xc1e0 (FUN_00dec1e0), 0x1572eb (FUN_00f372eb), 0x14b738 (FUN_00f2b738), 0x15cbd9 (FUN_00f3cbd9), 0x15cb84 (FUN_00f3cb84), 0xd32a (FUN_00ded32a)
- Direct callers observed (1 total, sample): 0x175b05 (FUN_00f55b02)
- Mnemonic profile (top): mov:59, push:42, call:22, lea:13, cmp:12, movss:12, xor:9, je:6, jne:6, test:5, jmp:5, pop:5
- SSE/FPU mnemonics observed: movss
- Stack/frame memory operands: 44
- Image immediates referenced (sample): 0x123c034, 0xf532da, 0x123d730, 0xf2b77e, 0xf2d12b, 0x119e834, 0xdec1e0, 0xf372eb

## Supported behavioral claims
This body a 215-instruction SSE routine with 1 caller. It has 59 mov, 42 push, 22 call, 13 lea, 12 cmp, 12 movss, 9 xor, 6 je with a movss SSE profile; the census records 21 direct calls, 1 indirect calls, 17 conditional jumps, 5 direct jumps, 1 returns. Resolved callees include 0x1732da (FUN_00f532da), 0x14b77e (FUN_00f2b77e), 0xc1e0 (FUN_00dec1e0), 0x1572eb (FUN_00f372eb), 0x14b738 (FUN_00f2b738), 0x15cbd9 (FUN_00f3cbd9) and others. The scout census records 215 decoded instructions over 756 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x14c610 reaches 0x14d88b, 0x1502c0 reaches 0x150470, 0x150899, 0x150470 reaches 0x151ac3. 0x150470 is the largest body at 253 instructions; 0x14d88b has the most callers (3). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 215)
```asm
00f2cfc7 push ebp
00f2cfc8 mov ebp esp
00f2cfca and esp 0xfffffff8
00f2cfcd sub esp 0xc4
00f2cfd3 mov eax dword ptr [0x123c034]
00f2cfd8 xor eax esp
00f2cfda mov dword ptr [esp + 0xc0] eax
00f2cfe1 push ebx
00f2cfe2 push esi
00f2cfe3 mov esi ecx
00f2cfe5 push edi
00f2cfe6 mov dword ptr [esp + 0x20] esi
00f2cfea call 0xf532da
00f2cfef mov edi dword ptr [esi + 0x2e8]
00f2cff5 mov eax dword ptr [0x123d730]
00f2cffa and edi 0xf
00f2cffd xor ecx ecx
00f2cfff mov dword ptr [esp + 0x14] edi
00f2d003 mov dword ptr [esp + 0x18] eax
00f2d007 mov dword ptr [esp + 0xc] ecx
00f2d00b xor eax eax
00f2d00d mov dword ptr [esp + 0x10] eax
00f2d011 push eax
00f2d012 push ecx
00f2d013 mov ecx esi
00f2d015 call 0xf2b77e
00f2d01a mov ebx eax
00f2d01c test ebx ebx
00f2d01e je 0xf2d12b
00f2d024 push edi
00f2d025 lea ecx [ebx + 0x28]
00f2d028 push ecx
```

## Acceptance
The per-RVA result in [T-256 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t256.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t256.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
