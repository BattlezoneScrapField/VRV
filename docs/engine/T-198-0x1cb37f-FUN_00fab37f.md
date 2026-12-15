# FUN_00fab37f (0x1cb37f)

- Ticket: T-198
- RVA: `0x1cb37f` / VA: `0xfab37f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 544 bytes, decoded 544 bytes, 160 instructions
- Body SHA256: `0ce0062f079d3813ce6a16364189f7aa2115f2db83769b94a7ad3fdd32812bf9`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-198-0x1cb37f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cb37f.txt`

<!-- procedure-contracts: 0x1cb37f -->

## Observed static contract
- Branches: calls_direct:20, calls_indirect:0, jumps_conditional:16, jumps_direct:4, returns:1
- Direct callees observed: 0x1ccbfd (FUN_00facbfd), 0x182705 (FUN_00f62705), 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1826df (FUN_00f626df), 0x181f6b (FUN_00f61f6b), 0x1d5b83 (FUN_00fb5b83), 0x1d8c57 (FUN_00fb8c57)
- Direct callers observed (1 total, sample): 0x1c9714 (FUN_00fa8c86)
- Mnemonic profile (top): mov:57, call:20, push:18, test:12, pop:10, jne:9, movzx:5, cmp:5, xor:4, jmp:4, je:4, lea:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 26
- Image immediates referenced (sample): 0x123c034, 0xfacbfd, 0xf62705, 0xfab590, 0xfab590, 0x111344a, 0x111426b, 0xfab408

## Supported behavioral claims
This body a 160-instruction cookie-framed routine. It takes esi=edx and ebx=ecx, calls the in-family helper 0xfacbfd, and reads the global dword [0x129aa54] into edx before further work. The scout census records 160 decoded instructions, the helper call and the branch profile.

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

## Disassembly excerpt (first 32 instructions of 160)
```asm
00fab37f push ebp
00fab380 mov ebp esp
00fab382 sub esp 0x1c
00fab385 mov eax dword ptr [0x123c034]
00fab38a xor eax ebp
00fab38c mov dword ptr [ebp - 4] eax
00fab38f push ebx
00fab390 push esi
00fab391 push edi
00fab392 mov esi edx
00fab394 mov ebx ecx
00fab396 call 0xfacbfd
00fab39b mov edx dword ptr [0x129aa54]
00fab3a1 imul esi esi 0xf70
00fab3a7 mov byte ptr [0x129a9fc] 1
00fab3ae mov dword ptr [ebp - 0x18] esi
00fab3b1 movzx ecx byte ptr [esi + edx + 0x12]
00fab3b6 call 0xf62705
00fab3bb mov edi eax
00fab3bd mov dword ptr [ebp - 0x1c] edi
00fab3c0 test edi edi
00fab3c2 js 0xfab590
00fab3c8 cmp dword ptr [esi + edx + 0xc] 1
00fab3cd jne 0xfab590
00fab3d3 push dword ptr [ebx*4 + 0x129b910]
00fab3da call 0x111344a
00fab3df pop ecx
00fab3e0 mov ecx eax
00fab3e2 call 0x111426b
00fab3e7 mov edx dword ptr [0x129aa54]
00fab3ed test eax eax
00fab3ef sete bl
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
