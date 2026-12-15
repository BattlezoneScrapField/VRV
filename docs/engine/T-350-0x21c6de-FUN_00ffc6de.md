# FUN_00ffc6de (0x21c6de)

- Ticket: T-350
- RVA: `0x21c6de` / VA: `0xffc6de` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 990 bytes, decoded 990 bytes, 260 instructions
- Body SHA256: `5d473348993ba4c89a206c445d2c68a9246a0a52dcc0e4d88c2d879aca0c6330`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-350-0x21c6de.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21c6de.txt`

<!-- procedure-contracts: 0x21c6de -->

## Observed static contract
- Branches: calls_direct:26, calls_indirect:9, jumps_conditional:12, jumps_direct:4, returns:1
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x7458d (memset), 0x32f078 (FUN_0110f078), 0x72e9b (FUN_00e52e9b), 0x32f240 (FUN_0110f240), 0x32f29f (FUN_0110f29f), 0x7458d (memset), 0x214062 (FUN_00ff4062)
- Direct callers observed (2 total, sample): 0x11c181 (unnamed), 0x11d3dd (FUN_00efd283)
- Mnemonic profile (top): push:72, mov:61, call:35, lea:31, cmp:14, je:8, and:8, add:6, stosd:4, jmp:4, xor:3, pop:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 70
- Image immediates referenced (sample): 0x112795a, 0xe53a29, 0xe5458d, 0x110f078, 0xffcaac, 0x11330f8, 0xffcaac, 0xe52e9b

## Supported behavioral claims
This body a 260-instruction routine with 2 callers. It has 72 push, 61 mov, 35 call, 31 lea, 14 cmp, 8 je, 8 and, 6 add; the census records 26 direct calls, 9 indirect calls, 12 conditional jumps, 4 direct jumps, 1 returns. Resolved callees include 0x73a29 (__EH_prolog3_GS), 0x7458d (memset), 0x32f078 (FUN_0110f078), 0x72e9b (FUN_00e52e9b), 0x32f240 (FUN_0110f240), 0x32f29f (FUN_0110f29f) and others. The scout census records 260 decoded instructions over 990 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x21cf79 reaches 0x21d941. 0x21ee19 is the largest body at 297 instructions; 0x21f53a has the most callers (36). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 260)
```asm
00ffc6de push 0x1b4
00ffc6e3 mov eax 0x112795a
00ffc6e8 call 0xe53a29
00ffc6ed mov esi edx
00ffc6ef mov dword ptr [ebp - 0x1c0] esi
00ffc6f5 mov dword ptr [ebp - 0x1bc] ecx
00ffc6fb push 0x100
00ffc700 xor ebx ebx
00ffc702 push ebx
00ffc703 push 0xb6916a0
00ffc708 call 0xe5458d
00ffc70d xor eax eax
00ffc70f mov dword ptr [esi] ebx
00ffc711 lea edi [ebp - 0x74]
00ffc714 mov dword ptr [esi + 4] ebx
00ffc717 stosd dword ptr es:[edi] eax
00ffc718 add esp 0xc
00ffc71b stosd dword ptr es:[edi] eax
00ffc71c stosd dword ptr es:[edi] eax
00ffc71d stosd dword ptr es:[edi] eax
00ffc71e mov dword ptr [ebp - 0x74] ebx
00ffc721 mov dword ptr [ebp - 0x70] ebx
00ffc724 mov dword ptr [ebp - 0x6c] ebx
00ffc727 push ebx
00ffc728 push 1
00ffc72a push dword ptr [ebp - 0x1bc]
00ffc730 lea ecx [ebp - 0x74]
00ffc733 mov dword ptr [ebp - 4] ebx
00ffc736 call 0x110f078
00ffc73b cmp dword ptr [ebp - 0x74] ebx
00ffc73e je 0xffcaac
00ffc744 push ebx
```

## Acceptance
The per-RVA result in [T-350 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t350.json) binds this
page, the capture, the exact body and an author self-review.
`python tools/check_t350.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance, and an independent review remains required.
All twelve pages share one boundary gate run at the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
