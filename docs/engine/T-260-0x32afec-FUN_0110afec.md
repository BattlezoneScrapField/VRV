# FUN_0110afec (0x32afec)

- Ticket: T-260
- RVA: `0x32afec` / VA: `0x110afec` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 532 bytes, decoded 532 bytes, 143 instructions
- Body SHA256: `d8dc1369b6fe7628098828ef099d3fc419fc7b2727ebbef9ae8dde3c9897694a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-260-0x32afec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x32afec.txt`

<!-- procedure-contracts: 0x32afec -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:0, jumps_conditional:18, jumps_direct:5, returns:1
- Direct callees observed: 0x31de03 (FUN_010fde03), 0x319efb (FUN_010f9efb), 0x319dfa (FUN_010f9dfa), 0x2319b (FUN_00e0319b), 0x2319b (FUN_00e0319b), 0x2319b (FUN_00e0319b), 0x32acc0 (FUN_0110acc0)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:36, sub:20, push:16, je:10, cmp:10, call:7, test:6, jmp:5, add:4, cdq:4, sar:4, pop:4
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x110b00e, 0x110b1fb, 0x10fde03, 0x110b1fa, 0x110b1fa, 0x10f9efb, 0x10f9dfa, 0x110b1ae

## Supported behavioral claims
This body a 143-instruction routine with 0 callers. It has 36 mov, 20 sub, 16 push, 10 je, 10 cmp, 7 call, 6 test, 5 jmp; the census records 7 direct calls, 18 conditional jumps, 5 direct jumps, 1 returns. Resolved callees include 0x31de03 (FUN_010fde03), 0x319efb (FUN_010f9efb), 0x319dfa (FUN_010f9dfa), 0x2319b (FUN_00e0319b), 0x2319b (FUN_00e0319b), 0x2319b (FUN_00e0319b) and others. The scout census records 143 decoded instructions over 532 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x329c33 reaches 0x32db91, 0x32b758 reaches 0x32b95f. 0x32a15a is the largest body at 199 instructions; 0x32db91 has the most callers (53). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 143)
```asm
0110afec push ebp
0110afed mov ebp esp
0110afef push edi
0110aff0 mov edi ecx
0110aff2 test dword ptr [edi + 0x11c] 0x400
0110affc je 0x110b00e
0110affe test dword ptr [0x186194c] 0x800
0110b008 jne 0x110b1fb
0110b00e push ebx
0110b00f mov ebx dword ptr [ebp + 8]
0110b012 lea eax [edi + 0x194]
0110b018 push eax
0110b019 push dword ptr [edi + 0x190]
0110b01f push ebx
0110b020 call 0x10fde03
0110b025 mov ecx dword ptr [ebx + 0xe4]
0110b02b test ecx ecx
0110b02d je 0x110b1fa
0110b033 mov edx dword ptr [edi + 0x2d4]
0110b039 test edx edx
0110b03b je 0x110b1fa
0110b041 mov eax dword ptr [edi + 0x118]
0110b047 push esi
0110b048 and eax 0xf
0110b04b lea esi [ebx + 0xc4]
0110b051 push esi
0110b052 push dword ptr [edi + eax*4 + 0xc]
0110b056 mov eax dword ptr [ebx + 0xc8]
0110b05c push dword ptr [edx + 4]
0110b05f add eax dword ptr [edi + 0x2dc]
0110b065 push dword ptr [edx]
0110b067 push eax
```

## Acceptance
The per-RVA result in [T-260 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t260.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t260.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
