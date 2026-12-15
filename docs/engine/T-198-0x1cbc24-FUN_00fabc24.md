# FUN_00fabc24 (0x1cbc24)

- Ticket: T-198
- RVA: `0x1cbc24` / VA: `0xfabc24` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 445 bytes, decoded 445 bytes, 150 instructions
- Body SHA256: `26696dd1764cbe336034e1f8d817fafe6fcfab004ab885a7625de6c1d5661d2d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-198-0x1cbc24.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cbc24.txt`

<!-- procedure-contracts: 0x1cbc24 -->

## Observed static contract
- Branches: calls_direct:13, calls_indirect:4, jumps_conditional:16, jumps_direct:1, returns:1
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x323fb4 (FUN_01103fb4), 0x1c65ca (FUN_00fa65ca), 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b)
- Direct callers observed (2 total, sample): 0x1c91e8 (FUN_00fa8c86), 0x1c9e65 (FUN_00fa9df9)
- Mnemonic profile (top): mov:47, push:22, call:17, test:11, je:8, xor:7, cmp:7, pop:7, jne:4, and:3, inc:3, jb:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 11
- Image immediates referenced (sample): 0xfabca3, 0x111344a, 0x111426b, 0xfabc98, 0x111344a, 0x1114225, 0xfabc60, 0x11af9a0

## Supported behavioral claims
This body a 150-instruction 8-byte-aligned routine with an unusual frame (ebx=esp, ebp from [ebx+4]). It reads the global dword [0x129b320], saves esi and continues with further work. The scout census records 150 decoded instructions, the frame construction and the observed call edges.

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

## Disassembly excerpt (first 32 instructions of 150)
```asm
00fabc24 push ebx
00fabc25 mov ebx esp
00fabc27 push ecx
00fabc28 push ecx
00fabc29 and esp 0xfffffff8
00fabc2c add esp 4
00fabc2f push ebp
00fabc30 mov ebp dword ptr [ebx + 4]
00fabc33 mov dword ptr [esp + 4] ebp
00fabc37 mov ebp esp
00fabc39 sub esp 0x10
00fabc3c mov eax dword ptr [0x129b320]
00fabc41 push esi
00fabc42 xor esi esi
00fabc44 mov byte ptr [0x129a613] 1
00fabc4b push edi
00fabc4c mov edi eax
00fabc4e mov byte ptr [0x129a611] 1
00fabc55 mov dword ptr [ebp - 8] eax
00fabc58 cmp dword ptr [0x160c804] esi
00fabc5e jbe 0xfabca3
00fabc60 push dword ptr [esi*4 + 0x129a6a0]
00fabc67 mov eax edi
00fabc69 and eax 1
00fabc6c mov dword ptr [ebp - 0xc] eax
00fabc6f call 0x111344a
00fabc74 pop ecx
00fabc75 mov ecx eax
00fabc77 call 0x111426b
00fabc7c mov ecx dword ptr [ebp - 0xc]
00fabc7f cmp eax ecx
00fabc81 je 0xfabc98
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
