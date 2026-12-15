# FUN_00fab59f (0x1cb59f)

- Ticket: T-198
- RVA: `0x1cb59f` / VA: `0xfab59f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 384 bytes, decoded 384 bytes, 125 instructions
- Body SHA256: `1084d904df855e0db37937ebd5419e6a1177c773d590f3c4b54055ba7e6ccac0`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-198-0x1cb59f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cb59f.txt`

<!-- procedure-contracts: 0x1cb59f -->

## Observed static contract
- Branches: calls_direct:15, calls_indirect:0, jumps_conditional:14, jumps_direct:2, returns:1
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1ccbfd (FUN_00facbfd), 0x182705 (FUN_00f62705), 0x1ea87e (FUN_00fca87e), 0x1ea88d (FUN_00fca88d), 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b)
- Direct callers observed (2 total, sample): 0x1c9c2f (FUN_00fa8c86), 0x1c9e8a (FUN_00fa9df9)
- Mnemonic profile (top): mov:41, call:15, push:8, test:8, cmp:6, je:6, pop:5, xor:5, shl:3, add:3, jne:3, inc:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 19
- Image immediates referenced (sample): 0x111344a, 0x111426b, 0xfab71c, 0xfacbfd, 0xfab71a, 0xfab6e0, 0xf62705, 0xfca87e

## Supported behavioral claims
This body a 125-instruction global-state routine. It reads byte [0x129aa29] and dword [0x129b920], calls 0x111344a with the dword, then calls 0x111426b on the result, tests byte [0x129aa0d] and stores the result in edi. The scout census records 125 decoded instructions, both call edges and the flag tests.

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

## Disassembly excerpt (first 32 instructions of 125)
```asm
00fab59f push ebp
00fab5a0 mov ebp esp
00fab5a2 sub esp 0x1c
00fab5a5 movzx eax byte ptr [0x129aa29]
00fab5ac push edi
00fab5ad push dword ptr [0x129b920]
00fab5b3 mov dword ptr [ebp - 0x14] eax
00fab5b6 call 0x111344a
00fab5bb pop ecx
00fab5bc mov ecx eax
00fab5be call 0x111426b
00fab5c3 cmp byte ptr [0x129aa0d] 0
00fab5ca mov edi eax
00fab5cc mov dword ptr [ebp - 8] edi
00fab5cf je 0xfab71c
00fab5d5 call 0xfacbfd
00fab5da mov ecx dword ptr [0x129aa58]
00fab5e0 push ebx
00fab5e1 push esi
00fab5e2 and dword ptr [ebp - 0xc] 0
00fab5e6 xor bl bl
00fab5e8 test ecx ecx
00fab5ea jle 0xfab71a
00fab5f0 xor esi esi
00fab5f2 mov eax 0x81
00fab5f7 mov dword ptr [ebp - 0x10] esi
00fab5fa mov dword ptr [ebp - 4] eax
00fab5fd cmp dword ptr [ebp - 0x14] 0
00fab601 je 0xfab6e0
00fab607 mov eax dword ptr [0x129aa54]
00fab60c or edx 0xffffffff
00fab60f movzx ecx byte ptr [esi + eax + 0x12]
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
