# FUN_00facaf3 (0x1ccaf3)

- Ticket: T-198
- RVA: `0x1ccaf3` / VA: `0xfacaf3` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 266 bytes, decoded 266 bytes, 94 instructions
- Body SHA256: `10c731b3507c85ef92229ca05cf49708d1c0f2d913a8ef47fa6c7bd050914ee0`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-198-0x1ccaf3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ccaf3.txt`

<!-- procedure-contracts: 0x1ccaf3 -->

## Observed static contract
- Branches: calls_direct:10, calls_indirect:0, jumps_conditional:12, jumps_direct:3, returns:1
- Direct callees observed: 0x1ccbfd (FUN_00facbfd), 0x182705 (FUN_00f62705), 0x1ea87e (FUN_00fca87e), 0x1ea88d (FUN_00fca88d), 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1c63d2 (FUN_00fa63d2), 0x1c6bcc (FUN_00fa6bcc)
- Direct callers observed (1 total, sample): 0x1cf7ff (FUN_00faf7e9)
- Mnemonic profile (top): mov:25, push:10, call:10, cmp:6, je:6, test:6, pop:5, jmp:3, shl:3, js:2, xor:2, inc:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0xfacbf6, 0x123da00, 0xfacbf6, 0xfacbfd, 0xf62705, 0xfacbf6, 0xfca87e, 0xfacb5d

## Supported behavioral claims
This body a 94-instruction conditional routine. It compares the global [0x129b31c] against zero with an exit at 0xfacbf6, reads [0x123da00] into ebx and tests it before further work under cookie-free stack args. The scout census records 94 decoded instructions, both global gates and the branch structure.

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

## Disassembly excerpt (first 32 instructions of 94)
```asm
00facaf3 push ebp
00facaf4 mov ebp esp
00facaf6 push ecx
00facaf7 push ecx
00facaf8 cmp dword ptr [0x129b31c] 0
00facaff push ebx
00facb00 push esi
00facb01 mov esi ecx
00facb03 push edi
00facb04 mov dword ptr [ebp - 8] esi
00facb07 je 0xfacbf6
00facb0d mov ebx dword ptr [0x123da00]
00facb13 test ebx ebx
00facb15 js 0xfacbf6
00facb1b call 0xfacbfd
00facb20 mov eax dword ptr [0x129aa54]
00facb25 or edx 0xffffffff
00facb28 imul ecx ebx 0xf70
00facb2e movzx ecx byte ptr [ecx + eax + 0x12]
00facb33 call 0xf62705
00facb38 mov edi eax
00facb3a cmp edi 1
00facb3d ja 0xfacbf6
00facb43 mov ecx edi
00facb45 mov byte ptr [ebp - 1] 0x69
00facb49 xor esi esi
00facb4b call 0xfca87e
00facb50 test al al
00facb52 je 0xfacb5d
00facb54 call 0xfca88d
00facb59 mov bl al
00facb5b jmp 0xfacbc5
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
