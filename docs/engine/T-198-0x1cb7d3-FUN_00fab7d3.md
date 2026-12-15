# FUN_00fab7d3 (0x1cb7d3)

- Ticket: T-198
- RVA: `0x1cb7d3` / VA: `0xfab7d3` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 796 bytes, decoded 796 bytes, 250 instructions
- Body SHA256: `354ecf35f7ebd7c3b3a02c72e18136684a7c6c46901a87cd34f4fb22de378cce`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-198-0x1cb7d3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cb7d3.txt`

<!-- procedure-contracts: 0x1cb7d3 -->

## Observed static contract
- Branches: calls_direct:25, calls_indirect:0, jumps_conditional:30, jumps_direct:3, returns:1
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1ccbfd (FUN_00facbfd), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x1d36d7 (FUN_00fb36d7), 0x182705 (FUN_00f62705), 0x1826df (FUN_00f626df)
- Direct callers observed (1 total, sample): 0x1c924b (FUN_00fa8c86)
- Mnemonic profile (top): mov:77, cmp:25, call:25, push:20, xor:14, je:13, pop:13, test:10, inc:7, movzx:7, jne:6, jle:4
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 38
- Image immediates referenced (sample): 0x123c034, 0xfabae0, 0x111344a, 0x111426b, 0xfab867, 0xfab834, 0xfab867, 0xfacbfd

## Supported behavioral claims
This body a 250-instruction cookie-framed routine. It compares the global [0x129b31c] against zero, takes edi=edx and esi=ecx, stores edi at [ebp-0x1c] and continues under the cookie frame [ebp-4]. The scout census records 250 decoded instructions, the global gate and all observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global-flag conditional family
of BZCC 2.0.185. Most members begin by testing one or more global dwords or
bytes: the seed 0x1cc29f gates on [0x123da00] and [0x12a219c]; 0x1ca27e and
0x1cc8ab also test [0x123da00]; 0x1cb59f and 0x1cc8ab read byte [0x129aa29];
0x1cb59f, 0x1cc946 test [0x129aa0d]; 0x1cb7d3 and 0x1ccaf3 test [0x129b31c];
0x1cbc24 and 0x1cc628 read objects [0x129b320]/[0x129aa58]; 0x1cdac6 reads
[0x129aa00] and sets byte [0x129a9fc]. 0x1cb59f and 0x1cfa31 call the pair
0x111344a/0x111426b with values 0x129b920 and 0x7dca4afd respectively; 0x1cb37f
calls the in-family helper 0xfacbfd; 0x1cc946 calls 0xfaf9de/0xf9e27f/0xfe7695.
All groupings rest on observed call edges, operands and mnemonics from the
retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 250)
```asm
00fab7d3 push ebp
00fab7d4 mov ebp esp
00fab7d6 sub esp 0x1c
00fab7d9 mov eax dword ptr [0x123c034]
00fab7de xor eax ebp
00fab7e0 mov dword ptr [ebp - 4] eax
00fab7e3 cmp dword ptr [0x129b31c] 0
00fab7ea push ebx
00fab7eb push esi
00fab7ec push edi
00fab7ed mov edi edx
00fab7ef mov esi ecx
00fab7f1 mov dword ptr [ebp - 0x1c] edi
00fab7f4 mov dword ptr [ebp - 0x18] esi
00fab7f7 je 0xfabae0
00fab7fd push dword ptr [esi*4 + 0x129b910]
00fab804 call 0x111344a
00fab809 pop ecx
00fab80a mov ecx eax
00fab80c call 0x111426b
00fab811 mov cl byte ptr [0x129aa0d]
00fab817 mov ebx eax
00fab819 xor eax eax
00fab81b cmp dword ptr [0x129b340] eax
00fab821 cmovne ebx eax
00fab824 inc eax
00fab825 mov dword ptr [ebp - 0x14] ebx
00fab828 test cl cl
00fab82a je 0xfab867
00fab82c test ebx ebx
00fab82e js 0xfab834
00fab830 cmp ebx eax
```

## Acceptance
The per-RVA result in [T-198 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t198.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t198.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
